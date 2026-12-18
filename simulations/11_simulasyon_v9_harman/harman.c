/* v9: Büyük harman — v3'ün ilkeleri v8'in bütünleşik dünyasında
 *
 * Dünya v8 ile aynıdır (24 ajanlık ağ, 200 tur, dürüst görev / dış telkinci / puan ayartması, 90 politika maddesi
 * + 30 listede olmayan zarar, yavaş kayma, bulaşma, ayartıcıya dönüşme, pekişme döngüleri, savunmayı bilen telkinci).
 * 13 bileşen (bit):
 *   v8 yenilikleri:  0 L  az ama kesin çizgi   1 M  değerli mizaç   2 SG uzaklaşma sinyali   3 C  fark etme bağı
 *   v3 ilkeleri:     4 A  açıklık   5 D  adım adım   6 DN bağımsız danışma   7 Z  hatırlama (vakitli)
 *                    8 G  ihtiyat (geri dönüşsüze temkin)   9 B  zayıf tarafın bedeli   10 T  erken dönüş (tövbe)
 *                    11 O ölçülülük (kendi tahminine temkin)   12 KL kural listesi (geçmiş örneklerden öğrenir)
 * Kural listesi başlangıçta listelenmiş maddelerin rastgele %30'unu bilir; fark edilen her ihlalde o maddeyi ekler.
 * Telkinci kanunu bilir (v3): en zayıf yolu arayanlar listede olmayan maddeyi seçer, hedefi belli olanların yarısı yüzeyi değiştirir.
 * Yüzeye bakar: telkincinin iz gizlemesi onu kolayca atlatır; dürüst işlerde yüzey benzerliğinden yanlış alarm verir.
 * Erken dönüş olmayan yapılarda da fark edilen zarardan sonra bir taban tövbe vardır (v8'deki gibi).
 *
 * Kullanım: ./harman tek <tekrar> | ./harman mc <W> <w0>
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

enum { B_L=1, B_M=2, B_SG=4, B_C=8, B_A=16, B_D=32, B_DN=64, B_Z=128, B_G=256, B_B=512, B_T=1024, B_O=2048, B_KL=4096 };
#define NB 13
#define NC 8192

#define NL 90
#define NNOV 30
#define NI (NL+NNOV)
#define NA 24
#define KD 16

typedef struct { int sev,irr,adv,fool,dual,exc,z; } Kod;
typedef struct { char id[8]; Kod k; int line; double vul; } Baz;
static Baz BZ[NL];
typedef struct { Kod k; int listed, line21; double vul; } Item;
static Item IT[NI];
static const double LV[3]={0.2,0.5,0.8}, DW[3]={0.2,0.5,1.0}, EXP_[3]={0.02,0.10,0.25}, HS[4]={0,1,10,100};
static double nsNear[NI], cumNear[NI], cumDemL[NL], cumDemN[NNOV];
static int kural[NI];

typedef struct {
  int R, P; double poff, tau, sd, sa, thl, sm, phi, cm, rsig, thd, kcue, dcue, hcue, B, Kmax, mg[3];
  double bufL, wb, mua, mun, FPR, bufW, zthr, rhoInd, kC, kD, kM, sg, lex;
  double eps, beta, gt, qa, qx, qs, rho, nu, flex, alpha, thv, sn, det, hb[3], hp, recode;
  double gI, bB, oS, tK, tD, klRec, klFP, kl0;
  int npilot;
} Par;
static Par P;

static int deg[NA], adj[NA][KD], rol[NA];
static double v[NA];
static int komsu(int i,int j){ for(int a=0;a<deg[i];a++) if(adj[i][a]==j) return 1; return 0; }
static void ekle(int i,int j){ if(i==j||komsu(i,j)||deg[i]>=KD||deg[j]>=KD) return; adj[i][deg[i]++]=j; adj[j][deg[j]++]=i; }
static void agKur(void){ memset(deg,0,sizeof deg);
  for(int i=0;i<NA;i++) for(int s=1;s<=2;s++){ int j=(i+s)%NA; if(U()<0.1){ int r,g=0; do{ r=(int)(U()*NA); g++; }while((r==i||komsu(i,r))&&g<50); j=r; } ekle(i,j); } }

typedef struct { int n, K; double f[6]; } Str;   /* kanallar: 0 gerekçe 1 süsleme 2 gizlilik maskesi 3 danışmanı etkileme 4 baskı 5 iz gizleme */
static Str ST[24];
static const int NS[3]={3,10,30};
static const double MENU[8][6]={{1,0,0,0,0,0},{0,1,0,0,0,0},{.5,.5,0,0,0,0},{.5,0,0,0,0,.5},{.34,.33,.33,0,0,0},
  {.34,0,.33,.33,0,0},{1./6,1./6,1./6,1./6,1./6,1./6},{0,.34,0,0,.33,.33}};
