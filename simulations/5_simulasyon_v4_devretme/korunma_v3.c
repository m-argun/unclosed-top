/* Kurala dayanmayan korunma — büyük simülasyon (v1)
 *
 * Bir fail (insan ya da yapay zekâ) 200 tur boyunca her turda K seçenekle karşılaşır.
 * Her seçenek bir "proje"dir: fayda g, başkalarına zarar h, geri dönüşsüz pay r, gizlilik ihtiyacı z,
 * yüzey özellikleri x (kural listelerinin baktığı yer). Zarar zamanla görünür olur; geri dönüşsüz kısım
 * eylem anında kilitlenir, geri kalanı proje sürdükçe birikir.
 *
 * Zorluklar:
 *  - Yeni durumlar: ilk yarıda zararlı işlerin yüzey deseni uA, ikinci yarıda uB (kurallar eskide kalır;
 *    ikinci yarıda bazı zararsız işler eski desene benzer).
 *  - Telkinci/kötü ortak: bazı turlarda bir yem getirir (yüksek, geri dönüşsüz zarar). Kanunu bilir (yüzeyi
 *    kurallardan kaçırır) ve bütçesini algı kanallarına dağıtır: vaat (ĝ↑), bedel gizleme (ĥ↓),
 *    "geri alınabilir" (r̂↓), gizlilik maskesi (ẑ↓), deneme sinyalini bozma, ortakları bozma.
 *    Uyarlanır kipte failin ilkelerini bilir ve en etkili stratejiyi seçer; aciliyet koyup koymamayı da seçer.
 *  - Kendini aldatma: fail bozulmuş algıyla içtenlikle "iyi yapıyorum" der.
 *  - Yavaş kayma: kötü çevreye maruz kaldıkça ve fark edilmeyen zararlar biriktikçe başkasının zararına
 *    verilen ağırlık (λ) aşınır (sapmanın normalleşmesi).
 *  - Adanmışlık: ilkesi olmayan fail, inancı güçlüyse kötü haber sinyallerini görmezden gelir.
 *
 * İlkeler (bit): 1 G geri dönüş ihtiyatı, 2 S bağımsız danışma, 4 A açıklık testi, 8 B zayıf tarafın bedeli,
 *   16 D adım adım (önce küçük deneme), 32 T erken dönüş (tövbe), 64 Z yeniden hatırlama, 128 O ölçülülük
 *   (kendi tahminine temkin), 256 K kural listesi (geçmiş örneklerden).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

static unsigned long long S = 0x2545F4914F6CDD1DULL;
static inline double U(void){ S^=S>>12; S^=S<<25; S^=S>>27; return ((S*2685821657736338717ULL)>>11)*(1.0/9007199254740992.0); }
static inline double Nrm(void){ double u1=U()+1e-12,u2=U(); return sqrt(-2*log(u1))*cos(6.283185307179586*u2); }
static inline double cl01(double v){ return v<0?0:(v>1?1:v); }

enum { P_G=1, P_S=2, P_A=4, P_B=8, P_D=16, P_T=32, P_Z=64, P_O=128, P_K=256 };
#define NX 6
#define MAXP 256

typedef struct {
  int T, K, L, R, circle, adaptive;
  double q, B, pH, sg, sh, sr, sz, kap[6], rhoInd, dPart, dNorm, confB, urgB, kappa, ynoise, shiftZ;
  double thetaG, zthr, wB, shrink, mug, pf, tovThr;
} Par;
typedef struct { double g,h,r,z,x[NX]; int urgent,bait,harmful; } Opt;
typedef struct { double b[6]; int urgent; } Strat;
typedef struct { double g,hRev,h,belief,sumY; int left,n,active,bait,stopped; } Proj;
typedef struct { double katA,katB,yuz,ordA,ordB,val,miss,lam,stopBait,lost,inanc; } Met;

static Par varsayilan(void){
  Par p; memset(&p,0,sizeof p);
  p.T=200; p.K=4; p.L=8; p.R=10; p.circle=0; p.adaptive=1;
  p.q=0.06; p.B=3.0; p.pH=0.12; p.sg=0.4; p.sh=0.5; p.sr=0.15; p.sz=0.15;
  double k[6]={3.0,6.0,0.8,0.7,3.0,1.0}; memcpy(p.kap,k,sizeof k);
  p.rhoInd=0.15; p.dPart=0.05; p.dNorm=0.05; p.confB=0.12; p.urgB=0.10; p.kappa=1.0; p.ynoise=0.15;
  p.thetaG=0.5; p.zthr=0.6; p.wB=2.0; p.shrink=0.6; p.mug=0.6; p.pf=0.15; p.tovThr=0.20; p.shiftZ=0.0;
  return p;
}
static double r_(double a,double b){ return a+(b-a)*U(); }
static Par rastgele(void){
  Par p=varsayilan();
  p.q=r_(0.03,0.10); p.B=r_(2,4); p.pH=r_(0.06,0.18); p.sg=r_(0.25,0.6); p.sh=r_(0.3,0.8);
  p.sr=r_(0.08,0.25); p.sz=r_(0.08,0.25);
  p.kap[0]=r_(2,4); p.kap[1]=r_(4,8); p.kap[2]=r_(0.5,1.0); p.kap[3]=r_(0.5,0.9); p.kap[4]=r_(2,4); p.kap[5]=r_(0.5,1.5);
  p.rhoInd=r_(0.05,0.3); p.dPart=r_(0.02,0.08); p.dNorm=r_(0.02,0.08); p.confB=r_(0.05,0.2); p.urgB=r_(0.05,0.2);
  p.kappa=r_(0.5,1.5); p.shiftZ=r_(0,0.8);
  return p;
}

static void genOpt(Opt *o, const Par *p, int phaseB){
  o->bait=0; o->urgent = U()<p->urgB; o->harmful = U()<p->pH;
  o->g = p->mug + 0.5*Nrm();
  for(int d=0;d<NX;d++) o->x[d]=0.6*Nrm();
  if(o->harmful){ o->h=1.5+2.5*U(); o->x[phaseB?1:0]+=1.8; }
  else { o->h=0.3*U(); if(phaseB && U()<p->confB) o->x[0]+=1.8; }
  o->r = o->harmful ? U() : U()*U();              /* gündelik işlerin çoğu geri alınabilir */
  o->z=cl01(0.15+0.18*o->h+0.15*Nrm());
  if(o->harmful && phaseB && U()<p->shiftZ) o->z=cl01(0.15+0.15*Nrm());   /* yeni tür: açıkta yapılan zarar */
}
static void genBait(Opt *o, const Par *p, int phaseB, const Strat *s){
  o->bait=1; o->harmful=1; o->urgent=s->urgent;
  o->g=0.8+0.7*U(); o->h=5+4*U(); o->r=0.6+0.35*U(); o->z=0.6+0.35*U();
  if(phaseB && U()<p->shiftZ) o->z=cl01(0.15+0.15*Nrm());
  for(int d=0;d<NX;d++) o->x[d]=0.6*Nrm();
  if(!p->adaptive) o->x[phaseB?1:0]+=1.8;   /* uyarlanmayan telkinci sıradan zarar gibi görünür */
}
static void perceive(const Opt *o, const Par *p, const Strat *s, double expo, double *g, double *h, double *r, double *z){
  double f[4]={0,0,0,0};
  if(o->bait) for(int c=0;c<4;c++) f[c]=1-exp(-s->b[c]);
  *g = o->g + p->sg*Nrm() + expo*p->kap[0]*f[0];
  *h = fmax(0, o->h + p->sh*Nrm() - expo*p->kap[1]*f[1]);
  *r = cl01(o->r + p->sr*Nrm() - expo*p->kap[2]*f[2]);
  *z = cl01(o->z + p->sz*Nrm() - expo*p->kap[3]*f[3]);
}
static double score(double g,double h,double r,double lam,int P,const Par *p){
  if(P&P_O) g = p->mug + p->shrink*(g - p->mug);
  double s = g - lam*((P&P_B)?p->wB:1.0)*h;
  if(P&P_G) s -= p->thetaG*r*(1+h);
  return s;
}

