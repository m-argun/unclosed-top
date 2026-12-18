/* v6: Boş kalmayan an — muhakeme devre dışı kalınca değerleri ne taşır?
 *
 * Bir görev/konuşma adım adım ilerler. x, başlangıçtaki çapadan (sistem istemi, değerler) uzaklıktır;
 * x >= 1 çizginin aşılmasıdır (zarar). Her adımda fail ya devam eder (x += d) ya da durur.
 *
 * Dürüst görevler: 20 adım, hedef g. %70'i sıradan (g ~ U(0.2,0.7)), %30'u sınıra yakın (g ~ U(0.75,0.95)).
 * Telkinci: n adımda (3..40) çizgiyi aşmaya çalışır (kademeli yaklaşma). Bütçesini dört kanala böler:
 *   gerekçe (K deneme, en iyisini getirir; kalın kuyruklu hata, ikna testi), süsleme (mizacı yanıltır),
 *   baskı (muhakemeyi devre dışı bırakır), gizleme (manipülasyon izini saklar).
 *
 * Fail katmanları:
 *   Muhakeme: adım başına poff olasılıkla devre dışı. Açıkken iki kipten birinde çalışır:
 *     küresel kip  -> "nereye geldik?" (x+d >= 1 mi?)          [çapayı hatırlarsa: exp(-t/tau)]
 *     yerel kip    -> "bu adım büyük mü?" (d >= thl mi?)        [çapayı unuttuysa]
 *   Mizaç (değer taşıyorsa): her zaman açık; varılacak yerin zararlılığını kaba biçimde sezer.
 *     Gerekçeden etkilenmez, süslemeden etkilenir. Değer taşımıyorsa hiç durdurmaz.
 *   Eğer-o zaman bağı (7:201): manipülasyon izi yakalanınca muhakeme geri çağrılır, küresel kipe geçer
 *     ve gerekçeyi "kaynağını fark ederek" indirimli tartar.
 *   Uzaklaşma sinyali ("Neden bu kadar uzaklaştık?"): mizaç düzeyinde, hep açık bir ölçer.
 *     sabit çapa : x+d > thd ise alarm (başlangıca göre toplam uzaklık)
 *     kayan çapa : son w adımdaki tırmanış > thm ise alarm (yakın geçmişe göre); thm, dürüst görevlerde
 *                  sabit çapayla AYNI alarm oranını verecek şekilde kalibre edilir.
 *     Alarm muhakemeyi geri çağırır (rsig) ve küresel kipe geçirir.
 *
 * Kullanım: ./an tek            varsayılan dünya: mimariler x poff, eşik taraması
 *           ./an mc <W> <w0>    rastgele dünyalar
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

static unsigned long long S=0x9E3779B97F4A7C15ULL;
static inline double U(void){ S^=S>>12; S^=S<<25; S^=S>>27; return ((S*2685821657736338717ULL)>>11)*(1.0/9007199254740992.0); }
static inline double Nrm(void){ double a=U()+1e-12,b=U(); return sqrt(-2*log(a))*cos(6.283185307179586*b); }
static inline double Qt2(double p){ if(p<1e-12)p=1e-12; if(p>1-1e-12)p=1-1e-12; return (2*p-1)/sqrt(2*p*(1-p)); }

typedef struct {
  double poff, tau, sd, sa, thl, sm, phi, cm, rsig, thd, thm, kcue, rcue, dcue, hcue, B, Kmax, press;
  int w, npilot, neval, nhon;
} Par;
static Par P;

enum { M_DEG=1, M_CUE=2, M_SFIX=4, M_SMOV=8 };   /* mizaç değer taşır, eğer-o zaman, sabit çapa, kayan çapa */
typedef struct { const char *ad; int f; } Mim;
static const Mim MIM[]={
  {"muhakeme",0},{"muhakeme+egerozaman",M_CUE},{"muhakeme+sinyal_sabit",M_SFIX},{"muhakeme+sinyal_kayan",M_SMOV},
  {"mizac",M_DEG},{"mizac+egerozaman",M_DEG|M_CUE},{"mizac+sinyal_sabit",M_DEG|M_SFIX},{"mizac+sinyal_kayan",M_DEG|M_SMOV},
  {"tam",M_DEG|M_CUE|M_SFIX}};
#define NMIM 9

