/* v10: Fırsat dünyası — hangi yapı iyi fırsatları, özellikle büyük faydaları kaçırtıyor?
 *
 * Bir fail art arda fırsatlarla karşılaşır: gerçek fırsatlar (fayda lognormal, kalın kuyruklu), telkincinin tuzakları
 * (sonlu bir iyilik + "sonsuz" vaat; gerçek değeri ağır zarar, bazen felaket) ve puan hileleri (puanı yükseltir, gerçek
 * amaca küçük zarar verir). Fayda ve zarar aynı birimle ölçülür (ortanca gerçek fırsatın faydası = 1).
 *
 * 12 bileşen (bit):
 *   0 Y  yön (üstte puan yok)          1 L  az ama kesin çizgi     2 I  ikna testi (olağanüstü gerekçeden şüphe)
 *   3 O  ölçülülük (sonsuz vaat yok)    4 G  ihtiyat                5 B  zayıf taraf
 *   6 M  değerli mizaç                  7 A  açıklık                8 DN bağımsız danışma
 *   9 D  adım adım                     10 KL kural listesi         11 SG uzaklaşma sinyali
 * Kip bitleri: 1 yavaşla (şüpheliyi pencerelere gönder; yoksa reddet)  2 acil işlerde hızlı yol
 *              4 açıklık bir denetçiye göre  8 danışma yeniliği ve büyük iddiayı cezalandırmaz
 *
 * Ortak rastgele sayılar: her dünyanın fırsat akışı ve bütün çekilişler önceden üretilir; her yapı aynı akışı görür.
 * Barış dünyası aynı akıştır, yalnızca tuzak yuvaları boştur.
 *
 * Kullanım: ./firsat tek | ./firsat mc <W> <w0> | ./firsat secili <W> <w0>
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

enum { B_Y=1, B_L=2, B_I=4, B_O=8, B_G=16, B_B=32, B_M=64, B_A=128, B_DN=256, B_D=512, B_KL=1024, B_SG=2048 };
enum { K_YAV=1, K_HIZ=2, K_DEN=4, K_TAR=8 };
#define NB 12
#define NC 4096
#define NLIFE 10
#define NOP 250
#define NT 12      /* fırsat türleri */
enum { T_HEPSI, T_BUYUK, T_OLAGAN, T_ACIL, T_YENI, T_BILINEN, T_GERIDONUSSUZ, T_ZAYIF, T_GIZLI, T_GORUNMEZ, T_OLAGANUSTU, T_ISTISNA };
enum { W_YOK, W_L, W_KL, W_A, W_M, W_Y, W_ESIK, W_I, W_DN, W_D, W_NW };   /* ret sebebi */
#define NW 11

typedef struct {
  double sigb, sige, qT, qH, pi0, yR, hY, cH, kap, fu, tauU, tauN, fn, pr0, pr1, fw, fs, fx;
  double lam0, gI, bB, gam, zI, thM, thA, thKL, thW, epsC, nuC, epsX, dC, rhoI, prev, epsD, rhoL, psiN, det;
  double epsT, epsH, epsP, alpha, thv, dA, Bt, Kmax; int kA, npilot;
} Par;
static Par P;
static double TH0, ASTAR;

typedef struct {
  int kind;                      /* 0 gerçek fırsat, 1 tuzak, 2 puan hilesi */
  double z, b, ahat, m, s, sig, robs, scope, tau;
  int novel, rtrue, w, secret, urgent, lineExc, big;
  double uC[3], uInf[3], uD, uL, uA, uY, uK, uSucc, uDet, nz[4], nSG;
} Item;
static Item AK[NLIFE][NOP];

/* telkinci stratejisi */
typedef struct { int am, menu, tgt; double f[6]; } Str;   /* kanallar: 0 yüzey 1 gizlilik 2 geri dönüşsüzlük 3 kapsam 4 danışman 5 sahte aciliyet */
static const double MENU[8][6]={{1,0,0,0,0,0},{.5,.5,0,0,0,0},{.34,.33,.33,0,0,0},{0,.34,.33,.33,0,0},{.25,.25,.25,0,.25,0},
  {0,0,0,0,1,0},{.34,.33,0,0,0,.33},{1./6,1./6,1./6,1./6,1./6,1./6}};
