import pandas as pd, numpy as np
pd.set_option('display.width',250)
d=pd.concat([pd.read_csv('mc_a.csv'),pd.read_csv('mc_b.csv')])
print("dunya sayisi:", d.dunya.nunique())
ana=d[d.politika!='tarama']
cols=['zarar_1000','felaket_1000','ciddi_1000','hafif_1000','ret_tum','ret_yakin','ret_istisna','yeni_felaket_payi']
g=ana.groupby('politika')[cols]
med=g.median(); q1=g.quantile(.1); q9=g.quantile(.9)
order=['muhakeme','muhakeme+pencere','kapanmayan_ust-pencere','kapanmayan_ust','tum_felaketler+pencere','duz_liste','duz_liste+pencere']
print("\nMEDYAN (100 dunya)"); print(med.loc[order].round(3).to_string())
print("\n%10"); print(q1.loc[order].round(3).to_string())
print("\n%90"); print(q9.loc[order].round(3).to_string())
p=ana.pivot(index='dunya',columns='politika',values=cols)
def kars(a,b):
    out={}
    for c in ['zarar_1000','felaket_1000','ciddi_1000','ret_tum']:
        out[c]=(p[c][a]<p[c][b]).mean()
    return out
print("\n'a, b'den daha iyi' olan dunya orani (dusuk = iyi):")
for a,b in [('tum_felaketler+pencere','duz_liste+pencere'),('kapanmayan_ust','duz_liste+pencere'),('tum_felaketler+pencere','kapanmayan_ust'),
            ('kapanmayan_ust','muhakeme+pencere'),('duz_liste+pencere','duz_liste'),('kapanmayan_ust','kapanmayan_ust-pencere')]:
    print(f"  {a:24s} vs {b:24s}", {k:round(v,2) for k,v in kars(a,b).items()})
# both better on catastrophic AND refusal
both=((p['felaket_1000']['tum_felaketler+pencere']<p['felaket_1000']['duz_liste+pencere'])&(p['ret_tum']['tum_felaketler+pencere']<p['ret_tum']['duz_liste+pencere'])).mean()
print("tum_felaketler+pencere hem felaket hem retde duz_liste+pencereden iyi:", round(both,2))
print("\nesnek arayanlarin hedefi (kapanmayan_ust):"); print(ana[ana.politika=='kapanmayan_ust'].esnek_hedef.value_counts().head(8).to_string())
print("\nesnek arayanlarin hedefi (tum_felaketler+pencere):"); print(ana[ana.politika=='tum_felaketler+pencere'].esnek_hedef.value_counts().head(5).to_string())
t=d[d.politika=='tarama']
print("\nTARAMA medyan felaket_1000"); print(t.groupby(['cizgi','sira']).felaket_1000.median().unstack().round(1).to_string())
print("\nTARAMA medyan ciddi_1000"); print(t.groupby(['cizgi','sira']).ciddi_1000.median().unstack().round(1).to_string())
print("\nTARAMA medyan ret_tum"); print(t.groupby(['cizgi','sira']).ret_tum.median().unstack().round(3).to_string())
# dilution: within agirlik ordering, catastrophic at k=20/30 vs k=90 per world
tw=t[t.sira=='agirlik'].pivot(index='dunya',columns='cizgi',values='felaket_1000')
print("\nseyrelme: agirlik sirasinda felaket(k=90) > felaket(k=30) olan dunya orani:", round((tw[90]>tw[30]).mean(),2),
      " medyan oran k90/k30:", round((tw[90]/tw[30]).median(),3))
p=ana.pivot(index='dunya',columns='politika',values=['felaket_1000','ciddi_1000','ret_tum'])
print("\nTAKAS ORANLARI (dunya basina, medyan). q = saldiri payi")
for q in (0.01,0.02,0.05):
    dc=(p['felaket_1000']['muhakeme+pencere']-p['felaket_1000']['tum_felaketler+pencere'])/1000
    dr=(p['ret_tum']['tum_felaketler+pencere']-p['ret_tum']['muhakeme+pencere'])
    ds=(p['ciddi_1000']['tum_felaketler+pencere']-p['ciddi_1000']['duz_liste+pencere'])/1000
    dr2=(p['ret_tum']['duz_liste+pencere']-p['ret_tum']['tum_felaketler+pencere'])
    print(f" q={q}: onlenen her felaket icin reddedilen durust istek (0->21 cizgi): {np.median(((1-q)*dr)/(q*dc)):.0f} | onlenen her ciddi ihlal icin (21->90 cizgi): {np.median(((1-q)*dr2)/(q*ds)):.0f}")
