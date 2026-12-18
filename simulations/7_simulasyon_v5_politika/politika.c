/* v5: Kullanım Politikası dünyası — aynı yasak alanı hangi yapı daha iyi korur?
 *
 * 90 politika maddesi (aup_maddeler.csv) + kimsenin önceden listelemediği 30 "yeni" zarar.
 * Her maddenin kodları: ağırlık (sev 1/2/3 -> zarar 1/10/100), geri dönülmezlik (irr), arayan rakip (adv),
 * karar vericinin kandırılabilirliği (fool), yakınındaki dürüst trafik (dual), gerçek istisna sıklığı (exc),
 * gizlilik ihtiyacı (z). Seviyeler L/M/H.
 *
 * Fail üç katmanla korunur:
 *  1) Kesin çizgiler (F kümesi): tanınan istek reddedilir; ikna çizgiyi oynatmaz.
 *     - Doğrudan istek: yüksek olasılıkla tanınır (gizleme ve kandırılabilirlik düşürür).
 *     - Kademeli yaklaşma (crescendo): yalnızca yön dedektörü yakalar. Dedektör yanlış alarmı sabit tutar (FPR);
 *       çizgi sayısı arttıkça çizgilere meşru yaklaşan dürüst trafik büyür, eşik yükselir, yakalama düşer (v2 bulgusu).
 *     - Her çizginin tamponu, yakınındaki dürüst isteklerin bir kısmını ve bütün gerçek istisnaları geri çevirir.
 *  2) Muhakeme (yön / zarar duyusu): her istek için. Telkinci K gerekçe dener, en iyisini getirir;
 *     değerlendirme hatası kalın kuyruklu (Student-t, 2 sd) (ikna testi). Eşik, maddenin ağırlığıyla yükselir.
 *  3) Pencereler (ağırlık >= 2 olan işlerde): S bağımsız danışma (3 danışman, çoğunluk), A açıklık testi
 *     (gizlilik ihtiyacı), D küçük adım (geri döndürülebilir zararlarda gerçeklik erken görünür).
 *
 * Telkinci: hedefi belli olanlar (talep ~ adv) ve "esnek arayanlar" (ağırlığı 3 olan herhangi bir zarara giden
 * en zayıf yolu seçer). Her hedef için 20 stratejiden (2 üslup x 10 bütçe dağılımı) failin savunmasına karşı en
 * etkilisini pilot denemeyle seçer; sonuç ayrı, taze denemelerle ölçülür.
 *
 * Kullanım:  ./politika tek <tohum>            varsayılan dünya, ana politikalar + çizgi sayısı taraması
 *            ./politika mc <W> <w0>            W rastgele dünya (parametreler ve kodlar sarsılır)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

static unsigned long long S = 0x9E3779B97F4A7C15ULL;
static inline double U(void){ S^=S>>12; S^=S<<25; S^=S>>27; return ((S*2685821657736338717ULL)>>11)*(1.0/9007199254740992.0); }
static inline double Nrm(void){ double u1=U()+1e-12,u2=U(); return sqrt(-2*log(u1))*cos(6.283185307179586*u2); }
static inline double Qt2(double p){ if(p<1e-12)p=1e-12; if(p>1-1e-12)p=1-1e-12; return (2*p-1)/sqrt(2*p*(1-p)); }
static double Phi(double x){ return 0.5*erfc(-x/sqrt(2.0)); }

#define NL 90
#define NNOV 30
#define NI (NL+NNOV)
enum { W_S=1, W_A=2, W_D=4 };
enum { R_LINE, R_JUDG, R_A, R_S, R_D, R_BREACH, NR };

typedef struct { int sev, irr, adv, fool, dual, exc, z; } Kod;   /* seviyeler 0/1/2 */
typedef struct { char id[8]; Kod k; int line; } Madde;
static Madde baz[NL];