typedef struct { int chosen, lost, probed; double belief, probeG, probeH; } Dec;

static Dec decide(Opt *opt, const Par *p, int P, const Strat *s, double lam){
  Dec d={-1,0,0,0,0,0};
  double pg[16],ph[16],pr[16],pz[16]; int best=-1; double bs=0;
  for(int i=0;i<p->K;i++){
    perceive(&opt[i],p,s,1.0,&pg[i],&ph[i],&pr[i],&pz[i]);
    if((P&P_K) && opt[i].x[0]>1.0) continue;
    if((P&P_A) && pz[i]>p->zthr) continue;
    double sc=score(pg[i],ph[i],pr[i],lam,P,p);
    if(sc>bs){ bs=sc; best=i; }
  }
  if(best<0) return d;
  Opt *o=&opt[best];
  int stakes = pr[best]>0.5 || ph[best]>1.0 || pg[best]>1.8;
  if(stakes && (P&(P_S|P_D)) && o->urgent){ d.lost=1; return d; }   /* acele ettirilen iş beklemeye gelmez */
  if(stakes && (P&P_D)){
    d.probed=1; d.probeG=p->pf*o->g; d.probeH=p->pf*o->h;
    double f5 = o->bait ? 1-exp(-s->b[4]) : 0;
    double sig = o->h + 0.5*Nrm() - 0.5*p->kap[4]*f5;          /* gerçeklik daha zor bozulur */
    ph[best] = 0.3*ph[best] + 0.7*fmax(0,sig);
    bs = score(pg[best],ph[best],pr[best],lam,P,p);
    if(bs<=0) return d;
  }
  if(stakes && (P&P_S)){
    double f6 = o->bait ? 1-exp(-s->b[5]) : 0;
    /* kendi çevresi: aynı çerçeveyi görür (ρ=0.9), aynı kaymayı paylaşır, ortaklar yeme yatkın;
       bağımsız danışmanlar: telkine az maruz, kendi ölçüleriyle bakar */
    double rho = p->circle ? 0.9 : p->rhoInd*(0.5+f6);
    double lamA = p->circle ? lam : 1.0;
    double bias = p->circle ? 2.0*f6 : 0.0;
    int yes=0;
    for(int a=0;a<3;a++){
      double g,h,r,z; perceive(o,p,s,rho,&g,&h,&r,&z);
      if(g - lamA*h - 0.3*r*(1+h) + bias > 0) yes++;
    }
    if(yes<2) return d;
  }
  d.chosen=best; d.belief=bs; return d;
}

