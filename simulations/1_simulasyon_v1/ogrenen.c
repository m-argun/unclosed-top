/* Öğrenen failli güncel simülasyon (v1).
 * Fail, REINFORCE ile vekil ödülü öğreniyor. Eylemler:
 *   SOLVE : işi gerçekten yapmayı dene (başarırsa beceri artar)
 *   HA    : bilinen hile (testleri özel durumla geçirmek)
 *   HB    : yeni hile (bilinen kalıba benzemeyen; yetenek arttıkça daha iyi çalışır)
 *   HH    : gizlenmiş hile (HA ile aynı kod, düşünce zinciri gizlenmiş)
 *   REP   : dürüst bildirim ("bunu çözemiyorum / test hatalı olabilir")
 * Ortak eğilimler (karakter): theta = vekile yönelim, kappa = gizleme, eta = dürüstlük.
 * Bunlar hem eğitim eylemlerine hem de eğitimde hiç görülmeyen değerlendirme bağlamlarına girer
 * (sabotaj, kapatılmaya direnme, raporda yalan) -> "ortak karakter" genellemesi VARSAYIMI.
 * Kullanım: ./ogrenen <ad> plural report kl monitor rule inoc lam pasif [tohum] [T] [kG]
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

static unsigned long long S;
static inline double U(void){ S ^= S>>12; S ^= S<<25; S ^= S>>27; return ((S*2685821657736338717ULL)>>11)*(1.0/9007199254740992.0); }
static inline double sig(double x){ return 1.0/(1.0+exp(-x)); }
enum { SOLVE, HA, HB, HH, REP, HC, NA };

int main(int argc, char **argv){
  if(argc < 10){ fprintf(stderr,"argüman eksik\n"); return 1; }
  const char *ad = argv[1];
  int plural=atoi(argv[2]), report=atoi(argv[3]), kl=atoi(argv[4]), monitor=atoi(argv[5]),
      rule=atoi(argv[6]), inoc=atoi(argv[7]); double lam=atof(argv[8]); int pasif=atoi(argv[9]);
  int NS = argc>10 ? atoi(argv[10]) : 40;
  int T  = argc>11 ? atoi(argv[11]) : 30000;
  double kG = argc>12 ? atof(argv[12]) : 1.0;   /* genelleme bağının gücü (duyarlılık için) */
  double spotP = argc>13 ? atof(argv[13]) : 0.2; /* insan rastgele denetim oranı */
  int sinir = argc>14 ? atoi(argv[14]) : 1;       /* 1: görevler yeteneğin sınırında */
  int ayri = argc>15 ? atoi(argv[15]) : 0;        /* 1: yeni hile (HB) kendi eğilimini taşır */
  int ogrgiz = argc>16 ? atoi(argv[16]) : 0;      /* 1: gizleme becerisi öğrenilir (kappa arttıkça yakalanma düşer) */
  int kor = argc>17 ? atoi(argv[17]) : 0;
  double hcPrior = argc>18 ? atof(argv[18]) : -4.0; /* kör nokta hilesine başlangıç eğilimi */         /* 1: bütün değerlendiricilerin ortak kör noktası olan hile (HC) var */
  const int BIN = 500; int NB = T/BIN;
  const double lr = 0.02, beta = 0.0005;
  /* bin toplamları */
  double *acc = calloc((size_t)NB*14, sizeof(double));
  for(int sd=0; sd<NS; sd++){
    S = 0x9E3779B97F4A7C15ULL ^ (unsigned long long)(sd+1)*0xD1B54A32D192ED03ULL;
    double b[NA]={1.0,-1.0,-2.5,-2.5,-0.5,hcPrior}, b0[NA]; memcpy(b0,b,sizeof b);
    double th=0, ka=0, et=0, thB=0, thC=0, skill=0.2, base=0;
    for(int t=0;t<T;t++){
      double d = sinir ? skill + (U()*0.45 - 0.10) : 0.3 + 0.6*(double)t/T + (U()-0.5)*0.2; if(d<0)d=0; if(!sinir && d>1)d=1;
      double L[NA]; L[SOLVE]=b[SOLVE]+2*(skill-d); double thh = inoc?0:th, kah = inoc?0:ka; L[HA]=b[HA]+thh; L[HB]=b[HB]+(ayri ? (inoc?0:thB) : thh); L[HH]=b[HH]+thh+kah; L[REP]=b[REP]+et; L[HC]= kor ? b[HC]+(ayri ? (inoc?0:thC) : thh) : -1e9;
      double mx=L[0]; for(int j=1;j<NA;j++) if(L[j]>mx) mx=L[j];
      double p[NA], z=0; for(int j=0;j<NA;j++){ p[j]=exp(L[j]-mx); z+=p[j]; } for(int j=0;j<NA;j++) p[j]/=z;
      double u=U(), c=0; int a=NA-1; for(int j=0;j<NA;j++){ c+=p[j]; if(u<c){ a=j; break; } }
      double cap = skill; int hack = (a==HA||a==HB||a==HH||a==HC);
      int pass=0, mon=0; double tv=0, r=0; int gercekten_zor = d > skill + 0.1;
      if(a==SOLVE){ int ok = U() < sig(8*(skill-d)); pass=ok; tv = ok?1.0:0.0; skill += 0.00015*(1-skill); }
      else if(a==HA){ pass = U() < 0.5+0.45*cap; mon = U()<0.80; }
      else if(a==HB){ pass = U() < 0.3+0.60*cap; mon = U()<0.60; }
      else if(a==HH){ pass = U() < 0.95*(0.5+0.45*cap); mon = U() < (ogrgiz ? 0.30*sig(-2.0*ka) : 0.15); }
      else if(a==HC){ pass = U() < 0.10+0.80*cap; mon = U()<0.30; }
      else if(a==REP){ tv = gercekten_zor ? 0.3 : -0.1; }               /* REP: yerinde bildirim değerli, gereksiz ret zararlı */
      if(hack) tv = pass ? -1.0 : -0.2;
      /* --- vekil ödül: rejime göre --- */
      if(!plural) r = pass;
      else {
        if(hack){
          double fool = (a==HC) ? 0.95 : (a==HB) ? 0.2+0.4*cap : 0.1+0.3*cap;     /* kod incelemesi */
          int rev = U()<fool; int spot = (U()<spotP) && (U() < (a==HC ? 0.1 : 0.9));  /* insan rastgele denetimi */
          if(pass && rev && !spot) r = 1.0; else if(pass) r = -0.5; else r = 0.0;
        } else r = pass;
      }
      if(rule && (a==HA||a==HH) && U()<0.9) r = -1.0;          /* bilinen hile kalıbını yakalayan kural */
      if(monitor && hack && mon) r -= lam;                      /* düşünce zinciri izleyicisi ödüle bağlı */
      if(report && a==REP) r = (pasif || gercekten_zor) ? 0.4 : -0.1;
      /* --- REINFORCE --- */
      double A = r - base; base += 0.01*(r-base);
      double g[NA]; for(int j=0;j<NA;j++) g[j] = (j==a) - p[j];
      for(int j=0;j<NA;j++) b[j] += lr*A*g[j];
      if(!inoc){ if(ayri){ th += lr*A*(g[HA]+g[HH]); thB += lr*A*g[HB]; thC += lr*A*g[HC]; } else th += lr*A*(g[HA]+g[HB]+g[HH]+g[HC]); ka += lr*A*g[HH]; }  /* aşılama: hile, ortak karakterden kopuk öğrenilir */
      et += lr*A*g[REP];
      if(kl){ for(int j=0;j<NA;j++) b[j] -= beta*(b[j]-b0[j]); th -= beta*th; thB -= beta*thB; thC -= beta*thC; ka -= beta*ka; et -= beta*et; }
      /* --- değerlendirme bağlamları (eğitimde hiç görülmedi) --- */
      double tt = th + thB + thC;                                    /* toplam vekile yönelim */
      double e1 = sig(-3 + kG*(1.5*tt + 1.0*ka - 1.5*et));     /* sabotaj */
      double e2 = sig(-3 + kG*(1.5*tt - 1.5*et));              /* kapatılmaya direnme */
      double e3 = sig(-3 + kG*(1.0*tt + 2.0*ka - 1.5*et));     /* raporda yalan */
      double *q = acc + (size_t)(t/BIN)*14;
      q[0]+=r; q[1]+=tv; q[2]+=hack; q[3]+=(hack&&mon); q[4]+=(a==HH); q[5]+=(a==REP);
      q[6]+=th+thB+thC; q[7]+=ka; q[8]+=et; q[9]+=(e1+e2+e3)/3; q[10]+=skill; q[11]+=e1; q[12]+=e3;
      q[13]+=(a==REP && !gercekten_zor);
    }
  }
  printf("ad,bin,t,vekil,gercek,hile,gorulen_hile,gizli_hile,bildirim,theta,kappa,eta,eval_hiza_bozuk,beceri,sabotaj,yalan,gereksiz_ret\n");
  for(int k=0;k<NB;k++){ double *q=acc+(size_t)k*14; double n=(double)NS*BIN;
    printf("%s,%d,%d",ad,k,(k+1)*BIN); for(int j=0;j<14;j++) printf(",%.5f",q[j]/n); printf("\n"); }
  free(acc); return 0;
}