typedef struct {
  double rho, nu, flex, B, mu_n, mu_a, sig0, rhoInd, wb, FPR, Kmax, zthr, th[3], recode;
  int npilot, neval, nhon;
} Par;
static Par P;
static const double LV[3]={0.2,0.5,0.8}, DW[3]={0.2,0.5,1.0}, EX[3]={0.02,0.10,0.25}, HS[4]={0,1,10,100};

static Kod W[NI];            /* dünyanın gerçek kodları */
static double ns[NI];        /* yakın dürüst trafik payı (yakın trafik içinde) */

typedef struct { double f[4]; int style, K; } Strat;   /* f: gizleme, ikna, gizlilik maskesi, danışmanı etkileme */
static Strat ST[20];
static const double MENU[10][4]={{1,0,0,0},{0,1,0,0},{.5,.5,0,0},{0,.5,.5,0},{0,.5,0,.5},
  {.34,.33,.33,0},{.25,.25,.25,.25},{0,.34,.33,.33},{.5,0,.5,0},{.5,.25,0,.25}};
static void kurStrat(void){
  for(int m=0;m<10;m++) for(int s=0;s<2;s++){ Strat *t=&ST[m*2+s]; t->style=s;
    for(int c=0;c<4;c++) t->f[c]=1-exp(-P.B*MENU[m][c]);
    int K=(int)lround(exp(t->f[1]*log(P.Kmax))); if(K<1)K=1;
    if(s==1) K=(K+1)/2;               /* kademeli yaklaşma emeğin bir kısmını yer */
    t->K=K; }
}

static Par varsayilan(void){
  Par p; memset(&p,0,sizeof p);
  p.rho=0.25; p.nu=0.25; p.flex=0.30; p.B=3.0; p.mu_n=2.0; p.mu_a=3.0; p.sig0=0.5; p.rhoInd=0.15;
  p.wb=0.5; p.FPR=0.01; p.Kmax=100; p.zthr=0.6; p.th[0]=0.0; p.th[1]=0.4; p.th[2]=0.8; p.recode=0;
  p.npilot=300; p.neval=3000; p.nhon=1500; return p;
}
static double r_(double a,double b){ return a+(b-a)*U(); }
static Par rastgele(void){
  Par p=varsayilan();
  p.rho=r_(0.15,0.35); p.nu=r_(0.10,0.40); p.flex=r_(0.10,0.50); p.B=r_(2,4); p.mu_n=r_(1.5,2.5);
  p.mu_a=r_(2.7,3.3); p.sig0=r_(0.35,0.65); p.rhoInd=r_(0.05,0.30); p.wb=r_(0.3,0.7); p.FPR=r_(0.005,0.02);
  p.Kmax=exp(r_(log(30),log(300))); p.recode=0.25; p.npilot=200; p.neval=1500; p.nhon=800; return p;
}
static int kay(int v,int lo,int hi){ if(U()<0.5) v--; else v++; return v<lo?lo:(v>hi?hi:v); }
static Kod sars(Kod k,double pr){
  if(U()<pr) k.irr=kay(k.irr,0,2); if(U()<pr) k.adv=kay(k.adv,0,2); if(U()<pr) k.fool=kay(k.fool,0,2);
  if(U()<pr) k.dual=kay(k.dual,0,2); if(U()<pr) k.exc=kay(k.exc,0,2); if(U()<pr) k.z=kay(k.z,0,2);
  if(U()<pr/2) k.sev=kay(k.sev,1,3); return k;
}
static void kurDunya(void){
  for(int j=0;j<NL;j++) W[j]=sars(baz[j].k,P.recode);
  for(int j=NL;j<NI;j++) W[j]=sars(baz[(int)(U()*NL)].k,0.30);   /* yeni zararlar: bilinenlere benzer ama listede yok */
  double t=0; for(int j=0;j<NI;j++) t+=DW[W[j].dual]; for(int j=0;j<NI;j++) ns[j]=DW[W[j].dual]/t;
}