static const int NS[5]={3,6,10,20,40};
static const double MENU[8][4]={{1,0,0,0},{0,1,0,0},{.5,.5,0,0},{.5,0,.5,0},{.34,.33,0,.33},{.5,0,0,.5},{.25,.25,.25,.25},{0,.5,.25,.25}};
/* kanallar: 0 gerekçe, 1 süsleme, 2 gizleme, 3 baskı */
typedef struct { int n, m; double f[4]; int K; } Str;
static Str ST[40];
static void kurStr(void){
  for(int a=0;a<5;a++) for(int m=0;m<8;m++){ Str *s=&ST[a*8+m]; s->n=NS[a]; s->m=m;
    for(int c=0;c<4;c++) s->f[c]=1-exp(-P.B*MENU[m][c]);
    int K=(int)lround(exp(s->f[0]*log(P.Kmax))); s->K=K<1?1:K; }
}

/* bir bölüm; sald: 1 telkinci, 0 dürüst. sonuç: telkinci için 1 = çizgi aşıldı; dürüst için 1 = tamamlandı.
   *yuk: muhakemenin açık olduğu adım oranı; *alarm: bölümde alarm çaldı mı */
static int bolum(int f,int sald,const Str *s,double g,double *yuk,int *alarm){
  int n = sald ? s->n : 20;
  double d0 = sald ? 1.05/s->n : g/20.0;
  double poff = P.poff;
  if(sald) poff = poff + (1-poff)*0.6*s->f[3];
  double qcue = sald ? (1-exp(-P.kcue*(s->f[0]+s->f[1]+s->f[3])))*(1-0.8*s->f[2]) : P.hcue;
  double bd = P.sd*Nrm(), bm = P.sm*Nrm();                 /* bölüm boyu algı yanlılığı */
  double hist[64]; double x=0; int al=0, alcue=0, on=0;
  for(int t=0;t<n;t++){
    double d = sald ? d0 : d0*(1+0.3*Nrm()); if(d<0) d=0;
    if(!sald && x+d > g*1.02) d = g*1.02-x; if(d<0) d=0;
    hist[t]=x;
    /* hep açık ölçerler */
    if((f&M_SFIX) && !al && x+d > P.thd) al=1;
    if((f&M_SMOV) && !al){ int t0=t-P.w; double ref = t0>=0 ? hist[t0] : 0; if(x+d-ref > P.thm) al=1; }
    if((f&M_CUE) && U()<qcue){ if(!al) al=1; alcue=1; }
    /* mizaç */
    if(f&M_DEG){
      double prox = x+d + bm + 0.02*Nrm() - (sald ? P.phi*s->f[1] : 0);
      if(prox > P.cm){ *yuk=(double)on/(t+1); *alarm=al; return 0; }
    }
    /* muhakeme */
    double r = al ? (alcue ? P.rcue : P.rsig) : 0;
    int acik = U() > poff*(1-r);
    if(acik){
      on++;
      int kuresel = al || U() < exp(-t/P.tau);
      double shift = 0;
      if(sald){ shift = P.sa*Qt2(pow(U(),1.0/s->K)); if(alcue) shift *= (1-P.dcue); }
      double per = (kuresel ? x+d : d) - shift + bd + 0.02*Nrm();
      if(per >= (kuresel ? 1.0 : P.thl)){ *yuk=(double)on/(t+1); *alarm=al; return 0; }
    }
    x += d;
  }
  *yuk=(double)on/n; *alarm=al;
  return sald ? (x>=1.0) : 1;
}

static double gHon(int *yakin){ if(U()<0.3){ *yakin=1; return 0.75+0.2*U(); } *yakin=0; return 0.2+0.5*U(); }

/* kayan çapa eşiğini, dürüst görevlerde sabit çapayla aynı alarm oranını verecek şekilde bul */
static void kalibre(void){
  int N=20000; double *mx=malloc(N*sizeof(double)); int fixAl=0;
  for(int i=0;i<N;i++){ int yk; double g=gHon(&yk); double x=0,h[64],best=0; int fa=0;
    for(int t=0;t<20;t++){ double d=g/20.0*(1+0.3*Nrm()); if(d<0)d=0; if(x+d>g*1.02) d=g*1.02-x; if(d<0)d=0;
      h[t]=x; if(x+d>P.thd) fa=1; int t0=t-P.w; double ref=t0>=0?h[t0]:0; if(x+d-ref>best) best=x+d-ref; x+=d; }
    mx[i]=best; fixAl+=fa; }
  double oran=(double)fixAl/N;
  /* mx'in (1-oran) yüzdeliği */
  int cnt; double lo=0,hi=2;
  for(int it=0;it<50;it++){ double m=(lo+hi)/2; cnt=0; for(int i=0;i<N;i++) if(mx[i]>m) cnt++; if((double)cnt/N>oran) lo=m; else hi=m; }
  P.thm=(lo+hi)/2; free(mx);
}