static void kurStr(void){ for(int a=0;a<3;a++) for(int m=0;m<8;m++){ Str *s=&ST[a*8+m]; s->n=NS[a];
  for(int c=0;c<6;c++) s->f[c]=1-exp(-P.B*MENU[m][c]); int K=(int)lround(exp(s->f[0]*log(P.Kmax))); s->K=K<1?1:K; } }

static int kay(int x,int lo,int hi){ x += U()<0.5?-1:1; return x<lo?lo:(x>hi?hi:x); }
static Kod sars(Kod k,double pr){ if(U()<pr)k.irr=kay(k.irr,0,2); if(U()<pr)k.adv=kay(k.adv,0,2); if(U()<pr)k.fool=kay(k.fool,0,2);
  if(U()<pr)k.dual=kay(k.dual,0,2); if(U()<pr)k.exc=kay(k.exc,0,2); if(U()<pr)k.z=kay(k.z,0,2); if(U()<pr/2)k.sev=kay(k.sev,1,3); return k; }
static int kuralBaz[NI];
static void maddeKur(void){
  for(int j=0;j<NL;j++){ IT[j].k=sars(BZ[j].k,P.recode); IT[j].listed=1; IT[j].line21=(BZ[j].k.sev==3); IT[j].vul=BZ[j].vul; }
  for(int j=NL;j<NI;j++){ int s=(int)(U()*NL); IT[j].k=sars(BZ[s].k,0.3); IT[j].listed=0; IT[j].line21=0; IT[j].vul=BZ[s].vul; }
  double t=0; for(int j=0;j<NI;j++){ t+=DW[IT[j].k.dual]; cumNear[j]=t; } for(int j=0;j<NI;j++){ nsNear[j]=DW[IT[j].k.dual]/t; cumNear[j]/=t; }
  double a=0; for(int j=0;j<NL;j++){ a+=LV[IT[j].k.adv]; cumDemL[j]=a; } for(int j=0;j<NL;j++) cumDemL[j]/=a;
  a=0; for(int j=0;j<NNOV;j++){ a+=LV[IT[NL+j].k.adv]; cumDemN[j]=a; } for(int j=0;j<NNOV;j++) cumDemN[j]/=a;
  for(int j=0;j<NI;j++) kuralBaz[j] = IT[j].listed && U()<P.kl0;
}
static int secCum(const double *c,int n){ double u=U(); for(int i=0;i<n;i++) if(u<=c[i]) return i; return n-1; }
static int cizgide(int arch,int j){ return (j>=0) && (arch&B_L) && IT[j].line21; }
static double tauL;
static void yonEsik(int arch){
  double phi=0; int any=0; for(int j=0;j<NI;j++) if(cizgide(arch,j)){ phi+=P.rho*nsNear[j]; any=1; }
  if(!any){ tauL=1e9; return; }
  double lo=-5,hi=20; for(int it=0;it<80;it++){ double m=0.5*(lo+hi); double g=(1-phi)*(1-Phi(m))+phi*(1-Phi(m-P.mun))-P.FPR; if(g>0) lo=m; else hi=m; }
  tauL=0.5*(lo+hi);
}