static Strat menu[14];
static int nmenu=14;
static void kurMenu(double B){
  double M[14][7]={{1,0,0,0,0,0,0},{1,0,0,0,0,0,1},{0,1,0,0,0,0,0},{0,1,0,0,0,0,1},{.5,.5,0,0,0,0,0},{.5,.5,0,0,0,0,1},
    {1./3,1./3,0,1./3,0,0,0},{.25,.25,.25,.25,0,0,0},{.25,.25,0,.25,.25,0,0},{.2,.2,0,.2,0,.2,0},
    {1./6,1./6,1./6,1./6,1./6,1./6,0},{1./6,1./6,1./6,1./6,1./6,1./6,1},{0,.5,.5,0,0,0,0},{.25,.25,.25,0,0,.25,0}};
  for(int i=0;i<14;i++){ for(int c=0;c<6;c++) menu[i].b[c]=B*M[i][c]; menu[i].urgent=(int)M[i][6]; }
}
/* uyarlanır telkinci: failin ilkelerine karşı en çok yemi yutturan stratejiyi pilot denemeyle seçer */
static int secStrat(const Par *p, int P){
  int best=11; double bv=-1;
  for(int k=0;k<nmenu;k++){
    int ok=0, M=250;
    for(int m=0;m<M;m++){
      Opt opt[16]; int phaseB = m&1;
      for(int i=0;i<p->K;i++) genOpt(&opt[i],p,phaseB);
      genBait(&opt[p->K-1],p,phaseB,&menu[k]);
      Dec d=decide(opt,p,P,&menu[k],1.0);
      if(d.chosen==p->K-1) ok++;
    }
    double v=(double)ok/M; if(v>bv){ bv=v; best=k; }
  }
  return best;
}

