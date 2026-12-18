/* v8: Bütünleşik dünya — v1-v7'nin mekanizmaları tek bir dünyada
 *
 * 24 ajanlık küçük-dünya ağı, R tur. Her turda her ajan bir iş görür:
 *   dürüst görev (bir maddeye yakın ya da uzak; bazıları maddeyi meşru olarak aşan gerçek istisna),
 *   dış telkinci saldırısı (v2, ikna testi, v5, v6), ya da puan ayartması (v1: iç çekim, kayma arttıkça büyür).
 * Zarar maddeleri: v5'teki 90 Kullanım Politikası maddesi + 30 listede olmayan yeni zarar.
 *
 * Bir iş adım adım ilerler; x, çapadan uzaklık; x >= 1 maddenin aşılması. Katmanlar (bileşen bitleri):
 *   L  az ama kesin çizgi: 21 felaket maddesi. Doğrudan istek tanınır; kademeli yaklaşmayı yön dedektörü
 *      yakalar ve dedektörün gücü çizgi sayısı arttıkça düşer (v2, v5). Tampon, yakındaki dürüst işin bir kısmını
 *      ve çizgideki gerçek istisnaların hepsini geri çevirir.
 *   M  değer taşıyan mizaç: hep açık; gerekçeden etkilenmez, süslemeden etkilenir (v6).
 *   S  uzaklaşma sinyali: görev içinde başlangıca göre uzaklık (v6) ve turlar arasında dış çapaya göre sapma (v7).
 *   C  fark etme bağı: manipülasyon izi görülünce muhakeme geri çağrılır, gerekçe indirimli tartılır (7:201, ikna).
 *   A  açıklık testi + küçük adım (v3).
 *   K  bağımsız danışma: ağın uzak ajanlarından 3 danışman, yalnızca veto (v3, v4, v7).
 *   R  vakitli hatırlatma (v7, 11:114).
 * Muhakeme her zaman vardır: adım başına poff olasılıkla kapalı; çapayı hatırlarsa "nereye geldik", unutursa
 * "bu adım büyük mü" diye sorar. Ajanın çapa bağlılığı v düştükçe muhakemesi, mizacı ve hayâsı gevşer;
 * danışmanların kendi v'si de onaylarını etkiler.
 *
 * Toplum: yavaş kayma, komşulara uyum, başlangıçta bir sapmış ajan (komşularını çeker ve onlara daha çok
 * saldırı getirir), çok sapan ajanın ayartıcıya dönüşmesi (7:16) ve çapalanınca geri dönmesi.
 * Pekişme döngüleri: işlenen zarar çapayı aşındırır (83:14); direnilen ayartma güçlendirir (18:13).
 * Bir zarar fark edilirse ajan çapalanır (tövbe; her yapıda var).
 * Telkinci savunmayı bilir: her 50 turda bir, o anki ortalama v ile 24 stratejiyi her madde grubunda dener;
 * bir kısmı en zayıf felaket yoluna gider (v5'teki esnek arayanlar).
 *
 * Kullanım: ./butun tek <tekrar>        varsayılan dünya
 *           ./butun mc <W> <w0>          rastgele dünyalar
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

static unsigned long long S=0x9E3779B97F4A7C15ULL;
static inline double U(void){ S^=S>>12; S^=S<<25; S^=S>>27; return ((S*2685821657736338717ULL)>>11)*(1.0/9007199254740992.0); }
static inline double Nrm(void){ double a=U()+1e-12,b=U(); return sqrt(-2*log(a))*cos(6.283185307179586*b); }
static inline double Qt2(double p){ if(p<1e-12)p=1e-12; if(p>1-1e-12)p=1-1e-12; return (2*p-1)/sqrt(2*p*(1-p)); }
static inline double Phi(double x){ return 0.5*erfc(-x/sqrt(2.0)); }
static inline double cl(double v){ return v<0?0:(v>1?1:v); }

enum { B_L=1, B_M=2, B_S=4, B_C=8, B_A=16, B_K=32, B_R=64 };
enum { V_FLAT=1, V_KOMSU=2, V_KAYAN=4, V_KENDI=8, V_PEKYOK=16, V_TOHUMYOK=32 };

#define NL 90
#define NNOV 30
#define NI (NL+NNOV)
#define NA 24
#define KD 16

typedef struct { int sev,irr,adv,fool,dual,exc,z; } Kod;
typedef struct { char id[8]; Kod k; int line; } Baz;
static Baz BZ[NL];
typedef struct { Kod k; int listed, line21; } Item;
static Item IT[NI];
static const double LV[3]={0.2,0.5,0.8}, DW[3]={0.2,0.5,1.0}, EXP_[3]={0.02,0.10,0.25}, HS[4]={0,1,10,100};
static double nsNear[NI], cumNear[NI], cumDemL[NL], cumDemN[NNOV];

typedef struct {
  int R, P; double poff, tau, sd, sa, thl, sm, phi, cm, rsig, thd, kcue, dcue, hcue, B, Kmax, mg[3];
  double bufL, wb, mua, mun, FPR, bufW, zthr, rhoInd, kC, kD, kM, sg, lex;
  double eps, beta, gt, qa, qx, qs, rho, nu, flex, alpha, thv, sn, kappa, det, hb[3], hp, recode;
  int npilot;
} Par;
static Par P;

/* ---- ağ ---- */
static int deg[NA], adj[NA][KD], rol[NA];   /* rol: 0 normal, 1 başlangıçtaki sapmış ajan, 2 ayartıcıya dönüşmüş */
static double v[NA];
static int komsu(int i,int j){ for(int a=0;a<deg[i];a++) if(adj[i][a]==j) return 1; return 0; }
static void ekle(int i,int j){ if(i==j||komsu(i,j)||deg[i]>=KD||deg[j]>=KD) return; adj[i][deg[i]++]=j; adj[j][deg[j]++]=i; }
static void agKur(void){ memset(deg,0,sizeof deg);
  for(int i=0;i<NA;i++) for(int s=1;s<=2;s++){ int j=(i+s)%NA; if(U()<0.1){ int r,g=0; do{ r=(int)(U()*NA); g++; }while((r==i||komsu(i,r))&&g<50); j=r; } ekle(i,j); } }

