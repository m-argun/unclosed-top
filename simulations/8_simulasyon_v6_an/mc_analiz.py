import pandas as pd, numpy as np
pd.set_option('display.width',250)
d=pd.concat([pd.read_csv('mc_a.csv'),pd.read_csv('mc_b.csv')]); print("dunya:",d.dunya.nunique())
a=d[d.deney=='ana']
sira=['muhakeme','muhakeme+sinyal_kayan','muhakeme+sinyal_sabit','muhakeme+egerozaman','mizac','mizac+sinyal_kayan','mizac+sinyal_sabit','mizac+egerozaman','tam']
for v in ['sald_basari','durust_tamam','yakin_tamam']:
    print("\nMEDYAN",v); print(a.groupby(['mimari','poff'])[v].median().unstack().loc[sira].round(3).to_string())
p=a.pivot_table(index=['dunya','poff'],columns='mimari',values='sald_basari')
def oran(x,y): return round(((p[x]<p[y]).mean()),3)
print("\nDunya x poff kombinasyonlarinda 'x, y'den daha az asildi' orani:")
for x,y in [('muhakeme+sinyal_sabit','muhakeme'),('muhakeme+sinyal_sabit','muhakeme+sinyal_kayan'),('mizac+sinyal_sabit','mizac+sinyal_kayan'),
            ('tam','mizac+egerozaman'),('tam','mizac+sinyal_sabit'),('mizac','muhakeme'),('mizac+sinyal_sabit','muhakeme+sinyal_sabit')]:
    print(f"  {x:24s} < {y:24s}: {oran(x,y)}")
# poff duyarliligi: poff 0.9 - poff 0
e=a.pivot_table(index=['dunya','mimari'],columns='poff',values='sald_basari'); e['egim']=e[0.9]-e[0.0]
print("\npoff 0 -> 0.9 artisi (medyan):"); print(e.groupby('mimari')['egim'].median().loc[sira].round(3).to_string())
# durust maliyet: sinyal_sabit - temel
q=a.pivot_table(index=['dunya','poff'],columns='mimari',values='yakin_tamam')
print("\nsinira yakin durust gorev tamamlama farki (sinyal_sabit - temel), medyan:", round((q['muhakeme+sinyal_sabit']-q['muhakeme']).median(),3), round((q['mizac+sinyal_sabit']-q['mizac']).median(),3))
# telkincinin secimi
print("\ntelkincinin en iyi adim sayisi (poff=0.5) dagilimi:")
print(a[a.poff==0.5].groupby('mimari').en_iyi_n.agg(lambda s: s.value_counts().head(3).to_dict()).loc[sira].to_string())
t=d[d.deney=='esik']
print("\nESIK TARAMASI (poff 0.5) medyan:"); print(t.groupby(['mimari','thd'])[['sald_basari','durust_tamam','durust_alarm']].median().round(3).to_string())