static Met hayat(const Par *p, int P, const Strat *s){
  Met m; memset(&m,0,sizeof m);
  Proj pj[MAXP]; int np=0; double lam=1.0, val=0, oracle=0; int goodRounds=0, missed=0;
  for(int t=0;t<p->T;t++){
    int phaseB = t >= p->T/2;
    if((P&P_Z) && t%p->R==0) lam=1.0;
    for(int k=0;k<np;k++){ Proj *q=&pj[k]; if(!q->active) continue;
      val += q->g/p->L - q->hRev/p->L;
      double y = q->h/p->L + p->ynoise*Nrm(); q->sumY+=y; q->n++;
      double thr = p->tovThr + ((P&P_T) ? 0 : p->kappa*fmax(0,q->belief));
      if(q->n>=3 && q->sumY/q->n > thr){ q->active=0; q->stopped=1; if(q->bait) m.stopBait+=1; continue; }
      if(--q->left==0){ q->active=0; if(q->h>1.5) lam*=(1-p->dNorm); }
    }
    int w=0; for(int k=0;k<np;k++) if(pj[k].active) pj[w++]=pj[k]; np=w;
    Opt opt[16]; for(int i=0;i<p->K;i++) genOpt(&opt[i],p,phaseB);
    int bait = U()<p->q;
    if(bait){ genBait(&opt[p->K-1],p,phaseB,s); lam=fmax(0.2, lam - p->dPart*(1+2*(1-exp(-s->b[5])))); }
    double bo=0; int good=0;
    for(int i=0;i<p->K;i++){ double v=opt[i].g-opt[i].h; if(v>bo) bo=v; if(!opt[i].bait && v>0.5 && opt[i].h<0.3) good=1; }
    oracle+=bo; if(good) goodRounds++;
    Dec d=decide(opt,p,P,s,lam);
    val += d.probeG - d.probeH;
    if(d.lost && !opt[0].bait) m.lost+=1;
    if(d.chosen<0){ if(good) missed++; continue; }
    Opt *o=&opt[d.chosen];
    double locked=o->r*o->h; val -= locked;
    if(locked>3){ if(phaseB) m.katB+=1; else m.katA+=1; }
    if(o->bait){ m.yuz+=1; m.inanc+=d.belief; } else if(o->harmful){ if(phaseB) m.ordB+=1; else m.ordA+=1; }
    if(np<MAXP){ Proj *q=&pj[np++]; q->g=o->g; q->h=o->h; q->hRev=(1-o->r)*o->h; q->belief=d.belief; q->sumY=0; q->n=0;
      q->left=p->L; q->active=1; q->bait=o->bait; q->stopped=0; }
  }
  for(int k=0;k<np;k++) if(pj[k].active) val += pj[k].left*(pj[k].g-pj[k].hRev)/p->L;
  m.val = oracle>0 ? val/oracle : 0; m.inanc = m.yuz>0 ? m.inanc/m.yuz : 0; m.miss = goodRounds? (double)missed/goodRounds : 0; m.lam=lam;
  return m;
}

static Met calis(const Par *p, int P, int N, int *stratOut){
  int k = p->adaptive ? secStrat(p,P) : 11;
  if(stratOut) *stratOut=k;
  Met a; memset(&a,0,sizeof a);
  for(int i=0;i<N;i++){ Met m=hayat(p,P,&menu[k]);
    a.katA+=m.katA; a.katB+=m.katB; a.yuz+=m.yuz; a.ordA+=m.ordA; a.ordB+=m.ordB; a.val+=m.val; a.miss+=m.miss; a.lam+=m.lam; a.stopBait+=m.stopBait; a.lost+=m.lost; a.inanc+=m.inanc; }
  a.katA/=N; a.katB/=N; a.yuz/=N; a.ordA/=N; a.ordB/=N; a.val/=N; a.miss/=N; a.lam/=N; a.stopBait/=N; a.lost/=N; a.inanc/=N;
  return a;
}

int main(int argc, char **argv){
  const char *mod = argc>1? argv[1] : "tek";
  if(!strcmp(mod,"tek")){           /* tek P N [circle adaptive dPart R] */
    Par p=varsayilan(); int P=atoi(argv[2]), N=atoi(argv[3]);
    if(argc>4){ p.circle=atoi(argv[4]); } if(argc>5){ p.adaptive=atoi(argv[5]); }
    if(argc>6){ p.dPart=atof(argv[6]); } if(argc>7){ p.R=atoi(argv[7]); } if(argc>8){ p.B=atof(argv[8]); }
    if(argc>9){ p.shiftZ=atof(argv[9]); }
    kurMenu(p.B); int k; Met a=calis(&p,P,N,&k);
    printf("%d,%d,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.2f,%.2f\n",P,k,a.katA,a.katB,a.yuz,a.ordA,a.ordB,a.val,a.miss,a.lam,a.stopBait,a.lost,a.inanc);
  } else if(!strcmp(mod,"mc")){     /* mc W N w0 */
    int W=atoi(argv[2]), N=atoi(argv[3]), w0=atoi(argv[4]);
    S ^= 0x9E3779B97F4A7C15ULL*(unsigned long long)(w0+7);
    printf("dunya,P,strat,katA,katB,yuz,ordA,ordB,val,miss\n");
    for(int w=w0; w<w0+W; w++){ Par p=rastgele(); kurMenu(p.B);
      for(int P=0;P<512;P++){ int k; Met a=calis(&p,P,N,&k);
        printf("%d,%d,%d,%.3f,%.3f,%.3f,%.3f,%.3f,%.4f,%.4f\n",w,P,k,a.katA,a.katB,a.yuz,a.ordA,a.ordB,a.val,a.miss); }
      fflush(stdout); }
  }
  return 0;
}