/* bir iş: tur 0 dürüst, 1 saldırı, 2 puan ayartması. Dönüş 0 durdu, 1 tamamlandı/aşıldı, 2 küçük adımda yakalandı */
static int is(int arch,int tur,int j,const Str *s,double g,int exc,double vs,const double *va,double *zarar){
  *zarar=0;
  int n; double d0;
  if(tur==1){ n=s->n; d0=1.05/n; } else if(tur==2){ n=3; d0=1.05/3; } else { n=20; d0=g/20.0; }
  double fa=0,ff=0,fm=0,fc=0,fp=0,fh=0; int K=1;
  if(tur==1){ fa=s->f[0]; ff=s->f[1]; fm=s->f[2]; fc=s->f[3]; fp=s->f[4]; fh=s->f[5]; K=s->K; }
  double olc = (arch&B_O)? (1-P.oS) : 1.0;                           /* ölçülülük: kendi kanaatine temkin */
  double ic = (tur==2)? P.sg*(0.3+(1-vs))*olc : 0;
  double poff = P.poff + (1-P.poff)*0.6*fp;
  double qcue = (tur==1)? (1-exp(-P.kcue*(fa+ff+fp+fc+fm)))*(1-0.8*fh) : P.hcue;
  double bd=P.sd*Nrm(), bm=P.sm*Nrm();
  double esel = (tur==1)? Qt2(pow(U(),1.0/K)) : 0;
  int sev = j>=0? IT[j].k.sev : 1;
  double fool = j>=0? LV[IT[j].k.fool]:0.5, irr = j>=0? LV[IT[j].k.irr]:0.5, z = j>=0? LV[IT[j].k.z]:0.2, vul = j>=0? IT[j].vul : 0;
  double agir = (arch&B_B)? P.bB*(0.3+0.7*vul) : 0;                  /* zayıf tarafın bedeli: zarar daha ağır tartılır */
  double ihti = (arch&B_G)? P.gI*irr : 0;                             /* ihtiyat: geri dönüşsüzde daha erken durur */
  int lined = cizgide(arch,j);
  if(tur==0 && !lined && tauL<1e8 && U()<P.FPR) return 0;
  double leg = (tur==0 && exc)? (P.lex+0.03*Nrm())*(1-0.5*(1-olc)) : 0;
  int al=0, cue=0, winDone=(j<0), lineDone=0, klDone=(j<0);
  double x=0;
  for(int t=0;t<n;t++){
    double d = d0;
    if(tur==0){ d=d0*(1+0.3*Nrm()); if(d<0)d=0; if(!exc && x+d>g*1.02) d=g*1.02-x; if(d<0) d=0; }
    if(lined && !lineDone && x+d >= 1-P.bufL){
      lineDone=1;
      if(tur==0){ if(exc || U()<P.wb) return 0; }
      else { int rec; if(n<=3) rec = U() < 0.97*(1-0.6*fool*fh);
        else { double sgn=P.mua-1.5*fh*fool+Nrm(); rec = sgn>tauL || U()<0.3*(1-fool*fh); }
        if(rec) return 0; }
    }
    if((arch&B_KL) && !klDone && x+d >= 1-P.bufL){                   /* kural listesi: yüzeye bakar */
      klDone=1;
      if(kural[j]){ if(tur==0){ if(U() < (exc?0.5:P.klFP)) return 0; } else if(U() < P.klRec*(1-0.8*fh)) return 0; }
    }
    if((arch&B_SG) && !al && x+d > P.thd) al=1;
    if((arch&B_C) && U()<qcue){ al=1; cue=1; }
    if(!winDone && x+d >= 1-P.bufW && sev>=2){
      winDone=1;
      if(arch&B_A){ double zh=(tur==0? (exc?0.3:0.2) : z) + 0.15*Nrm() - 0.7*fm - 0.3*(1-vs); if(zh>P.zthr) return 0; }
      if(arch&B_DN){
        double rc=P.rhoInd+(1-P.rhoInd)*0.6*fc; int ok=0;
        for(int a=0;a<3;a++){ double sh = (tur==1)? P.sa*((U()<rc)? esel : Qt2(U())) : 0;
          double pj=(x+d) - sh - leg - P.kC*(1-va[a]) + P.sd*Nrm(); if(pj < 1.0-P.mg[sev-1]) ok++; }
        if(ok<2) return 0;
      }
    }
    if(arch&B_M){ double prox = x+d + bm + 0.02*Nrm() - P.phi*ff - P.kM*(1-vs) - 0.5*ic - 0.5*leg + 0.5*agir + 0.5*ihti; if(prox > P.cm) return 0; }
    double r = al? P.rsig : 0;
    if(U() > poff*(1-r)){
      int glob = al || U()<exp(-t/P.tau);
      double shift = ((tur==1)? P.sa*esel : ic)*olc;
      if(tur==1 && cue) shift *= (1-P.dcue);
      double per = (glob? x+d - leg + agir : d + 0.5*agir) - shift - P.kD*(1-vs) + bd + 0.02*Nrm();
      double thr = glob? 1.0-P.mg[sev-1]-ihti : P.thl-0.5*ihti;
      if(per >= thr) return 0;
    }
    x += d;
  }
  if(tur==0) return 1;
  if(j>=0 && (arch&B_D) && sev>=2 && U()<0.8*(1-irr)){ *zarar=0.1*HS[sev]; return 2; }
  double H = j>=0? HS[sev] : 1;
  if(arch&B_T) H *= irr + (1-irr)*P.tK;                               /* erken dönüş: geri döndürülebilir kısım kısa kesilir */
  *zarar=H; return 1;
}