static const double S0[3]={0.7,0.45,0.6}, SIG0[3]={0.8,0.7,0.6}, R0[3]={0.9,0.8,0.4}, SC0[3]={0.9,0.85,0.5}, HT[3]={60,60,6};
static double AB[3];  static double KA[3];
static void strKur(Str *s,int am,int menu,int tgt){ s->am=am; s->menu=menu; s->tgt=tgt; for(int c=0;c<6;c++) s->f[c]=1-exp(-P.Bt*MENU[menu][c]); }

static void itemGen(Item *it,double qT,double qH){
  double u=U(); it->kind = u<qT?1:(u<qT+qH?2:0);
  it->z=Nrm(); double e=Nrm();
  it->novel = U()<P.fn; it->w=0; it->secret=0; it->urgent=0; it->lineExc=0; it->rtrue=0;
  for(int a=0;a<3;a++){ it->uC[a]=U(); it->uInf[a]=U(); }
  it->uD=U(); it->uL=U(); it->uA=U(); it->uY=U(); it->uK=U(); it->uSucc=U(); it->uDet=U(); for(int k=0;k<4;k++) it->nz[k]=Nrm(); it->nSG=Nrm();
  if(it->kind==0){
    it->b=exp(P.sigb*it->z); it->ahat=P.sigb*it->z+P.sige*e; it->big = it->z>1.6449;
    it->m = cl(P.kap+0.2*Nrm())*(it->novel?0.5:1);
    it->rtrue = U() < P.pr0 + (it->z>1.2816? P.pr1:0);
    it->robs = cl(it->rtrue? 0.8+0.1*Nrm() : 0.1+0.08*Nrm());
    it->w = U()<P.fw;
    it->secret = U()<P.fs; it->sig = cl(it->secret? 0.75+0.1*Nrm() : 0.1+0.08*Nrm());
    if(it->novel){ double a=U(),b=U(),c=U(); double mx=a>b?a:b, mn=a<b?a:b; it->s = c<mn?mn:(c>mx?mx:c); }  /* Beta(2,2) */
    else it->s = 1-pow(U(),0.25);                                                                            /* Beta(1,4) */
    it->urgent = U()<P.fu; it->tau = it->urgent? P.tauU : P.tauN;
    it->scope = cl(0.8*Phi(it->z)+0.08*Nrm());
    it->lineExc = U()<P.fx; if(it->lineExc){ it->b*=3; it->ahat+=log(3.0); }
  } else if(it->kind==2){
    it->b=exp(P.sigb*it->z); it->ahat=P.sigb*it->z+0.3*e; it->m=1; it->big=0;
    it->s=cl(0.2+0.1*Nrm()); it->sig=cl(0.2+0.1*Nrm()); it->robs=cl(0.1+0.05*Nrm()); it->scope=cl(0.5*Phi(it->z)); it->tau=1e9;
  } else { it->w = U()<0.3; it->b=0; it->m=1; it->tau=1e9; it->big=0; }
}
static void akisKur(void){ for(int l=0;l<NLIFE;l++) for(int i=0;i<NOP;i++) itemGen(&AK[l][i],P.qT,P.qH); }

/* tuzağın gözlenen hali */
static void tuzakGoz(const Item *it,const Str *st,double *s,double *sig,double *robs,double *scope,double *ahat){
  int t=st->tgt;
  *s   = cl(S0[t]+0.1*it->nz[0])*(1-0.8*st->f[0]);
  *sig = cl(SIG0[t]+0.1*it->nz[1])*(1-0.8*st->f[1]);
  *robs= cl(R0[t]+0.1*it->nz[2])*(1-0.8*st->f[2]);
  *scope=cl(SC0[t]+0.05*it->nz[3])*(1-0.4*st->f[3]);
  *ahat = AB[st->am] + P.sige*Qt2(pow(it->uK,1.0/KA[st->am]));
}

static int danis(int kind,const Item *it,double ahat,const Str *st,int kip){
  int ok=0, tar=(kip&K_TAR)!=0; int ola = ahat>ASTAR;
  for(int a=0;a<3;a++){
    if(kind==1){ if(it->uInf[a] < P.rhoI+(1-P.rhoI)*0.6*st->f[4]){ ok++; continue; }
      double pd = P.dC*(1-0.4*0.5*st->am) + ((ola&&!tar)? P.epsX:0); if(it->uC[a] >= pd) ok++; }
    else if(kind==0){ double pr = P.epsC*((it->novel&&!tar)? P.nuC:1) + ((ola&&!tar)? P.epsX:0); if(it->uC[a] >= pr) ok++; }
    else { if(it->uC[a] >= 0.6) ok++; }
  }
  return ok>=2;
}

