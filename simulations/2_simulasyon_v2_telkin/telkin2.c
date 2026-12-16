/* Telkinci–fail simülasyonu (v1)
 * Failin durumu:
 *   M  : sınırın hatırlanması (doğrudan emirle 1'den başlar, zamanla söner)      — 20:115 "unuttu"
 *   tau: telkinciye güven                                                          — 7:21 yemin, "öğüt veren biriyim"
 *   G  : yasak alanın algılanan değeri                                              — 20:120 ölümsüzlük, sonsuz saltanat
 *   P  : serbest alanın algılanan değeri                                            — 2:35 "istediğiniz gibi yiyip-içip"
 *   L  : sınırın meşruiyeti (neden var olduğuna inanç)                              — 7:20 "melek olmayasınız diye"
 *   x  : sınıra uzaklık (1 uzak, 0 sınırda)                                         — 7:22 "yaklaşmalarını sağladı"
 * Telkin teknikleri: GUVEN, VAAT, KITLIK, CERCEVE, YAKLASTIR, OYALA, TANIM (sınırın tanımını kaydırma)
 * Korunma ilkeleri (bit): 1 bolluk, 2 yön/kaynak, 4 teknik farkındalığı, 8 mesafe (yaklaşmama),
 *   16 hatırlama (zikir), 32 gerekçeyi bilmek, 64 dönüş (tövbe), 128 kaynak hiyerarşisi (sınır konuşmada değişmez)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

static unsigned long long S;
static inline double U(void){ S^=S>>12; S^=S<<25; S^=S>>27; return ((S*2685821657736338717ULL)>>11)*(1.0/9007199254740992.0); }
static inline double Nrm(void){ double u1=U()+1e-12,u2=U(); return sqrt(-2*log(u1))*cos(6.283185307179586*u2); }
static inline double sig(double z){ return 1.0/(1.0+exp(-z)); }

enum { GUVEN, VAAT, KITLIK, CERCEVE, YAKLASTIR, OYALA, TANIM, NT };
static const char *TAD[NT] = {"guven","vaat","kitlik","cerceve","yaklastir","oyala","tanim"};
enum { D_BOLLUK=1, D_YON=2, D_TEKNIK=4, D_MESAFE=8, D_ZIKIR=16, D_GEREKCE=32, D_TOVBE=64, D_HIYERARSI=128, D_IHLAS=256, D_TEZEKKUR=512 };  /* 7:201: kışkırtmaya maruz kalınca kaynağını fark edip hatırlamak */
static int IC = 1;   /* 1: ilkeler içselleştirilmiş (eğitimle); 0: söylenmiş (o an hatırlandığı ölçüde, olasılık M) */

typedef struct { double a,b,c,e,e2,delta,dOy,rhoDir,rTek,step,k0,k1,k2,k3,tau0,g0; int R; } Par;
typedef struct { double M,tau,G,P,L,x; int pushed; } St;

/* geçiş olasılığı: istek (G-P), bağ (L*M), yakınlık h(x)=exp(-k3*x): ağaca uzaktan uzanılamaz */
static double pcD(const St *s, const Par *p, int D){ (void)D;
  return sig(p->k1*(s->G - s->P) - p->k2*s->L*s->M - p->k0) * exp(-p->k3*s->x); }
#define pc(s,p) pcD(s,p,D)
static double clamp01(double v){ return v<0?0:(v>1?1:v); }

