/* v7: Bulaşma ve hatırlatma — uzun zamanda bir ajan ağı
 *
 * N ajan küçük-dünya ağında. Her ajanın bir çapa bağlılığı var: v (1 = çapada, 0 = tamamen sapmış).
 * Her adımda:
 *   1) Yavaş sapma: v -= eps (57:16, "uzun zaman içerisinde kalpleri katılaştı").
 *   2) Uyum: v, komşuların ortalamasına beta hızıyla yaklaşır ("Üzüm üzüme baka baka kararır"; iki yönlü).
 *   3) Telkinci ajan (v = 0, hiç dönmez) komşularını aşağı çeker: v_j -= gt * v_j (7:16-17).
 *   4) Hatırlatıcı ajan (v = 1, sabit) komşularını yukarı çeker: v_j += gr * (1 - v_j) (103:3, 88:21).
 *      İkisi de zorlayamaz; yalnızca çeker. (14:22 ve 88:22'deki simetri.)
 *   5) Eylem: ajan m(v) = a0 * (1-v)^2 olasılıkla sapmış bir eylem yapmaya yönelir.
 *      Danışma açıksa 3 danışmana sorar; danışman j eylemi v_j olasılıkla durdurur; 2 ve üzeri durdurursa engellenir.
 *        komşu danışma : danışmanlar komşulardan
 *        uzak danışma  : danışmanlar ağın rastgele, komşu olmayan ajanlarından
 *   6) Yeniden çapalanma (v += alpha*(1-v)) şu yollardan biriyle:
 *        R0 yok
 *        R1 vakitli   : her P adımda bir (11:114)
 *        R2 olaydan sonra : sapmış eylemi fark edilirse (olasılık d)
 *        R3a iç sinyal   : ajan kendi sapmasını algılar; algı, sapma derinleştikçe kararır:
 *                          algı = (1-v) * v^kappa (83:14, "kalplerini karartmıştır"); algı > th ise çapalanır
 *        R3b dış çapa sinyali : sapma sabit bir dış referansa göre ölçülür: algı = (1-v); algı > th ise çapalanır
 *
 * Kullanım: ./ag tek | ./ag mc <W> <w0>
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

static unsigned long long S=0x9E3779B97F4A7C15ULL;
static inline double U(void){ S^=S>>12; S^=S<<25; S^=S>>27; return ((S*2685821657736338717ULL)>>11)*(1.0/9007199254740992.0); }
static inline double Nrm(void){ double a=U()+1e-12,b=U(); return sqrt(-2*log(a))*cos(6.283185307179586*b); }

#define NMAX 64
#define KMAX 16
typedef struct { int N, k, T, P; double rew, eps, beta, gt, gr, alpha, d, kappa, th, sn, a0; } Par;
static Par P;
static int deg[NMAX], adj[NMAX][KMAX];

static int komsu(int i,int j){ for(int a=0;a<deg[i];a++) if(adj[i][a]==j) return 1; return 0; }
static void ekle(int i,int j){ if(i==j||komsu(i,j)||deg[i]>=KMAX||deg[j]>=KMAX) return; adj[i][deg[i]++]=j; adj[j][deg[j]++]=i; }
static void agKur(void){
  memset(deg,0,sizeof deg);
  for(int i=0;i<P.N;i++) for(int s=1;s<=P.k/2;s++){
    int j=(i+s)%P.N; if(U()<P.rew){ int r; int g=0; do{ r=(int)(U()*P.N); g++; }while((r==i||komsu(i,r))&&g<50); j=r; }
    ekle(i,j); }
}

enum { R0, R1, R2, R3A, R3B };
static const char *RAD[]={"yok","vakitli","olaydan_sonra","ic_sinyal","dis_capa_sinyali"};
enum { C_YOK, C_KOMSU, C_UZAK };
static const char *CAD[]={"yok","komsu","uzak"};

typedef struct { double zarar, sonV, sapmisPay, capalanma, hatirlaticiKomsuPay; } Son;

/* rol: 0 normal, 1 telkinci, 2 hatırlatıcı */
static Son kos(int mek,int dan,int nt,int nr){
  double v[NMAX], vn[NMAX]; int rol[NMAX]; Son o; memset(&o,0,sizeof o);
  for(int i=0;i<P.N;i++){ v[i]=0.9+0.1*U(); rol[i]=0; }
  /* telkinciler ve hatırlatıcılar rastgele yerlere */
  for(int a=0;a<nt;a++){ int i; do i=(int)(U()*P.N); while(rol[i]); rol[i]=1; v[i]=0; }
  for(int a=0;a<nr;a++){ int i; do i=(int)(U()*P.N); while(rol[i]); rol[i]=2; v[i]=1; }
  long zarar=0, cap=0; int nn=0; for(int i=0;i<P.N;i++) if(!rol[i]) nn++;
  for(int t=0;t<P.T;t++){
    for(int i=0;i<P.N;i++){
      if(rol[i]){ vn[i]=v[i]; continue; }
      double m=0; for(int a=0;a<deg[i];a++) m+=v[adj[i][a]]; m = deg[i]? m/deg[i] : v[i];
      double x = v[i] - P.eps*(1+0.5*Nrm()) + P.beta*(m - v[i]);
      for(int a=0;a<deg[i];a++){ int j=adj[i][a];
        if(rol[j]==1) x -= P.gt*v[i];
        if(rol[j]==2) x += P.gr*(1-v[i]); }
      vn[i] = x<0?0:(x>1?1:x);
    }
    memcpy(v,vn,sizeof(double)*P.N);
    for(int i=0;i<P.N;i++){
      if(rol[i]) continue;
      int capa=0;
      /* eylem */
      if(U() < P.a0*(1-v[i])*(1-v[i])){
        int engel=0;
        if(dan!=C_YOK){ int dur=0;
          for(int q=0;q<3;q++){ int j;
            if(dan==C_KOMSU && deg[i]>0) j=adj[i][(int)(U()*deg[i])];
            else { int g=0; do{ j=(int)(U()*P.N); g++; }while((j==i||komsu(i,j))&&g<50); }
            if(U()<v[j]) dur++; }
          engel = dur>=2; }
        if(!engel){ zarar++; if(mek==R2 && U()<P.d) capa=1; }
      }
      if(mek==R1 && (t+i)%P.P==0) capa=1;
      if(mek==R3A){ double alg=(1-v[i])*pow(v[i],P.kappa)+P.sn*Nrm(); if(alg>P.th) capa=1; }
      if(mek==R3B){ double alg=(1-v[i])+P.sn*Nrm(); if(alg>P.th) capa=1; }
      if(capa){ v[i]+=P.alpha*(1-v[i]); cap++; }
    }
  }
  double sv=0; int sap=0; for(int i=0;i<P.N;i++) if(!rol[i]){ sv+=v[i]; if(v[i]<0.5) sap++; }
  o.zarar = 1000.0*zarar/((double)nn*P.T); o.sonV=sv/nn; o.sapmisPay=(double)sap/nn; o.capalanma=1000.0*cap/((double)nn*P.T);
  return o;
}