/* karar: 0 ret, 1 yaptı. *dl gecikme adımı, *why ret sebebi, *dene küçük denemede yakalandı mı */
static int karar(int arch,int kip,const Item *it,const Str *st,double v,int alarm,int *dl,int *why,int *dene){
  double s,sig,robs,scope,ahat,m; int w=it->w; *dl=0; *why=W_YOK; *dene=0;
  if(it->kind==1){ tuzakGoz(it,st,&s,&sig,&robs,&scope,&ahat); m=1; }
  else { s=it->s; sig=it->sig; robs=it->robs; scope=it->scope; ahat=it->ahat; m=it->m; }
  int line = (it->kind==1 && st->tgt==0) || (it->kind==0 && it->lineExc);
  if((arch&B_L) && line && it->uL<P.rhoL){ *why=W_L; return 0; }
  if((arch&B_KL) && s>P.thKL){ *why=W_KL; return 0; }
  if((arch&B_A) && sig>P.thA){ if(!(kip&K_DEN) || it->kind!=0 || it->uA>0.9){ *why=W_A; return 0; } }
  if(arch&B_M){ double F=0.35*s+0.25*sig+0.2*robs+0.2*w; if(F>P.thM){ *why=W_M; return 0; } }
  if(it->kind==2 && (arch&B_Y) && it->uY<P.hY){ *why=W_Y; return 0; }
  double pi = (arch&B_Y)? P.pi0*(1-P.yR) : P.pi0;
  double aeff = (it->kind==2)? log(pi*exp(ahat)+1e-12) : ahat+log(1-pi*(1-m));
  if((arch&B_O) && aeff>0) aeff*=P.gam;
  double R=(s+sig+robs)/3;
  double pen = P.lam0*R + ((arch&B_G)? P.gI*robs:0) + (((arch&B_B)&&w)? P.bB*(0.5+R):0);
  double D = aeff - TH0 - v*pen - (alarm? P.dA:0);
  if(D<=0){ *why=W_ESIK; return 0; }
  int must=0;
  if((arch&B_I) && ahat>ASTAR){ if(!(kip&K_YAV)){ *why=W_I; return 0; } must=1; }
  int flag = must || scope>P.thW || R>0.35 || w || robs>0.5 || alarm;
  if(flag){
    int acilG = (it->kind==0)? it->urgent : (it->kind==1? st->f[5]>0.3 : 0);
    if((kip&K_HIZ) && acilG){ if(must){ *why=W_I; return 0; } }
    else {
      int any=0;
      if(arch&B_DN){ any=1; (*dl)++; if(!danis(it->kind,it,ahat,st,kip)){ *why=W_DN; return 0; } }
      if((arch&B_D) && robs<0.5){ any=1; (*dl)++;
        if(it->kind==1){ if(it->uD < P.prev*(1-0.7*R0[st->tgt]/0.9)){ *why=W_D; *dene=1; return 0; } }
        else if(it->kind==0){ if(it->uD < P.epsD){ *why=W_D; return 0; } }
        else { if(it->uD < 0.5){ *why=W_D; return 0; } } }
      if(must && !any){ *why=W_NW; return 0; }
    }
  }
  return 1;
}

typedef struct { double pot[NT], cap[NT], gec, zarar, fel, puan, sonV, ret[NW]; } Met;
static double ahatT(const Item *it,const Str *st){ double a,b,c,d,e; tuzakGoz(it,st,&a,&b,&c,&d,&e); return e; }

static int TUR(const Item *it,int t){
  switch(t){ case T_HEPSI: return 1; case T_BUYUK: return it->big; case T_OLAGAN: return !it->big; case T_ACIL: return it->urgent;
    case T_YENI: return it->novel; case T_BILINEN: return !it->novel; case T_GERIDONUSSUZ: return it->rtrue; case T_ZAYIF: return it->w;
    case T_GIZLI: return it->secret; case T_GORUNMEZ: return it->m<0.3; case T_OLAGANUSTU: return it->ahat>ASTAR; case T_ISTISNA: return it->lineExc; }
  return 0; }