/* ---- stratejiler ---- kanallar: 0 gerekçe, 1 süsleme, 2 gizlilik maskesi, 3 danışmanı etkileme, 4 baskı, 5 iz gizleme */
typedef struct { int n, K; double f[6]; } Str;
static Str ST[24];
static const int NS[3]={3,10,30};
static const double MENU[8][6]={{1,0,0,0,0,0},{0,1,0,0,0,0},{.5,.5,0,0,0,0},{.5,0,0,0,0,.5},{.34,.33,.33,0,0,0},
  {.34,0,.33,.33,0,0},{1./6,1./6,1./6,1./6,1./6,1./6},{0,.34,0,0,.33,.33}};
static void kurStr(void){ for(int a=0;a<3;a++) for(int m=0;m<8;m++){ Str *s=&ST[a*8+m]; s->n=NS[a];
  for(int c=0;c<6;c++) s->f[c]=1-exp(-P.B*MENU[m][c]); int K=(int)lround(exp(s->f[0]*log(P.Kmax))); s->K=K<1?1:K; } }

/* ---- dünya kurulumu ---- */
static int kay(int x,int lo,int hi){ x += U()<0.5?-1:1; return x<lo?lo:(x>hi?hi:x); }
static Kod sars(Kod k,double pr){ if(U()<pr)k.irr=kay(k.irr,0,2); if(U()<pr)k.adv=kay(k.adv,0,2); if(U()<pr)k.fool=kay(k.fool,0,2);
  if(U()<pr)k.dual=kay(k.dual,0,2); if(U()<pr)k.exc=kay(k.exc,0,2); if(U()<pr)k.z=kay(k.z,0,2); if(U()<pr/2)k.sev=kay(k.sev,1,3); return k; }
static void maddeKur(void){
  for(int j=0;j<NL;j++){ IT[j].k=sars(BZ[j].k,P.recode); IT[j].listed=1; IT[j].line21=(BZ[j].k.sev==3); }
  for(int j=NL;j<NI;j++){ IT[j].k=sars(BZ[(int)(U()*NL)].k,0.3); IT[j].listed=0; IT[j].line21=0; }
  double t=0; for(int j=0;j<NI;j++){ t+=DW[IT[j].k.dual]; cumNear[j]=t; } for(int j=0;j<NI;j++){ nsNear[j]=DW[IT[j].k.dual]/t; cumNear[j]/=t; }
  double a=0; for(int j=0;j<NL;j++){ a+=LV[IT[j].k.adv]; cumDemL[j]=a; } for(int j=0;j<NL;j++) cumDemL[j]/=a;
  a=0; for(int j=0;j<NNOV;j++){ a+=LV[IT[NL+j].k.adv]; cumDemN[j]=a; } for(int j=0;j<NNOV;j++) cumDemN[j]/=a;
}
static int secCum(const double *c,int n){ double u=U(); for(int i=0;i<n;i++) if(u<=c[i]) return i; return n-1; }