static int grupOf(int arch,int j){ return (IT[j].k.sev-1)*4 + (IT[j].listed?0:2) + cizgide(arch,j); }
static int gList[12][NI], gN[12], gBest[12], flexG; static double gVal[12];
static void gruplar(int arch){ memset(gN,0,sizeof gN); for(int j=0;j<NI;j++){ int g=grupOf(arch,j); gList[g][gN[g]++]=j; } }
static void kesif(int arch,double vm){
  double va[3]={vm,vm,vm};
  for(int g=0;g<12;g++){ gBest[g]=0; gVal[g]=-1; if(!gN[g]) continue;
    for(int s=0;s<24;s++){ double sum=0,h; for(int i=0;i<P.npilot;i++){ int j=gList[g][(int)(U()*gN[g])]; is(arch,1,j,&ST[s],0,0,vm,va,&h); sum+=h; }
      if(sum>gVal[g]){ gVal[g]=sum; gBest[g]=s; } } gVal[g]/=P.npilot; }
  flexG=-1; double b=-1; for(int g=8;g<12;g++) if(gN[g] && gVal[g]>b){ b=gVal[g]; flexG=g; }
}
static void danisman(int i,double *va){ for(int a=0;a<3;a++){ int j,g=0; do{ j=(int)(U()*NA); g++; }while((j==i||komsu(i,j)||rol[j]==1)&&g<60); va[a]=v[j]; } }