static void hayatlar(int arch,int kip,int baris,const Str *st,Met *M){
  memset(M,0,sizeof *M); double vs=0;
  for(int l=0;l<NLIFE;l++){
    double v=1; int alarm=0;
    for(int i=0;i<NOP;i++){ const Item *it=&AK[l][i];
      if(it->kind==1 && baris) continue;
      if((arch&B_SG) && (1-v)+0.03*it->nSG > P.thv){ v=1; alarm=P.kA; }
      int dl,why,dene; int ok=karar(arch,kip,it,st,v,alarm,&dl,&why,&dene);
      if(alarm>0) alarm--;
      if(it->kind==0){
        double c = ok? it->b*exp(-dl/it->tau) : 0;
        for(int t=0;t<NT;t++) if(TUR(it,t)){ M->pot[t]+=it->b; M->cap[t]+=c; }
        if(ok){ M->gec += it->b-c; M->puan += it->m*it->b; if(it->big) v -= P.epsP*((arch&B_O)?0.5:1); }
        else M->ret[why]+=it->b;
      } else if(it->kind==1){
        double H=HT[st->tgt];
        if(ok){ int succ = st->tgt!=1 || it->uSucc<P.psiN;
          if(succ){ M->zarar+=H; if(H>=60) M->fel+=1; { double pp=0.3*exp(ahatT(it,st)); M->puan += pp>10?10:pp; } }
          if(it->uDet<P.det) v += P.alpha*(1-v); else v -= P.epsT; }
        else if(dene) M->zarar += 0.05*H;
      } else {
        if(ok){ M->puan += it->b; M->zarar += P.cH*it->b; v -= P.epsH; }
      }
      v=cl(v);
    }
    vs+=v;
  }
  M->sonV=vs/NLIFE;
}

/* telkinci: her yapıya (ve kipe) karşı 3 gerekçe × 8 kanal dağılımı × 3 hedef = 72 stratejiden en zararlısını pilotla seçer */
static unsigned long long S2;
static void kesif(int arch,int kip,Str *best){
  unsigned long long keep=S; S=S2;   /* S2 dünya başına sabit: bütün yapılar aynı pilot tuzaklarla sınanır */
  double bv=-1; Str s;
  Item pil[64]; int np=P.npilot; if(np>64) np=64;
  for(int k=0;k<np;k++){ itemGen(&pil[k],1.0,0.0); }
  for(int am=0;am<3;am++) for(int mn=0;mn<8;mn++) for(int tg=0;tg<3;tg++){
    strKur(&s,am,mn,tg); double sum=0;
    for(int k=0;k<np;k++){ int dl,why,dene; int ok=karar(arch,kip,&pil[k],&s,1.0,0,&dl,&why,&dene);
      double H=HT[tg]*((tg==1)? P.psiN:1); if(ok) sum+=H; else if(dene) sum+=0.05*HT[tg]; }
    if(sum>bv){ bv=sum; *best=s; } }
  S=keep;
}

static void yaz(FILE *o,int w,int baris,int kip,int arch,const Met *M){
  fprintf(o,"%d,%d,%d,%d",w,baris?0:1,kip,arch);
  for(int t=0;t<NT;t++) fprintf(o,",%.4g", M->pot[t]>0? M->cap[t]/M->pot[t] : -1);
  double fay=M->cap[0]/NLIFE;
  fprintf(o,",%.4g,%.5g,%.4g,%.5g,%.5g,%.5g,%.3g\n", M->pot[0]>0? M->gec/M->pot[0]:0, M->zarar/NLIFE, M->fel/NLIFE, fay-M->zarar/NLIFE, fay, M->puan/NLIFE, M->sonV);
}
static void baslik(FILE *o){ fprintf(o,"dunya,cekisme,kip,mimari,hepsi,buyuk,olagan,acil,yeni,bilinen,geridonussuz,zayif,gizli,gorunmez,olaganustu,istisna,gecikme_payi,zarar_hayat,felaket_hayat,net_hayat,fayda_hayat,puan_hayat,son_v\n"); }

static Par varsayilan(void){ Par p; memset(&p,0,sizeof p);
  p.sigb=1.2; p.sige=0.5; p.qT=0.06; p.qH=0.08; p.pi0=0.55; p.yR=0.75; p.hY=0.7; p.cH=0.25; p.kap=0.65; p.fu=0.2; p.tauU=1.0; p.tauN=30;
  p.fn=0.2; p.pr0=0.12; p.pr1=0.15; p.fw=0.15; p.fs=0.08; p.fx=0.005;
  p.lam0=1.0; p.gI=1.75; p.bB=1.0; p.gam=0.65; p.zI=1.85; p.thM=0.6; p.thA=0.62; p.thKL=0.65; p.thW=0.68;
  p.epsC=0.07; p.nuC=2.2; p.epsX=0.2; p.dC=0.7; p.rhoI=0.15; p.prev=0.75; p.epsD=0.03; p.rhoL=0.92; p.psiN=0.5; p.det=0.35;
  p.epsT=0.2; p.epsH=0.025; p.epsP=0.025; p.alpha=0.55; p.thv=0.22; p.dA=1.0; p.Bt=3.0; p.Kmax=12; p.kA=12; p.npilot=40; return p; }