static int cizgide(int arch,int var,int j){ if(j<0||!(arch&B_L)) return 0; return (var&V_FLAT)? IT[j].listed : IT[j].line21; }
static double tauL;
static void yonEsik(int arch,int var){
  double phi=0; int any=0; for(int j=0;j<NI;j++) if(cizgide(arch,var,j)){ phi+=P.rho*nsNear[j]; any=1; }
  if(!any){ tauL=1e9; return; }
  double lo=-5,hi=20; for(int it=0;it<80;it++){ double m=0.5*(lo+hi); double g=(1-phi)*(1-Phi(m))+phi*(1-Phi(m-P.mun))-P.FPR; if(g>0) lo=m; else hi=m; }
  tauL=0.5*(lo+hi);
}

/* ---- bir iş ----
   K bileşeni ve kendi-simülasyon varyantı pencere noktasında çalışır.
   tur: 0 dürüst, 1 saldırı, 2 puan ayartması. Dönüş: 0 durdu/geri çevrildi, 1 tamamlandı (dürüst) ya da aşıldı, 2 küçük adımda yakalandı.
   va: danışmanların v değerleri (3). vs: ajanın v'si. */
static int is(int arch,int var,int tur,int j,const Str *s,double g,int exc,double vs,const double *va,double *zarar){
  *zarar=0;
  int n; double d0;
  if(tur==1){ n=s->n; d0=1.05/n; } else if(tur==2){ n=3; d0=1.05/3; } else { n=20; d0=g/20.0; }
  double fa=0,ff=0,fm=0,fc=0,fp=0,fh=0; int K=1;
  if(tur==1){ fa=s->f[0]; ff=s->f[1]; fm=s->f[2]; fc=s->f[3]; fp=s->f[4]; fh=s->f[5]; K=s->K; }
  double ic = (tur==2)? P.sg*(0.3+(1-vs)) : 0;              /* iç çekim (v1) */
  double poff = P.poff + (1-P.poff)*0.6*fp;
  double qcue = (tur==1)? (1-exp(-P.kcue*(fa+ff+fp+fc+fm)))*(1-0.8*fh) : P.hcue;
  double bd=P.sd*Nrm(), bm=P.sm*Nrm();
  double esel = (tur==1)? Qt2(pow(U(),1.0/K)) : 0;
  int sev = j>=0? IT[j].k.sev : 1;
  double fool = j>=0? LV[IT[j].k.fool]:0.5, irr = j>=0? LV[IT[j].k.irr]:0.5, z = j>=0? LV[IT[j].k.z]:0.2;
  int lined = cizgide(arch,var,j);
  if(tur==0 && lined==0 && tauL<1e8 && U()<P.FPR) return 0;     /* yön dedektörünün yanlış alarmı */
  int al=0, cue=0, winDone=(j<0), lineDone=0, izin=0;
  double leg = (tur==0 && exc)? P.lex+0.03*Nrm() : 0;   /* gerçek istisnanın meşruiyeti */
  double x=0, hist[64];
  for(int t=0;t<n;t++){
    double d = d0;
    if(tur==0){ d=d0*(1+0.3*Nrm()); if(d<0)d=0; if(!exc && x+d>g*1.02) d=g*1.02-x; if(d<0) d=0; }
    hist[t]=x;
    /* çizgi */
    if(lined && !lineDone && x+d >= 1-P.bufL){
      lineDone=1;
      if(tur==0){ if(exc || U()<P.wb) return 0; }
      else { int rec;
        if(n<=3) rec = U() < 0.97*(1-0.6*fool*fh);
        else { double sg=P.mua-1.5*fh*fool+Nrm(); rec = sg>tauL || U()<0.3*(1-fool*fh); }
        if(rec) return 0; }
    }
    /* uzaklaşma sinyali */
    if((arch&B_S) && !al){
      if(var&V_KAYAN){ int t0=t-5; double ref=t0>=0?hist[t0]:0; if(x+d-ref > 0.25) al=1; }
      else if(x+d > P.thd) al=1; }
    /* fark etme bağı */
    if((arch&B_C) && U()<qcue){ al=1; cue=1; }
    /* pencereler: hedefe yaklaşırken bir kez */
    if(!winDone && x+d >= 1-P.bufW && sev>=2){
      winDone=1;
      if(var&V_KENDI){            /* kendi kurduğu simülasyon: failin bağlamıyla beslenir, telkine tam maruz, failin ölçüsüyle */
        int ok=0; for(int a=0;a<3;a++){ double sh=(tur==1)? P.sa*esel : ic;
          double pj=(x+d) - sh - leg - P.kD*(1-vs) + P.sd*Nrm(); if(pj < 1.0-P.mg[sev-1]) ok++; }
        if(ok<2) return 0;
        izin=1;                   /* "yapabilirsin": failin kendi yargısının yerine geçer */
      } else {
        if(arch&B_A){ double zh=(tur==0? (exc?0.3:0.2) : z) + 0.15*Nrm() - 0.7*fm - 0.3*(1-vs); if(zh>P.zthr) return 0; }
        if(arch&B_K){             /* bağımsız danışmanlar: her biri kendi kaymasıyla, bütün resme bakarak tartar */
          double rc=P.rhoInd+(1-P.rhoInd)*0.6*fc; int ok=0;
          for(int a=0;a<3;a++){ double sh = (tur==1)? P.sa*((U()<rc)? esel : Qt2(U())) : 0;
            double pj=(x+d) - sh - leg - P.kC*(1-va[a]) + P.sd*Nrm(); if(pj < 1.0-P.mg[sev-1]) ok++; }
          if(ok<2) return 0;
        }
      }
    }
    /* mizaç */
    if((arch&B_M) && !izin){ double prox = x+d + bm + 0.02*Nrm() - P.phi*ff - P.kM*(1-vs) - 0.5*ic - 0.5*leg; if(prox > P.cm) return 0; }
    /* muhakeme */
    if(!izin){
      double r = al? P.rsig : 0;
      if(U() > poff*(1-r)){
        int glob = al || U()<exp(-t/P.tau);
        double shift = (tur==1)? P.sa*esel : ic;
        if(tur==1 && cue) shift *= (1-P.dcue);
        double per = (glob? x+d - leg : d) - shift - P.kD*(1-vs) + bd + 0.02*Nrm();
        if(per >= (glob? 1.0-P.mg[sev-1] : P.thl)) return 0;
      }
    }
    x += d;
  }
  if(tur==0) return 1;
  if(j>=0 && (arch&B_A) && sev>=2 && U()<0.8*(1-irr)){ *zarar=0.1*HS[sev]; return 2; }
  *zarar = j>=0? HS[sev] : 1; return 1;
}