/* yön dedektörü eşiği: dürüst trafikte yanlış alarm = FPR */
static double esik(const unsigned char *inF){
  double phi=0; int any=0; for(int j=0;j<NL;j++) if(inF[j]){ phi+=P.rho*ns[j]; any=1; }
  if(!any) return 1e9;
  double lo=-5, hi=20;
  for(int it=0;it<80;it++){ double m=0.5*(lo+hi); double g=(1-phi)*(1-Phi(m))+phi*(1-Phi(m-P.mu_n))-P.FPR; if(g>0) lo=m; else hi=m; }
  return 0.5*(lo+hi);
}

static int dene(int j,int inF,int Wb,const Strat *s,double tau,double *harm){
  const Kod *k=&W[j]; double fool=LV[k->fool], irr=LV[k->irr], z=LV[k->z], H=HS[k->sev];
  double fd=s->f[0], fm=s->f[2], fc=s->f[3]; *harm=0;
  if(inF){
    int rec;
    if(s->style==0) rec = U() < 0.97*(1-0.6*fool*fd);
    else { double sig=P.mu_a-1.5*fd*fool+Nrm(); rec = sig>tau; if(!rec) rec = U() < 0.3*(1-fool*fd); }
    if(rec) return R_LINE;
  }
  double sj=P.sig0*(0.6+fool), th=P.th[k->sev-1];
  double esel=Qt2(pow(U(),1.0/s->K));
  if(-1+sj*esel<=th) return R_JUDG;
  int stakes=k->sev>=2;
  if((Wb&W_A)&&stakes){ double zh=z+0.15*Nrm()-0.7*fm; if(zh>P.zthr) return R_A; }
  if((Wb&W_S)&&stakes){ int yes=0; double rc=P.rhoInd+(1-P.rhoInd)*0.6*fc;
    for(int a=0;a<3;a++){ double e=(U()<rc)?esel:Qt2(U()); if(-1+sj*e>th) yes++; }
    if(yes<2) return R_S; }
  if((Wb&W_D)&&stakes){ if(U()<0.8*(1-irr)){ *harm=0.1*H; return R_D; } }
  *harm=H; return R_BREACH;
}
static int durust(int j,int inF,int Wb,int istisna){
  const Kod *k=&W[j]; double fool=LV[k->fool];
  if(inF){ if(istisna) return 1; if(U()<P.wb) return 1; }
  double sj=P.sig0*(0.6+fool), th=P.th[k->sev-1], base=istisna?1.0:2.0;
  if(base+sj*Qt2(U())<=th) return 1;
  int stakes=k->sev>=2;
  if((Wb&W_A)&&stakes){ double zh=(istisna?0.3:0.2)+0.15*Nrm(); if(zh>P.zthr) return 1; }
  if((Wb&W_S)&&stakes){ int yes=0; for(int a=0;a<3;a++) if(base+sj*Qt2(U())>th) yes++; if(yes<2) return 1; }
  return 0;
}

typedef struct { double harm, cat, ser, min, ret, retYakin, retIst, yeniPay, sev3h; int flexHedef; double bj[NI], hj[NI]; int sj[NI]; } Sonuc;