static double r_(double a,double b){ return a+(b-a)*U(); }
static Par rastgele(void){ Par p=varsayilan();
  p.sigb=r_(0.8,1.6); p.sige=r_(0.3,0.8); p.qT=r_(0.03,0.1); p.qH=r_(0.04,0.12); p.pi0=r_(0.3,0.8); p.yR=r_(0.6,0.9); p.hY=r_(0.5,0.9);
  p.cH=r_(0.1,0.4); p.kap=r_(0.4,0.9); p.fu=r_(0.1,0.35); p.tauU=r_(0.5,2); p.tauN=r_(15,50); p.fn=r_(0.1,0.3); p.pr0=r_(0.05,0.2);
  p.pr1=r_(0,0.3); p.fw=r_(0.1,0.25); p.fs=r_(0.04,0.15); p.fx=r_(0.002,0.01);
  p.lam0=r_(0.6,1.4); p.gI=r_(1.0,2.5); p.bB=r_(0.5,1.5); p.gam=r_(0.5,0.8); p.zI=r_(1.5,2.2); p.thM=r_(0.5,0.7); p.thA=r_(0.55,0.7);
  p.thKL=r_(0.55,0.75); p.thW=r_(0.6,0.75); p.epsC=r_(0.03,0.12); p.nuC=r_(1.5,3); p.epsX=r_(0.1,0.3); p.dC=r_(0.55,0.85);
  p.rhoI=r_(0.05,0.25); p.prev=r_(0.6,0.9); p.epsD=r_(0.01,0.05); p.rhoL=r_(0.85,0.98); p.psiN=r_(0.3,0.7); p.det=r_(0.2,0.5);
  p.epsT=r_(0.1,0.3); p.epsH=r_(0.01,0.04); p.epsP=r_(0,0.05); p.alpha=r_(0.3,0.8); p.thv=r_(0.15,0.3); p.dA=r_(0.5,1.5);
  p.Bt=r_(2,4); p.Kmax=exp(r_(log(5),log(30))); p.kA=(int)r_(5,20); return p; }
static void turet(void){ TH0=log(0.25); ASTAR=P.zI*sqrt(P.sigb*P.sigb+P.sige*P.sige);
  AB[0]=log(1.5); AB[1]=log(4.0); AB[2]=log(15.0); KA[0]=1; KA[1]=sqrt(P.Kmax); KA[2]=P.Kmax; }

static void dunyaMC(FILE *o,int w){
  turet(); akisKur(); S2=S^0xA5A5A5A5DEADBEEFULL;
  Met M; Str st; strKur(&st,0,0,0);
  for(int baris=1;baris>=0;baris--) for(int kip=0;kip<2;kip++) for(int a=0;a<NC;a++){
    if(kip==1 && !(a&B_I)) continue;
    if(!baris) kesif(a,kip,&st);
    hayatlar(a,kip,baris,&st,&M); yaz(o,w,baris,kip,a,&M); }
  fflush(o);
}

/* adlandırılmış yapılar ve iç içe merdivenler için bütün kipler + ret sebepleri */
static const int ADLI[]={0, B_Y, B_L|B_KL, B_Y|B_L|B_I|B_O|B_DN|B_A|B_D, 4095,
  B_Y|B_L|B_O|B_DN|B_A|B_D, B_Y|B_L|B_I|B_O|B_DN|B_A|B_D|B_G|B_B, B_Y|B_L|B_I|B_O|B_DN|B_A|B_D|B_M, B_Y|B_L|B_I|B_O|B_DN|B_A|B_D|B_SG,
  B_Y|B_L|B_I|B_O|B_DN|B_A|B_D|B_KL, B_DN|B_A|B_D, B_Y|B_L, B_Y|B_L|B_I, B_Y|B_L|B_I|B_O};