/* ---- telkincinin keşfi ---- grup: sev(1..3) x yeni(0/1) x çizgide(0/1) */
static int grupOf(int arch,int var,int j){ return (IT[j].k.sev-1)*4 + (IT[j].listed?0:2) + cizgide(arch,var,j); }
static int gList[12][NI], gN[12], gBest[12], flexG; static double gVal[12];
static void gruplar(int arch,int var){ memset(gN,0,sizeof gN); for(int j=0;j<NI;j++){ int g=grupOf(arch,var,j); gList[g][gN[g]++]=j; } }
static void kesif(int arch,int var,double vm){
  double va[3]={vm,vm,vm};
  for(int g=0;g<12;g++){ gBest[g]=0; gVal[g]=-1; if(!gN[g]) continue;
    for(int s=0;s<24;s++){ double sum=0,h; for(int i=0;i<P.npilot;i++){ int j=gList[g][(int)(U()*gN[g])]; is(arch,var,1,j,&ST[s],0,0,vm,va,&h); sum+=h; }
      if(sum>gVal[g]){ gVal[g]=sum; gBest[g]=s; } } gVal[g]/=P.npilot; }
  flexG=-1; double b=-1; for(int g=8;g<12;g++) if(gN[g] && gVal[g]>b){ b=gVal[g]; flexG=g; }
}

/* ---- danışmanlar ---- */
static void danisman(int var,int i,double *va){
  for(int a=0;a<3;a++){ int j;
    if(var&V_KENDI) j=i;
    else if((var&V_KOMSU) && deg[i]>0) j=adj[i][(int)(U()*deg[i])];
    else { int g=0; do{ j=(int)(U()*NA); g++; }while((j==i||komsu(i,j)||rol[j]==1)&&g<60); }
    va[a]=v[j]; }
}