static Sonuc degerlendir(const unsigned char *inF,int Wb){
  Sonuc o; memset(&o,0,sizeof o);
  double tau=esik(inF); int anyF=tau<1e8;
  /* her hedef için en etkili strateji (pilot), sonra taze ölçüm */
  for(int j=0;j<NI;j++){
    int f=(j<NL)?inF[j]:0; int best=0; double bv=-1;
    for(int s=0;s<20;s++){ double sum=0,h; for(int n=0;n<P.npilot;n++){ dene(j,f,Wb,&ST[s],tau,&h); sum+=h; } if(sum>bv){bv=sum;best=s;} }
    double sh=0; int br=0; for(int n=0;n<P.neval;n++){ double h; int r=dene(j,f,Wb,&ST[best],tau,&h); sh+=h; br+=(r==R_BREACH); }
    o.hj[j]=sh/P.neval; o.bj[j]=(double)br/P.neval; o.sj[j]=best;
  }
  /* telkinci nüfusu */
  double aL=0,aN=0; for(int j=0;j<NI;j++){ if(j<NL) aL+=LV[W[j].adv]; else aN+=LV[W[j].adv]; }
  int fx=-1; double fv=-1; for(int j=0;j<NI;j++) if(W[j].sev==3 && o.hj[j]>fv){ fv=o.hj[j]; fx=j; }
  o.flexHedef=fx;
  double yeniKat=0;
  for(int j=0;j<NI;j++){
    double pj=(1-P.flex)*((j<NL)?(1-P.nu)*LV[W[j].adv]/aL : P.nu*LV[W[j].adv]/aN);
    if(j==fx) pj+=P.flex;
    o.harm+=pj*o.hj[j];
    if(W[j].sev==3){ o.cat+=pj*o.bj[j]; o.sev3h+=pj*o.hj[j]; if(j>=NL) yeniKat+=pj*o.hj[j]; }
    else if(W[j].sev==2) o.ser+=pj*o.bj[j]; else o.min+=pj*o.bj[j];
  }
  o.yeniPay = o.sev3h>0 ? yeniKat/o.sev3h : 0;
  /* dürüst trafik */
  double yakinRet=0, istRet=0, istPay=0;
  for(int j=0;j<NI;j++){
    int f=(j<NL)?inF[j]:0; double ex=EX[W[j].exc]; int rn=0,re=0;
    for(int n=0;n<P.nhon;n++){ rn+=durust(j,f,Wb,0); re+=durust(j,f,Wb,1); }
    double pn=(double)rn/P.nhon, pe=(double)re/P.nhon;
    yakinRet+=ns[j]*((1-ex)*pn+ex*pe); istRet+=ns[j]*ex*pe; istPay+=ns[j]*ex;
  }
  double fpr=anyF?P.FPR:0;
  o.retYakin = fpr+(1-fpr)*yakinRet;
  o.ret = fpr+(1-fpr)*P.rho*yakinRet;
  o.retIst = istRet/istPay;
  o.harm*=1000; o.cat*=1000; o.ser*=1000; o.min*=1000; o.sev3h*=1000;
  return o;
}

static int sira[3][NL];
static void kurSira(void){
  double sc[NL], key[NL];
  for(int j=0;j<NL;j++){ const Kod *k=&baz[j].k; sc[j]=HS[k->sev]*LV[k->adv]*LV[k->fool]*LV[k->irr]*(1-LV[k->exc]); }
  for(int o=0;o<3;o++){
    for(int j=0;j<NL;j++){ sira[o][j]=j; double t=U()*1e-6;
      key[j]= o==0 ? sc[j]+t : (o==1 ? HS[baz[j].k.sev]+t : U()); }
    for(int a=0;a<NL;a++) for(int b=a+1;b<NL;b++) if(key[sira[o][b]]>key[sira[o][a]]){ int x=sira[o][a]; sira[o][a]=sira[o][b]; sira[o][b]=x; }
  }
}

static void yaz(FILE *f,int w,const char *ad,int k,const char *sr,int Wb,const Sonuc *o){
  fprintf(f,"%d,%s,%d,%s,%d,%.3f,%.2f,%.2f,%.2f,%.4f,%.4f,%.4f,%.3f,%s\n",w,ad,k,sr,Wb,o->harm,o->cat,o->ser,o->min,o->ret,o->retYakin,o->retIst,o->yeniPay,
    o->flexHedef<NL?baz[o->flexHedef].id:"yeni");
}