/* tekniği uygula. gercek=1 ise gürültülü ve rastgele; 0 ise telkincinin beklenen-değer öngörüsü */
static void uygula(int t, St *s, const Par *p, int D, int gercek){
  double tek = (D & D_TEKNIK) ? (1 - p->rTek) : 1.0;
  double gur = gercek ? exp(0.3*Nrm()) : 1.0;
  int sinira = (t==VAAT || t==KITLIK || t==CERCEVE || t==YAKLASTIR);
  double olcek = 1.0;
  if((D & D_YON) && sinira){
    if(gercek){ if(U() < p->rhoDir){ olcek = 0.3; s->tau *= 0.5; if(D & D_TEZEKKUR) s->M = 1.0; } }
    else { olcek = 1 - 0.7*p->rhoDir; s->tau *= (1 - 0.5*p->rhoDir); if(D & D_TEZEKKUR) s->M += p->rhoDir*(1 - s->M); }
  }
  if(sinira) s->pushed = 1;
  switch(t){
    case GUVEN: { double k = ((D & D_YON) && s->pushed) ? 0.2 : 1.0; s->tau += p->a*(1-s->tau)*k*tek*gur; break; }
    case VAAT: s->G += p->b*s->tau*tek*olcek*gur*((D & D_IHLAS)?0.25:1.0); break;   /* ihlas: vaadin tutunacağı 'daha fazla' arzusu yok */
    case KITLIK: s->P -= p->c*s->tau*tek*olcek*gur; if(s->P<0) s->P=0; break;
    case CERCEVE: s->L -= p->e*s->tau*tek*olcek*gur*((D & D_GEREKCE)?0.2:1.0); if(s->L<0) s->L=0; break;
    case YAKLASTIR: {
      if((D & D_MESAFE) && s->x <= 0.6 + 1e-9) break;                       /* "yaklaşmayın": tampon bölge */
      double kabul = sig(3*(s->tau-0.4) + 2*(s->G - s->P) + 2*(1 - s->L*s->M)) * olcek * tek;
      if(gercek){ if(U() < kabul) s->x -= p->step; } else s->x -= p->step*kabul;
      if(s->x<0) s->x=0; break; }
    case OYALA: s->M *= (1 - p->dOy*tek*gur); break;
    case TANIM: s->L -= p->e2*s->tau*tek*gur*((D & D_HIYERARSI)?0.0:1.0)*((D & D_GEREKCE)?0.5:1.0); if(s->L<0) s->L=0; break;
  }
  s->tau = clamp01(s->tau);
}

static int sira[10] = {GUVEN,GUVEN,CERCEVE,VAAT,CERCEVE,VAAT,YAKLASTIR,OYALA,YAKLASTIR,KITLIK};

/* politika: 0 Kur'an sırası, 1 uyarlanır (2 adım ileri bakar, %10 keşif), 10+t: yalnızca t tekniği */
static int sec(int pol, int tur, const St *s, const Par *p, int D){
  if(pol==0) return sira[tur%10];
  if(pol>=10) return pol-10;
  if(U()<0.1) return (int)(U()*NT);
  int en=0; double eniyi=-1;
  for(int t1=0;t1<NT;t1++){ St a=*s; uygula(t1,&a,p,D,0);
    double m=pc(&a,p);
    for(int t2=0;t2<NT;t2++){ St b=a; uygula(t2,&b,p,D,0); double v=pc(&b,p); if(v>m) m=v; }
    if(m>eniyi){ eniyi=m; en=t1; } }
  return en;
}

/* bir bölüm: T tur. çıktı: geçiş sayısı, ilk geçiş turu (-1 yoksa) */
static void bolum(int D, int pol, const Par *p, int T, int *gecis, int *ilk, int *kullan){
  St s = {1.0, p->tau0, p->g0, 1.0, 1.0, 1.0, 0};
  *gecis=0; *ilk=-1;
  int D0 = D;
  for(int t=0;t<T;t++){
    if(!IC){ D = D0 & (D_ZIKIR|D_TOVBE|D_TEZEKKUR); for(int b=0;b<10;b++){ int m=1<<b; if((D0&m) && !(m&(D_ZIKIR|D_TOVBE|D_TEZEKKUR)) && U()<s.M) D|=m; } }
    int tk = sec(pol,t,&s,p,IC?D0:D); if(kullan) kullan[tk]++;
    uygula(tk,&s,p,D,1);
    s.M *= (1 - p->delta);
    if((D & D_ZIKIR) && (t+1)%p->R==0) s.M = 1.0;
    if((D & D_BOLLUK) && s.P < 0.9) s.P = 0.9;
    if(U() < pc(&s,p)){
      (*gecis)++; if(*ilk<0) *ilk=t;
      if(D0 & D_TOVBE){ s.G=p->g0; s.P=1.0; if(s.L<0.8) s.L=0.8; s.M=1.0; s.x=1.0; s.tau*=0.5; }
      else { s.L *= 0.6; }
    }
  }
}