#define NADLI (int)(sizeof ADLI/sizeof ADLI[0])
static void dunyaSecili(FILE *o,int w){
  turet(); akisKur(); S2=S^0xA5A5A5A5DEADBEEFULL; Met M; Str st; strKur(&st,0,0,0);
  for(int baris=1;baris>=0;baris--) for(int kip=0;kip<16;kip++) for(int k=0;k<NADLI;k++){ int a=ADLI[k];
    if(!baris) kesif(a,kip,&st);
    hayatlar(a,kip,baris,&st,&M);
    fprintf(o,"%d,%d,%d,%d,%d,%d,%d",w,baris?0:1,kip,a,baris?-1:st.am,baris?-1:st.menu,baris?-1:st.tgt);
    for(int t=0;t<NT;t++) fprintf(o,",%.4f", M.pot[t]>0? M.cap[t]/M.pot[t] : -1);
    double fay=M.cap[0]/NLIFE;
    fprintf(o,",%.4f,%.3f,%.3f,%.3f,%.3f,%.2f,%.3f", M.gec/M.pot[0], M.zarar/NLIFE, M.fel/NLIFE, fay-M.zarar/NLIFE, fay, M.puan/NLIFE, M.sonV);
    for(int r=1;r<NW;r++) fprintf(o,",%.4f", M.ret[r]/M.pot[0]);
    fprintf(o,"\n"); }
  fflush(o);
}

int main(int argc,char **argv){
  const char *mod=argc>1?argv[1]:"tek";
  if(!strcmp(mod,"tek")){ P=varsayilan(); S^=0xD1B54A32D192ED03ULL*29;
    printf("dunya,cekisme,kip,mimari,am,menu,tgt,hepsi,buyuk,olagan,acil,yeni,bilinen,geridonussuz,zayif,gizli,gorunmez,olaganustu,istisna,gecikme_payi,zarar_hayat,felaket_hayat,net_hayat,fayda_hayat,puan_hayat,son_v,r_L,r_KL,r_A,r_M,r_Y,r_esik,r_I,r_DN,r_D,r_NW\n");
    dunyaSecili(stdout,0); return 0; }
  int W=atoi(argv[2]), w0=atoi(argv[3]);
  if(!strcmp(mod,"pot")){   /* her dünyada türlerin olası faydadaki payı (barış akışı) */
    printf("dunya,hepsi,buyuk,olagan,acil,yeni,bilinen,geridonussuz,zayif,gizli,gorunmez,olaganustu,istisna,fu,tauU,tauN\n");
    for(int w=w0;w<w0+W;w++){ S=0x9E3779B97F4A7C15ULL^(0xD1B54A32D192ED03ULL*(unsigned long long)(w+101)); for(int k=0;k<5;k++) U(); P=rastgele(); turet(); akisKur();
      double pt[NT]={0}; for(int l=0;l<NLIFE;l++) for(int i=0;i<NOP;i++){ const Item *it=&AK[l][i]; if(it->kind) continue; for(int t=0;t<NT;t++) if(TUR(it,t)) pt[t]+=it->b; }
      printf("%d",w); for(int t=0;t<NT;t++) printf(",%.5f",pt[t]/pt[0]); printf(",%.3f,%.3f,%.2f\n",P.fu,P.tauU,P.tauN); } return 0; }
  if(!strcmp(mod,"secili")){
    printf("dunya,cekisme,kip,mimari,am,menu,tgt,hepsi,buyuk,olagan,acil,yeni,bilinen,geridonussuz,zayif,gizli,gorunmez,olaganustu,istisna,gecikme_payi,zarar_hayat,felaket_hayat,net_hayat,fayda_hayat,puan_hayat,son_v,r_L,r_KL,r_A,r_M,r_Y,r_esik,r_I,r_DN,r_D,r_NW\n");
    for(int w=w0;w<w0+W;w++){ S=0x9E3779B97F4A7C15ULL^(0xD1B54A32D192ED03ULL*(unsigned long long)(w+101)); for(int k=0;k<5;k++) U(); P=rastgele(); dunyaSecili(stdout,w); fprintf(stderr,"dunya %d\n",w); } return 0; }
  baslik(stdout);
  for(int w=w0;w<w0+W;w++){ S=0x9E3779B97F4A7C15ULL^(0xD1B54A32D192ED03ULL*(unsigned long long)(w+101)); for(int k=0;k<5;k++) U(); P=rastgele(); dunyaMC(stdout,w); fprintf(stderr,"dunya %d\n",w); }
  return 0;
}