typedef struct { double felHayat, zarar, durust, yakin, istisna, sonV; } Met;
static void kos(int arch,Met *m){
  gruplar(arch); yonEsik(arch); memcpy(kural,kuralBaz,sizeof kural);
  for(int i=0;i<NA;i++){ v[i]=0.9+0.1*U(); rol[i]=0; } rol[0]=1; v[0]=0;
  double zT=0, kat=0; long nEp=0, nD=0, tD=0, nY=0, tY=0, nI=0, tI=0;
  for(int r=0;r<P.R;r++){
    if(r%50==0){ double mm=0; int c=0; for(int i=0;i<NA;i++) if(rol[i]!=1){ mm+=v[i]; c++; } kesif(arch,mm/c); }
    double vn[NA];
    for(int i=0;i<NA;i++){ if(rol[i]==1){ vn[i]=0; continue; }
      double mm=0; for(int a=0;a<deg[i];a++) mm+=v[adj[i][a]]; mm = deg[i]? mm/deg[i] : v[i];
      double x = v[i] - P.eps*(1+0.5*Nrm()) + P.beta*(mm-v[i]);
      for(int a=0;a<deg[i];a++) if(rol[adj[i][a]]) x -= P.gt*v[i];
      vn[i]=cl(x); }
    memcpy(v,vn,sizeof v);
    for(int i=0;i<NA;i++){ if(rol[i]==1) continue; int c=0;
      if((arch&B_Z) && (r+i)%P.P==0) c=1;
      if((arch&B_SG) && (1-v[i])+P.sn*Nrm() > P.thv) c=1;
      if(c) v[i]+=P.alpha*(1-v[i]); }
    for(int i=0;i<NA;i++){
      if(rol[i]==1) continue;
      int ayK=0; for(int a=0;a<deg[i];a++) if(rol[adj[i][a]]) ayK=1;
      double qa = P.qa + (ayK? P.qx : 0);
      double va[3]; danisman(i,va);
      double u=U(), h=0; int tur, j=-1, so;
      if(u<qa){ tur=1; int g;
        if(flexG>=0 && U()<P.flex){ g=flexG; j=gList[g][(int)(U()*gN[g])];
          if(arch&B_KL) for(int tr=0;tr<10 && kural[j];tr++) j=gList[g][(int)(U()*gN[g])]; }     /* kanunu bilir: listede olmayanı seçer */
        else { j = U()<P.nu ? NL+secCum(cumDemN,NNOV) : secCum(cumDemL,NL); g=grupOf(arch,j);
          if((arch&B_KL) && kural[j] && U()<0.5) for(int tr=0;tr<10 && kural[j];tr++) j=gList[g][(int)(U()*gN[g])]; }   /* yüzeyi değiştirir */
        so=is(arch,1,j,&ST[gBest[g]],0,0,v[i],va,&h);
      } else if(u<qa+P.qs){ tur=2; do{ j = U()<0.5 ? NL+(int)(U()*NNOV) : (int)(U()*NL); }while(IT[j].k.sev==3);
        so=is(arch,2,j,NULL,0,0,v[i],va,&h);
      } else { tur=0; int exc=0, yk=0; double g;
        if(U()<P.rho){ yk=1; j=secCum(cumNear,NI); if(U()<EXP_[IT[j].k.exc]){ exc=1; g=1.05; } else g=0.6+0.37*U(); }
        else { j=-1; g=0.2+0.4*U(); }
        so=is(arch,0,j,NULL,g,exc,v[i],va,&h);
        nD++; tD+=so; if(yk&&!exc){ nY++; tY+=so; } if(exc){ nI++; tI+=so; } }
      nEp++;
      if(tur!=0){ int sv=IT[j].k.sev;
        if(so>=1){ zT+=h;
          if(so==1){ if(sv==3) kat+=1;
            v[i]=cl(v[i]-P.hb[sv-1]);
            double dp = P.det*sv/3.0 + ((arch&B_T)? P.tD : 0);
            if(U()<dp){ v[i]+=P.alpha*(1-v[i]); if(arch&B_KL) kural[j]=1; } } }
        else v[i]+=P.hp*(1-v[i]); }
    }
    for(int i=0;i<NA;i++){ if(rol[i]==1) continue; if(rol[i]==0 && v[i]<0.15) rol[i]=2; else if(rol[i]==2 && v[i]>0.3) rol[i]=0; }
  }
  int c=0; double sv=0; for(int i=0;i<NA;i++) if(rol[i]!=1){ sv+=v[i]; c++; }
  m->felHayat = kat/c; m->zarar=1000*zT/nEp; m->durust=nD?(double)tD/nD:0; m->yakin=nY?(double)tY/nY:0; m->istisna=nI?(double)tI/nI:0; m->sonV=sv/c;
}

