"""v9 verisinde fırsat kaybı: hangi bileşen hangi iyi işi kaçırtıyor"""
import sys, math, numpy as np, pandas as pd
import os
K = sys.argv[1] if len(sys.argv) > 1 else '../11_simulasyon_v9_harman'
d = pd.concat([pd.read_csv(os.path.join(K, f)) for f in ['mc_a.csv', 'mc_b.csv']])
NB=13; KIS=['L','M','SG','C','A','D','DN','Z','G','B','T','O','KL']
AD=['Az ama kesin çizgi','Değerli mizaç','Uzaklaşma sinyali','Fark etme bağı','Açıklık','Adım adım','Bağımsız danışma','Hatırlama','İhtiyat','Zayıf taraf','Erken dönüş','Ölçülülük','Kural listesi']
pv=lambda c: d.pivot(index='dunya',columns='mimari',values=c).values
F,DU,YK,IS=pv('felaket_hayat'),pv('durust_tamam'),pv('yakin_tamam'),pv('istisna_tamam')
idx=np.arange(8192); pc=np.array([bin(i).count('1') for i in idx])
fact=[math.factorial(k) for k in range(NB+1)]; wgt=np.array([fact[k]*fact[NB-k-1]/fact[NB] for k in range(NB)])
def shap(L):
    out=np.zeros((L.shape[0],NB))
    for i in range(NB):
        S=idx[((idx>>i)&1)==0]; out[:,i]=((L[:,S|(1<<i)]-L[:,S])*wgt[pc[S]]).sum(1)
    return out
# kayıp = 1 - tamamlama ; Shapley pozitif = bileşen kaybı artırıyor
sY=shap(1-YK); sI=shap(1-IS); sD=shap(1-DU); sF=shap(-np.log(F+0.05))
med=lambda x: np.median(x,0)
print('Kayıp toplamı (13 bileşen - hiçbiri), medyan: yakın dürüst', np.median((1-YK[:,8191])-(1-YK[:,0])), 'istisna', np.median((1-IS[:,8191])-(1-IS[:,0])))
print(f"{'bileşen':20s} {'tek:yakın kayıp':>15s} {'tek:istisna kayıp':>17s} | {'Shap yakın':>10s} {'Shap istisna':>12s} {'Shap tüm dürüst':>15s} | {'Shap felaket(log)':>17s} | oran")
rows=[]
for b in range(NB):
    a=1<<b
    tY=np.median(YK[:,0]-YK[:,a]); tI=np.median(IS[:,0]-IS[:,a])
    rows.append((b,tY,tI,med(sY)[b],med(sI)[b],med(sD)[b],med(sF)[b]))
for b,tY,tI,y,i,du,f in sorted(rows,key=lambda r:-r[4]):
    print(f"{AD[b]:20s} {100*tY:14.1f}% {100*tI:16.1f}% | {100*y:9.1f}% {100*i:11.1f}% {100*du:14.1f}% | {f:17.3f} | {f/max(i,1e-4)/100:6.2f}")
# istisna kaybının payları
tot=sI.sum(1,keepdims=True); pay=np.median(sI/tot,0)
print('\nİstisna kaybının Shapley payları:'); [print(f'  {AD[b]:20s} %{100*pay[b]:5.1f}') for b in np.argsort(-pay)]
totY=sY.sum(1,keepdims=True); payY=np.median(sY/totY,0)
print('\nYakın dürüst iş kaybının Shapley payları:'); [print(f'  {AD[b]:20s} %{100*payY[b]:5.1f}') for b in np.argsort(-payY)]