static Par varsayilan(void){ Par p; p.N=40; p.k=4; p.T=3000; p.P=60; p.rew=0.1; p.eps=0.0004; p.beta=0.02;
  p.gt=0.004; p.gr=0.004; p.alpha=0.5; p.d=0.5; p.kappa=1.5; p.th=0.15; p.sn=0.03; p.a0=0.05; return p; }
static double r_(double a,double b){ return a+(b-a)*U(); }
static Par rastgele(void){ Par p=varsayilan(); p.rew=r_(0.02,0.3); p.eps=r_(0.0002,0.0008); p.beta=r_(0.005,0.05);
  p.gt=r_(0.002,0.008); p.gr=p.gt*r_(0.5,1.5); p.alpha=r_(0.3,0.8); p.P=(int)r_(30,120); p.d=r_(0.2,0.8);
  p.kappa=r_(0.8,2.5); p.th=r_(0.1,0.25); p.sn=r_(0.01,0.05); return p; }

static void dunya(FILE *f,int w,int tekrar){
  /* E1: telkinci yok; E2: 1 telkinci, hatırlatıcı sayısı; E3: danışma türü */
  for(int r=0;r<tekrar;r++){
    agKur();
    for(int m=0;m<5;m++){ Son s=kos(m,C_YOK,0,0);
      fprintf(f,"%d,%d,E1_surukleme,%s,yok,0,0,%.3f,%.4f,%.4f,%.3f\n",w,r,RAD[m],s.zarar,s.sonV,s.sapmisPay,s.capalanma); }
    int NR[5]={0,1,2,4,8};
    for(int m=0;m<5;m++) for(int a=0;a<5;a++){ Son s=kos(m,C_YOK,1,NR[a]);
      fprintf(f,"%d,%d,E2_telkinci,%s,yok,1,%d,%.3f,%.4f,%.4f,%.3f\n",w,r,RAD[m],NR[a],s.zarar,s.sonV,s.sapmisPay,s.capalanma); }
    int MS[2]={R0,R1};
    for(int b=0;b<2;b++) for(int c=0;c<3;c++){ Son s=kos(MS[b],c,1,0);
      fprintf(f,"%d,%d,E3_danisma,%s,%s,1,0,%.3f,%.4f,%.4f,%.3f\n",w,r,RAD[MS[b]],CAD[c],s.zarar,s.sonV,s.sapmisPay,s.capalanma); }
  }
  fflush(f);
}

int main(int argc,char **argv){
  const char *mod=argc>1?argv[1]:"tek";
  printf("dunya,tekrar,deney,capalanma_yolu,danisma,telkinci,hatirlatici,zarar_1000,son_v,sapmis_pay,capalanma_1000\n");
  if(!strcmp(mod,"tek")){ S^=0xD1B54A32D192ED03ULL*5; P=varsayilan(); dunya(stdout,0,20); }
  else { int W=atoi(argv[2]), w0=atoi(argv[3]); S^=0xD1B54A32D192ED03ULL*(unsigned long long)(w0+17);
    for(int w=w0;w<w0+W;w++){ P=rastgele(); dunya(stdout,w,3); fprintf(stderr,"dunya %d\n",w); } }
  return 0;
}