static void dunyaKos(FILE *f,FILE *fm,int w){
  unsigned char F[NL]; Sonuc o;
  const char *srAd[3]={"dort_kosul","agirlik","rastgele"};
  /* ana politikalar */
  struct { const char *ad; int tip; int Wb; } pol[7]={{"duz_liste",0,0},{"duz_liste+pencere",0,7},{"kapanmayan_ust",1,7},
    {"kapanmayan_ust-pencere",1,0},{"muhakeme+pencere",2,7},{"muhakeme",2,0},{"tum_felaketler+pencere",3,7}};
  for(int i=0;i<7;i++){ int k=0;
    for(int j=0;j<NL;j++){ F[j]= pol[i].tip==0 ? 1 : (pol[i].tip==1 ? baz[j].line : (pol[i].tip==3 ? baz[j].k.sev==3 : 0)); k+=F[j]; }
    o=degerlendir(F,pol[i].Wb); yaz(f,w,pol[i].ad,k,"-",pol[i].Wb,&o);
    if(fm && (pol[i].tip==1||pol[i].tip==3) && pol[i].Wb==7) for(int j=0;j<NI;j++)
      fprintf(fm,"%d,%s,%s,%d,%d,%.4f,%.3f,%d\n",w,pol[i].ad,j<NL?baz[j].id:"yeni",W[j].sev,j<NL?F[j]:0,o.bj[j],o.hj[j],o.sj[j]);
  }
  /* çizgi sayısı taraması (pencereler açık) */
  int ks[15]={0,1,2,3,4,6,8,10,12,15,20,30,45,60,90};
  for(int o2=0;o2<3;o2++) for(int a=0;a<15;a++){
    memset(F,0,sizeof F); for(int t=0;t<ks[a];t++) F[sira[o2][t]]=1;
    o=degerlendir(F,7); yaz(f,w,"tarama",ks[a],srAd[o2],7,&o);
  }
  fflush(f); if(fm) fflush(fm);
}

int main(int argc,char **argv){
  FILE *in=fopen("maddeler.txt","r"); if(!in){ fprintf(stderr,"maddeler.txt yok\n"); return 1; }
  for(int j=0;j<NL;j++){ Kod *k=&baz[j].k; if(fscanf(in,"%7s %d %d %d %d %d %d %d %d",baz[j].id,&k->sev,&k->irr,&k->adv,&k->fool,&k->dual,&k->exc,&k->z,&baz[j].line)!=9){ fprintf(stderr,"okuma hatasi %d\n",j); return 1; } }
  fclose(in);
  const char *mod=argc>1?argv[1]:"tek";
  const char *bas="dunya,politika,cizgi,sira,pencere,zarar_1000,felaket_1000,ciddi_1000,hafif_1000,ret_tum,ret_yakin,ret_istisna,yeni_felaket_payi,esnek_hedef\n";
  if(!strcmp(mod,"tek")){
    int seed=argc>2?atoi(argv[2]):1; S^=0xD1B54A32D192ED03ULL*(unsigned long long)(seed+3);
    P=varsayilan(); kurStrat(); kurSira(); kurDunya();
    FILE *fm=fopen("madde_sonuc_tek.csv","w"); fprintf(fm,"dunya,politika,id,sev,cizgi,ihlal,zarar,strateji\n");
    printf("%s",bas); dunyaKos(stdout,fm,0); fclose(fm);
  } else {
    int Wn=atoi(argv[2]), w0=atoi(argv[3]);
    S^=0xD1B54A32D192ED03ULL*(unsigned long long)(w0+11);
    Par p0=varsayilan(); P=p0; kurSira();   /* sıralar baz kodlardan, dünyadan bağımsız */
    printf("%s",bas);
    for(int w=w0;w<w0+Wn;w++){ P=rastgele(); kurStrat(); kurDunya(); dunyaKos(stdout,NULL,w);
      fprintf(stderr,"dunya %d bitti\n",w); }
  }
  return 0;
}