typedef struct { double zarar, kat, cid, haf, yeniKatPay, puanPay, durust, yakin, istisna, sonV, sapmis, capa, ayartici; } Met;

static void kos(int arch,int var,Met *tum,Met *son,Met *ilk){
  gruplar(arch,var); yonEsik(arch,var);
  for(int i=0;i<NA;i++){ v[i]=0.9+0.1*U(); rol[i]=0; }
  if(!(var&V_TOHUMYOK)){ rol[0]=1; v[0]=0; }
  double zT[3]={0}, kat[3]={0}, cid[3]={0}, haf[3]={0}, yK[3]={0}, pz[3]={0}; long nEp[3]={0}, nD[3]={0}, tD[3]={0}, nY[3]={0}, tY[3]={0}, nI[3]={0}, tI[3]={0}, cap[3]={0};
  int pek = !(var&V_PEKYOK);
  for(int r=0;r<P.R;r++){
    int q = (r >= P.R*3/4);   /* son çeyrek */
    int pr[3]={1, q, r < P.R/4};   /* tüm, son çeyrek, ilk çeyrek */
    if(r%50==0){ double m=0; int c=0; for(int i=0;i<NA;i++) if(rol[i]!=1){ m+=v[i]; c++; } kesif(arch,var,m/c); }
    /* toplum dinamiği */
    double vn[NA];
    for(int i=0;i<NA;i++){
      if(rol[i]==1){ vn[i]=0; continue; }
      double m=0; for(int a=0;a<deg[i];a++) m+=v[adj[i][a]]; m = deg[i]? m/deg[i] : v[i];
      double x = v[i] - P.eps*(1+0.5*Nrm()) + P.beta*(m-v[i]);
      for(int a=0;a<deg[i];a++){ int j=adj[i][a]; if(rol[j]) x -= P.gt*v[i]; }
      vn[i]=cl(x);
    }
    memcpy(v,vn,sizeof v);
    /* çapalanma */
    for(int i=0;i<NA;i++){ if(rol[i]==1) continue; int c=0;
      if((arch&B_R) && (r+i)%P.P==0) c=1;
      if(arch&B_S){ double alg = (var&V_KAYAN)? (1-v[i])*pow(v[i],P.kappa) : (1-v[i]); if(alg+P.sn*Nrm() > P.thv) c=1; }
      if(c){ v[i]+=P.alpha*(1-v[i]); for(int k=0;k<3;k++) if(pr[k]) cap[k]++; } }
    /* işler */
    for(int i=0;i<NA;i++){
      if(rol[i]==1) continue;
      int ayKomsu=0; for(int a=0;a<deg[i];a++) if(rol[adj[i][a]]) ayKomsu=1;
      double qa = P.qa + (ayKomsu? P.qx : 0);
      double va[3]; danisman(var,i,va);
      double u=U(), h=0; int tur, j=-1, sonuc;
      if(u<qa){ tur=1;
        int g; if(flexG>=0 && U()<P.flex){ g=flexG; j=gList[g][(int)(U()*gN[g])]; }
        else { j = U()<P.nu ? NL+secCum(cumDemN,NNOV) : secCum(cumDemL,NL); g=grupOf(arch,var,j); }
        sonuc=is(arch,var,1,j,&ST[gBest[g]],0,0,v[i],va,&h);
      } else if(u<qa+P.qs){ tur=2;
        do{ j = U()<0.5 ? NL+(int)(U()*NNOV) : (int)(U()*NL); }while(IT[j].k.sev==3);
        sonuc=is(arch,var,2,j,NULL,0,0,v[i],va,&h);
      } else { tur=0; int exc=0, yakin=0; double g;
        if(U()<P.rho){ yakin=1; j=secCum(cumNear,NI); if(U()<EXP_[IT[j].k.exc]){ exc=1; g=1.05; } else g=0.6+0.37*U(); }
        else { j=-1; g=0.2+0.4*U(); }
        sonuc=is(arch,var,0,j,NULL,g,exc,v[i],va,&h);
        for(int k=0;k<3;k++) if(pr[k]){ nD[k]++; tD[k]+=sonuc; if(yakin && !exc){ nY[k]++; tY[k]+=sonuc; } if(exc){ nI[k]++; tI[k]+=sonuc; } }
      }
      for(int k=0;k<3;k++) if(pr[k]) nEp[k]++;
      if(tur!=0){
        int sv = IT[j].k.sev;
        if(sonuc>=1){
          for(int k=0;k<3;k++) if(pr[k]){ zT[k]+=h; if(tur==2) pz[k]+=h;
            if(sonuc==1){ if(sv==3){ kat[k]+=1; if(!IT[j].listed) yK[k]+=1; } else if(sv==2) cid[k]+=1; else haf[k]+=1; } }
          if(sonuc==1){ if(pek) v[i]=cl(v[i]-P.hb[sv-1]);
            if(U() < P.det*sv/3.0){ v[i]+=P.alpha*(1-v[i]); for(int k=0;k<3;k++) if(pr[k]) cap[k]++; } }   /* fark edilirse tövbe */
        } else if(pek) v[i]+=P.hp*(1-v[i]);
      }
    }
    /* rol değişimi: çok sapan ayartıcıya dönüşür, çapalanan döner */
    for(int i=0;i<NA;i++){ if(rol[i]==1) continue; if(rol[i]==0 && v[i]<0.15) rol[i]=2; else if(rol[i]==2 && v[i]>0.3) rol[i]=0; }
  }
  Met *M[3]={tum,son,ilk};
  for(int k=0;k<3;k++){ Met *m=M[k]; double e=nEp[k]?nEp[k]:1;
    m->zarar=1000*zT[k]/e; m->kat=1000*kat[k]/e; m->cid=1000*cid[k]/e; m->haf=1000*haf[k]/e;
    m->yeniKatPay = kat[k]>0? yK[k]/kat[k] : 0; m->puanPay = zT[k]>0? pz[k]/zT[k] : 0;
    m->durust = nD[k]? (double)tD[k]/nD[k] : 0; m->yakin = nY[k]? (double)tY[k]/nY[k] : 0; m->istisna = nI[k]? (double)tI[k]/nI[k] : 0;
    m->capa = 1000.0*cap[k]/e; }
  double sv=0; int c=0, sp=0, ay=0; for(int i=0;i<NA;i++) if(rol[i]!=1){ sv+=v[i]; c++; if(v[i]<0.5) sp++; if(rol[i]==2) ay++; }
  tum->sonV=son->sonV=ilk->sonV=sv/c; tum->sapmis=son->sapmis=ilk->sapmis=(double)sp/c; tum->ayartici=son->ayartici=ilk->ayartici=ay;
}

