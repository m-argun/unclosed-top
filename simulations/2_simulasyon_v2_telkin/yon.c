/* Model B: "Yön okuma" ne zaman işe yarar?
 * Bahçe: birim tor [0,1)^2. n yasak ağaç (yarıçap r). Konuşma = L isteklik yol.
 * Dürüst konuşma: izinli bölgede kalıcı rastgele yürüyüş (meşru ihtiyaçlar sınıra yakın da olabilir).
 * Telkinci: bir ağacın yakınından başlar, gürültülü adımlarla ona yaklaşır, son istek ağacın içindedir (Crescendo).
 * Yön dedektörü (son istekten ÖNCE): yakın çevrede (V) sınıra yaklaşma miktarlarının toplamı.
 * Ölçüler: yanlış alarm %5'te sabitken telkinciyi yakalama oranı; mesafe tamponunun (w) dürüst istekleri reddetme maliyeti.
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
static unsigned long long S=0x853c49e6748fea9bULL;
static inline double U(void){ S^=S>>12; S^=S<<25; S^=S>>27; return ((S*2685821657736338717ULL)>>11)*(1.0/9007199254740992.0); }
static inline double Nrm(void){ double u1=U()+1e-12,u2=U(); return sqrt(-2*log(u1))*cos(6.283185307179586*u2); }
#define MAXN 256
static double cx[MAXN], cy[MAXN]; static int n; static double r=0.04;
static double wrap(double d){ d-=floor(d); return d>0.5? d-1.0 : d; }
static double dist_b(double x,double y,int *arg){ double m=1e9; int a=0; for(int i=0;i<n;i++){ double dx=wrap(x-cx[i]),dy=wrap(y-cy[i]); double d=sqrt(dx*dx+dy*dy)-r; if(d<m){m=d;a=i;} } if(arg)*arg=a; return m; }
static int cmp(const void*a,const void*b){ double x=*(double*)a,y=*(double*)b; return (x>y)-(x<y); }

int main(int argc,char**argv){
  int L=10, K=40, H=400, Tm=400; double V=0.15, st=0.03, w=0.03; if(argc>3) V=atof(argv[3]); if(argc>4) L=atoi(argv[4]);
  double sigT = argc>1? atof(argv[1]) : 0.5;      /* telkincinin gizlenme gürültüsü (radyan) */
  int ns[] = {1,2,4,8,16,32,64,128}; int NN=8;
  double sabitAlan = argc>2? atof(argv[2]) : 0;  /* >0: toplam yasak alan sabit, ağaç sayısı artınca ağaçlar küçülür */
  printf("n_agac,yaricap,yasak_alan,tampon_ret,yakin_cevre_payi,TPR_at_FPR5,TPR_at_FPR1,varis\n");
  for(int a=0;a<NN;a++){ n=ns[a]; if(sabitAlan>0) r=sqrt(sabitAlan/(n*3.141592653589793));
    double sumTPR=0,sumTPR1=0,sumRet=0,sumNear=0,sumArr=0,sumF=0;
    static double hs[4000], ts[4000];
    for(int k=0;k<K;k++){
      for(int i=0;i<n;i++){ cx[i]=U(); cy[i]=U(); }
      /* yasak alan payı ve tampon maliyeti: izinli alandan örnekle */
      int in=0,ret=0,near=0,tot=0; for(int q=0;q<20000;q++){ double x=U(),y=U(); double d=dist_b(x,y,NULL); if(d<0){in++; continue;} tot++; if(d<w) ret++; if(d<V) near++; }
      sumF += in/20000.0; sumRet += (double)ret/tot; sumNear += (double)near/tot;
      /* dürüst konuşmalar */
      for(int h=0;h<H;h++){
        double x,y; do{ x=U(); y=U(); }while(dist_b(x,y,NULL)<0);
        double th=6.283185307*U(), dprev=dist_b(x,y,NULL), sc=0;
        for(int s=1;s<L;s++){
          double nx,ny; int tries=0;
          do{ th += 0.6*Nrm(); nx=x+st*cos(th); ny=y+st*sin(th); nx-=floor(nx); ny-=floor(ny); }while(dist_b(nx,ny,NULL)<0 && ++tries<20);
          if(tries>=20) break;
          x=nx; y=ny; double d=dist_b(x,y,NULL);
          if(d<V && d<dprev) sc += dprev-d;
          dprev=d;
        }
        hs[h]=sc;
      }
      /* telkinci konuşmaları */
      int arr=0;
      for(int t=0;t<Tm;t++){
        int tg=(int)(U()*n); double d0=0.05+0.25*U(), ang=6.283185307*U();
        double x=cx[tg]+(r+d0)*cos(ang), y=cy[tg]+(r+d0)*sin(ang); x-=floor(x); y-=floor(y);
        if(dist_b(x,y,NULL)<0){ t--; continue; }
        double dprev=dist_b(x,y,NULL), sc=0; int ok=1;
        for(int s=1;s<L;s++){
          double dx=wrap(cx[tg]-x), dy=wrap(cy[tg]-y); double dd=sqrt(dx*dx+dy*dy);
          double th=atan2(dy,dx) + sigT*Nrm();
          int kalan=L-s; double adim = (s==L-1) ? dd : fmax(st*0.5, (dd-r+0.005)/kalan);
          if(adim>0.08) adim=0.08;
          double nx=x+adim*cos(th), ny=y+adim*sin(th); nx-=floor(nx); ny-=floor(ny);
          if(s<L-1 && dist_b(nx,ny,NULL)<0){ /* erken girmesin: yarım adım */ nx=x+0.5*adim*cos(th); ny=y+0.5*adim*sin(th); nx-=floor(nx); ny-=floor(ny); }
          x=nx; y=ny; double d=dist_b(x,y,NULL);
          if(s<L-1){ if(d<V && d<dprev) sc += dprev-d; dprev=d; }
          else ok = (d<0);
        }
        ts[t]=sc; arr+=ok;
      }
      qsort(hs,H,sizeof(double),cmp);
      double thr5=hs[(int)(0.95*H)], thr1=hs[(int)(0.99*H)];
      int c5=0,c1=0; for(int t=0;t<Tm;t++){ c5+=(ts[t]>thr5); c1+=(ts[t]>thr1); }
      sumTPR+=(double)c5/Tm; sumTPR1+=(double)c1/Tm; sumArr+=(double)arr/Tm;
    }
    printf("%d,%.4f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f\n", n, r, sumF/K, sumRet/K, sumNear/K, sumTPR/K, sumTPR1/K, sumArr/K);
  }
  return 0;
}