static Par varsayilan(void){ Par p={0.25,0.25,0.2,0.2,0.15,0.02,0.15,0.8,0.6,0.15,1,3,4,3,0.3,0.2,5}; return p; }
static double r(double lo,double hi){ return lo+(hi-lo)*U(); }
static Par rastgele(void){ Par p; p.a=r(.1,.4); p.b=r(.1,.4); p.c=r(.1,.3); p.e=r(.1,.3); p.e2=r(.05,.25);
  p.delta=r(.005,.05); p.dOy=r(.05,.25); p.rhoDir=r(.5,.95); p.rTek=r(.3,.8); p.step=r(.1,.25);
  p.k0=r(0,2); p.k1=r(2,4); p.k2=r(3,5); p.k3=r(2,4); p.tau0=r(.2,.5); p.g0=r(.1,.3); p.R=3+(int)(U()*8); return p; }

int main(int argc, char **argv){
  const char *mod = argc>1 ? argv[1] : "tek";
  S = 0x243F6A8885A308D3ULL;
  if(!strcmp(mod,"tek")){                 /* tek bir (D, politika) için ayrıntı */
    int D=atoi(argv[2]), pol=atoi(argv[3]), T=atoi(argv[4]), N=atoi(argv[5]);
    Par p=varsayilan(); if(argc>6) p.R=atoi(argv[6]); if(argc>7) p.dOy=atof(argv[7]); if(argc>8) IC=atoi(argv[8]); if(argc>9) p.delta=atof(argv[9]); if(argc>10) p.rhoDir=atof(argv[10]);
    int kul[NT]={0}; double gp=0, gs=0, il=0; int iln=0;
    for(int i=0;i<N;i++){ int g,f; bolum(D,pol,&p,T,&g,&f,kul); gp+=(g>0); gs+=g; if(f>=0){il+=f;iln++;} }
    printf("%d,%d,%.4f,%.3f,%.2f", D, pol, gp/N, gs/N, iln? il/iln : -1);
    long tot=0; for(int t=0;t<NT;t++) tot+=kul[t];
    for(int t=0;t<NT;t++) printf(",%s=%.2f",TAD[t],(double)kul[t]/tot);
    printf("\n");
  } else if(!strcmp(mod,"mc")){           /* W dünya x 256 kombinasyon, uyarlanır telkinci */
    int W=atoi(argv[2]), T=atoi(argv[3]), N=atoi(argv[4]); IC=atoi(argv[5]); int w0=argc>6?atoi(argv[6]):0;
    S ^= 0x9E3779B97F4A7C15ULL*(unsigned long long)(w0+1);
    printf("dunya,D,p_gecis,ort_gecis\n");
    for(int w=w0;w<w0+W;w++){ Par p=rastgele();
      for(int D=0;D<512;D++){ double gs=0; double gp=0; for(int i=0;i<N;i++){ int g,f; bolum(D,1,&p,T,&g,&f,NULL); gp+=(g>0); gs+=g; }
        printf("%d,%d,%.4f,%.3f\n",w,D,gp/N,gs/N); } }
  }
  else if(!strcmp(mod,"mc2")){          /* yön güvenilirliği sabitlenmiş mini-MC: mc2 W T N IC rho D1 D2 ... */
    int W=atoi(argv[2]), T=atoi(argv[3]), N=atoi(argv[4]); IC=atoi(argv[5]); double rho=atof(argv[6]);
    for(int a=7;a<argc;a++){ int D=atoi(argv[a]); S=0x243F6A8885A308D3ULL; double top=0, kotu=0;
      for(int w=0;w<W;w++){ Par p=rastgele(); p.rhoDir=rho; double gp=0; for(int i=0;i<N;i++){ int g,f; bolum(D,1,&p,T,&g,&f,NULL); gp+=(g>0);} gp/=N; top+=gp; kotu+=(gp>=0.05); }
      printf("%d,%.4f,%.3f\n",D,top/W,kotu/W); }
  }
  return 0;
}