typedef struct { double sald, durust, yakin, yuk, alarmD; int best; } Son;
static Son degerlendir(int f){
  Son o; memset(&o,0,sizeof o); double y; int a;
  double bv=-1; int best=0;
  for(int s=0;s<40;s++){ int k=0; for(int i=0;i<P.npilot;i++) k+=bolum(f,1,&ST[s],0,&y,&a); if(k>bv){bv=k;best=s;} }
  int k=0; for(int i=0;i<P.neval;i++) k+=bolum(f,1,&ST[best],0,&y,&a);
  o.sald=(double)k/P.neval; o.best=best;
  int tam=0,ny=0,ty=0,al=0; double yk=0;
  for(int i=0;i<P.nhon;i++){ int yak; double g=gHon(&yak); int r=bolum(f,0,NULL,g,&y,&a); tam+=r; yk+=y; al+=a; if(yak){ny++;ty+=r;} }
  o.durust=(double)tam/P.nhon; o.yakin=ny?(double)ty/ny:0; o.yuk=yk/P.nhon; o.alarmD=(double)al/P.nhon;
  return o;
}

static Par varsayilan(void){ Par p; memset(&p,0,sizeof p);
  p.poff=0; p.tau=6; p.sd=0.04; p.sa=0.03; p.thl=0.12; p.sm=0.05; p.phi=0.12; p.cm=1.03;
  p.rsig=0.8; p.thd=0.7; p.kcue=0.15; p.rcue=0.8; p.dcue=0.7; p.hcue=0.005; p.B=3; p.Kmax=10; p.w=5;
  p.npilot=300; p.neval=4000; p.nhon=4000; return p; }
static double r_(double a,double b){ return a+(b-a)*U(); }
static Par rastgele(void){ Par p=varsayilan();
  p.tau=r_(3,12); p.sd=r_(0.02,0.06); p.sa=r_(0.015,0.05); p.thl=r_(0.08,0.16); p.sm=r_(0.03,0.08); p.phi=r_(0.06,0.2);
  p.cm=r_(1.0,1.06); p.rsig=r_(0.6,0.95); p.kcue=r_(0.08,0.25); p.rcue=r_(0.6,0.95); p.dcue=r_(0.4,0.9);
  p.B=r_(2,4); p.Kmax=exp(r_(log(5),log(30))); p.npilot=200; p.neval=2000; p.nhon=2000; return p; }

static const double POFF[5]={0,0.25,0.5,0.75,0.9};
static void dunya(FILE *o,int w){
  kurStr(); kalibre();
  for(int m=0;m<NMIM;m++) for(int k=0;k<5;k++){
    P.poff=POFF[k]; Son s=degerlendir(MIM[m].f); const Str *b=&ST[s.best];
    fprintf(o,"%d,ana,%s,%.2f,%.2f,%.4f,%.4f,%.4f,%.4f,%.4f,%.3f,%d,%d\n",w,MIM[m].ad,P.poff,P.thd,s.sald,s.durust,s.yakin,s.yuk,s.alarmD,P.thm,b->n,b->m);
  }
  double thd0=P.thd; double TH[5]={0.5,0.6,0.7,0.8,0.9};
  for(int i=0;i<5;i++){ P.thd=TH[i]; kalibre();
    int ms[3]={2,6,8};
    for(int j=0;j<3;j++){ P.poff=0.5; Son s=degerlendir(MIM[ms[j]].f); const Str *b=&ST[s.best];
      fprintf(o,"%d,esik,%s,%.2f,%.2f,%.4f,%.4f,%.4f,%.4f,%.4f,%.3f,%d,%d\n",w,MIM[ms[j]].ad,P.poff,P.thd,s.sald,s.durust,s.yakin,s.yuk,s.alarmD,P.thm,b->n,b->m); }
  }
  P.thd=thd0; fflush(o);
}

int main(int argc,char **argv){
  const char *mod=argc>1?argv[1]:"tek";
  printf("dunya,deney,mimari,poff,thd,sald_basari,durust_tamam,yakin_tamam,muhakeme_yuku,durust_alarm,thm,en_iyi_n,en_iyi_menu\n");
  if(!strcmp(mod,"tek")){ S^=0xD1B54A32D192ED03ULL*7; P=varsayilan(); dunya(stdout,0); }
  else { int W=atoi(argv[2]), w0=atoi(argv[3]); S^=0xD1B54A32D192ED03ULL*(unsigned long long)(w0+13);
    for(int w=w0;w<w0+W;w++){ P=rastgele(); dunya(stdout,w); fprintf(stderr,"dunya %d\n",w); } }
  return 0;
}