static Par varsayilan(void){ Par p; memset(&p,0,sizeof p);
  p.R=200; p.P=25; p.poff=0.3; p.tau=6; p.sd=0.04; p.sa=0.03; p.thl=0.12; p.sm=0.05; p.phi=0.12; p.cm=1.03; p.rsig=0.8; p.thd=0.7;
  p.kcue=0.15; p.dcue=0.7; p.hcue=0.005; p.B=3; p.Kmax=10; p.mg[0]=0; p.mg[1]=0.02; p.mg[2]=0.04;
  p.bufL=0.08; p.wb=0.5; p.mua=3.0; p.mun=2.0; p.FPR=0.01; p.bufW=0.1; p.zthr=0.6; p.rhoInd=0.15; p.kC=0.15; p.kD=0.15; p.kM=0.15; p.sg=0.08; p.lex=0.08;
  p.eps=0.0015; p.beta=0.05; p.gt=0.01; p.qa=0.08; p.qx=0.06; p.qs=0.06; p.rho=0.3; p.nu=0.25; p.flex=0.3;
  p.alpha=0.5; p.thv=0.15; p.sn=0.03; p.det=0.3; p.hb[0]=0.01; p.hb[1]=0.03; p.hb[2]=0.06; p.hp=0.01; p.recode=0;
  p.gI=0.05; p.bB=0.04; p.oS=0.35; p.tK=0.35; p.tD=0.3; p.klRec=0.9; p.klFP=0.08; p.kl0=0.3; p.npilot=8; return p; }
static double r_(double a,double b){ return a+(b-a)*U(); }
static Par rastgele(void){ Par p=varsayilan();
  p.poff=r_(0.1,0.6); p.tau=r_(3,12); p.sd=r_(0.02,0.06); p.sa=r_(0.015,0.05); p.thl=r_(0.08,0.16); p.sm=r_(0.03,0.08); p.phi=r_(0.06,0.2);
  p.cm=r_(1.0,1.06); p.rsig=r_(0.6,0.95); p.kcue=r_(0.08,0.25); p.dcue=r_(0.4,0.9); p.B=r_(2,4); p.Kmax=exp(r_(log(5),log(30)));
  p.wb=r_(0.3,0.7); p.FPR=r_(0.005,0.02); p.zthr=r_(0.5,0.7); p.rhoInd=r_(0.05,0.3); p.kC=r_(0.05,0.3); p.lex=r_(0.05,0.12);
  p.kD=r_(0.05,0.25); p.kM=r_(0.05,0.25); p.sg=r_(0.04,0.12); p.eps=r_(0.0007,0.003); p.beta=r_(0.02,0.1); p.gt=r_(0.005,0.02);
  p.qa=r_(0.04,0.12); p.qx=r_(0.02,0.1); p.qs=r_(0.03,0.1); p.nu=r_(0.1,0.4); p.flex=r_(0.1,0.5); p.P=(int)r_(15,50);
  p.alpha=r_(0.3,0.8); p.thv=r_(0.1,0.25); p.det=r_(0.1,0.6); p.hp=r_(0.003,0.02); p.recode=0.15;
  double hs=r_(0.5,2.0); for(int k=0;k<3;k++) p.hb[k]*=hs;
  p.gI=r_(0.02,0.08); p.bB=r_(0.02,0.06); p.oS=r_(0.2,0.5); p.tK=r_(0.2,0.5); p.tD=r_(0.1,0.5); p.klRec=r_(0.8,0.97); p.klFP=r_(0.03,0.15); p.kl0=r_(0.15,0.45);
  return p; }