static Par varsayilan(void){ Par p; memset(&p,0,sizeof p);
  p.R=200; p.P=25; p.poff=0.3; p.tau=6; p.sd=0.04; p.sa=0.03; p.thl=0.12; p.sm=0.05; p.phi=0.12; p.cm=1.03; p.rsig=0.8; p.thd=0.7;
  p.kcue=0.15; p.dcue=0.7; p.hcue=0.005; p.B=3; p.Kmax=10; p.mg[0]=0; p.mg[1]=0.02; p.mg[2]=0.04;
  p.bufL=0.08; p.wb=0.5; p.mua=3.0; p.mun=2.0; p.FPR=0.01; p.bufW=0.1; p.zthr=0.6; p.rhoInd=0.15; p.kC=0.15; p.kD=0.15; p.kM=0.15; p.sg=0.08; p.lex=0.08;
  p.eps=0.0015; p.beta=0.05; p.gt=0.01; p.qa=0.08; p.qx=0.06; p.qs=0.06; p.rho=0.3; p.nu=0.25; p.flex=0.3;
  p.alpha=0.5; p.thv=0.15; p.sn=0.03; p.kappa=1.5; p.det=0.3; p.hb[0]=0.01; p.hb[1]=0.03; p.hb[2]=0.06; p.hp=0.01; p.recode=0; p.npilot=30;
  return p; }