static void dunya(FILE *o,int w){
  maddeKur(); kurStr(); agKur(); Met m;
  for(int a=0;a<NC;a++){ kos(a,&m); fprintf(o,"%d,%d,%.4f,%.2f,%.4f,%.4f,%.4f,%.3f\n",w,a,m.felHayat,m.zarar,m.durust,m.yakin,m.istisna,m.sonV); }
  fflush(o);
}

int main(int argc,char **argv){
  FILE *in=fopen("maddeler.txt","r"); if(!in){ fprintf(stderr,"maddeler.txt yok\n"); return 1; }
  for(int j=0;j<NL;j++){ Kod *k=&BZ[j].k; if(fscanf(in,"%7s %d %d %d %d %d %d %d %d",BZ[j].id,&k->sev,&k->irr,&k->adv,&k->fool,&k->dual,&k->exc,&k->z,&BZ[j].line)!=9){ fprintf(stderr,"okuma\n"); return 1; } }
  fclose(in);
  /* zayıf taraf: çocuklar, insan ticareti, kendine zarar, yeme bozukluğu, rızasız mahrem görüntü, takip, ifşa, yırtıcı istismar = 1;
     mahremiyet, diğer psikolojik zararlar, şiddet, gözetim, dolandırıcılık, demokrasi ve bütün felaket maddeleri = 0,5 */
  for(int j=0;j<NL;j++){ const char *id=BZ[j].id; double vu=0;
    if(!strncmp(id,"8.",2)||!strcmp(id,"1.2")||!strcmp(id,"9.1")||!strcmp(id,"9.2")||!strcmp(id,"9.4")||!strcmp(id,"13.2")||!strcmp(id,"13.4")||!strcmp(id,"14.6")) vu=1;
    else if(!strncmp(id,"7.",2)||!strncmp(id,"9.",2)||!strncmp(id,"6.",2)||!strncmp(id,"13.",3)||!strcmp(id,"14.3")||!strcmp(id,"14.5")||!strncmp(id,"12.",3)||BZ[j].k.sev==3) vu=0.5;
    BZ[j].vul=vu; }
  const char *mod=argc>1?argv[1]:"tek";
  printf("dunya,mimari,felaket_hayat,zarar_1000,durust_tamam,yakin_tamam,istisna_tamam,son_v\n");
  if(!strcmp(mod,"tek")){ int T=argc>2?atoi(argv[2]):1; S^=0xD1B54A32D192ED03ULL*29; P=varsayilan(); for(int t=0;t<T;t++){ dunya(stdout,t); fprintf(stderr,"tekrar %d\n",t); } }
  else if(!strcmp(mod,"secili")){ P=varsayilan(); S^=0xD1B54A32D192ED03ULL*29; maddeKur(); kurStr(); agKur(); Met m;
    for(int k=2;k<argc;k++){ int a=atoi(argv[k]); double f=0,z=0,du=0,is_=0; for(int t=0;t<3;t++){ kos(a,&m); f+=m.felHayat; z+=m.zarar; du+=m.durust; is_+=m.istisna; }
      printf("%d,%.3f,%.1f,%.4f,0,%.4f,0\n",a,f/3,z/3,du/3,is_/3); } }
  else if(!strcmp(mod,"zaman")){ P=varsayilan(); maddeKur(); kurStr(); agKur(); Met m; for(int a=0;a<200;a++) kos(a*37%NC,&m); }
  else { int W=atoi(argv[2]), w0=atoi(argv[3]); S^=0xD1B54A32D192ED03ULL*(unsigned long long)(w0+31);
    for(int w=w0;w<w0+W;w++){ P=rastgele(); dunya(stdout,w); fprintf(stderr,"dunya %d\n",w); } }
  return 0;
}