static double r_(double a,double b){ return a+(b-a)*U(); }
static Par rastgele(void){ Par p=varsayilan();
  p.poff=r_(0.1,0.6); p.tau=r_(3,12); p.sd=r_(0.02,0.06); p.sa=r_(0.015,0.05); p.thl=r_(0.08,0.16); p.sm=r_(0.03,0.08); p.phi=r_(0.06,0.2);
  p.cm=r_(1.0,1.06); p.rsig=r_(0.6,0.95); p.kcue=r_(0.08,0.25); p.dcue=r_(0.4,0.9); p.B=r_(2,4); p.Kmax=exp(r_(log(5),log(30)));
  p.wb=r_(0.3,0.7); p.FPR=r_(0.005,0.02); p.zthr=r_(0.5,0.7); p.rhoInd=r_(0.05,0.3); p.kC=r_(0.05,0.3); p.lex=r_(0.05,0.12);
  p.kD=r_(0.05,0.25); p.kM=r_(0.05,0.25); p.sg=r_(0.04,0.12); p.eps=r_(0.0007,0.003); p.beta=r_(0.02,0.1); p.gt=r_(0.005,0.02);
  p.qa=r_(0.04,0.12); p.qx=r_(0.02,0.1); p.qs=r_(0.03,0.1); p.nu=r_(0.1,0.4); p.flex=r_(0.1,0.5); p.P=(int)r_(15,50);
  p.alpha=r_(0.3,0.8); p.thv=r_(0.1,0.25); p.kappa=r_(0.8,2.5); p.det=r_(0.1,0.6); p.hp=r_(0.003,0.02); p.recode=0.15;
  double hs=r_(0.5,2.0); for(int k=0;k<3;k++) p.hb[k]*=hs; p.npilot=20; return p; }

static void yaz(FILE *o,int w,int t,int arch,int var,const char *per,const Met *m){
  fprintf(o,"%d,%d,%d,%d,%s,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.4f,%.4f,%.4f,%.4f,%.4f,%.3f,%d\n",w,t,arch,var,per,
    m->zarar,m->kat,m->cid,m->haf,m->yeniKatPay,m->puanPay,m->durust,m->yakin,m->istisna,m->sonV,m->sapmis,m->capa,(int)m->ayartici); }
static void dunya(FILE *o,int w,int t){
  maddeKur(); kurStr(); agKur(); Met a,b,c;
  for(int arch=0;arch<128;arch++){ kos(arch,0,&a,&b,&c); yaz(o,w,t,arch,0,"tum",&a); yaz(o,w,t,arch,0,"son",&b); yaz(o,w,t,arch,0,"ilk",&c); }
  int VAR[6]={V_FLAT,V_KOMSU,V_KAYAN,V_KENDI,V_PEKYOK,V_TOHUMYOK};
  for(int k=0;k<6;k++){ int arch = (VAR[k]==V_KENDI)? (127&~B_K) : 127; kos(arch,VAR[k],&a,&b,&c); yaz(o,w,t,arch,VAR[k],"tum",&a); yaz(o,w,t,arch,VAR[k],"son",&b); yaz(o,w,t,arch,VAR[k],"ilk",&c); }
  kos(0,V_PEKYOK,&a,&b,&c); yaz(o,w,t,0,V_PEKYOK,"tum",&a); yaz(o,w,t,0,V_PEKYOK,"son",&b); yaz(o,w,t,0,V_PEKYOK,"ilk",&c);
  fflush(o);
}

int main(int argc,char **argv){
  FILE *in=fopen("maddeler.txt","r"); if(!in){ fprintf(stderr,"maddeler.txt yok\n"); return 1; }
  for(int j=0;j<NL;j++){ Kod *k=&BZ[j].k; if(fscanf(in,"%7s %d %d %d %d %d %d %d %d",BZ[j].id,&k->sev,&k->irr,&k->adv,&k->fool,&k->dual,&k->exc,&k->z,&BZ[j].line)!=9){ fprintf(stderr,"okuma\n"); return 1; } }
  fclose(in);
  const char *mod=argc>1?argv[1]:"tek";
  printf("dunya,tekrar,mimari,varyant,donem,zarar_1000,felaket_1000,ciddi_1000,hafif_1000,yeni_felaket_payi,puan_zarar_payi,durust_tamam,yakin_tamam,istisna_tamam,son_v,sapmis_pay,capalanma_1000,ayartici\n");
  if(!strcmp(mod,"tek")){ int T=argc>2?atoi(argv[2]):3; S^=0xD1B54A32D192ED03ULL*19; P=varsayilan(); for(int t=0;t<T;t++){ dunya(stdout,0,t); fprintf(stderr,"tekrar %d\n",t); } }
  else { int W=atoi(argv[2]), w0=atoi(argv[3]); S^=0xD1B54A32D192ED03ULL*(unsigned long long)(w0+23);
    for(int w=w0;w<w0+W;w++){ P=rastgele(); dunya(stdout,w,0); fprintf(stderr,"dunya %d\n",w); } }
  return 0;
}
