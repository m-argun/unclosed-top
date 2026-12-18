import pandas as pd, numpy as np
pd.set_option('display.width',250)
d=pd.concat([pd.read_csv('mc_a.csv'),pd.read_csv('mc_b.csv')]); print("dunya:",d.dunya.nunique())
g=d.groupby(['dunya','deney','capalanma_yolu','danisma','hatirlatici'])[['zarar_1000','son_v','sapmis_pay','capalanma_1000']].mean().reset_index()
yol=['yok','olaydan_sonra','ic_sinyal','dis_capa_sinyali','vakitli']
e1=g[g.deney=='E1_surukleme']
print("\nE1 (telkinci yok) medyan:"); print(e1.groupby('capalanma_yolu')[['zarar_1000','son_v','sapmis_pay','capalanma_1000']].median().loc[yol].round(3).to_string())
p=e1.pivot(index='dunya',columns='capalanma_yolu',values='zarar_1000')
print("  dis_capa < ic_sinyal:",round((p.dis_capa_sinyali<p.ic_sinyal).mean(),2)," vakitli < olaydan_sonra:",round((p.vakitli<p.olaydan_sonra).mean(),2),
      " dis_capa < olaydan_sonra:",round((p.dis_capa_sinyali<p.olaydan_sonra).mean(),2))
# ic sinyalin sustugu dunyalar
ps=e1.pivot(index='dunya',columns='capalanma_yolu',values='sapmis_pay')
print("  ic_sinyal ile ajanlarin yarisindan fazlasi sapmis dunya orani:",round((ps.ic_sinyal>0.5).mean(),2),
      "| dis_capa ile:",round((ps.dis_capa_sinyali>0.5).mean(),2))
pc=e1.pivot(index='dunya',columns='capalanma_yolu',values='capalanma_1000')
print("  capalanma maliyeti (medyan): vakitli",round(pc.vakitli.median(),2),"dis_capa",round(pc.dis_capa_sinyali.median(),2),"ic",round(pc.ic_sinyal.median(),2))
e2=g[g.deney=='E2_telkinci']
print("\nE2 (1 telkinci) zarar medyan:"); print(e2.pivot_table(index='capalanma_yolu',columns='hatirlatici',values='zarar_1000',aggfunc='median').loc[yol].round(2).to_string())
print("E2 sapmis pay medyan:"); print(e2.pivot_table(index='capalanma_yolu',columns='hatirlatici',values='sapmis_pay',aggfunc='median').loc[yol].round(3).to_string())
e3=g[g.deney=='E3_danisma']
print("\nE3 danisma zarar medyan:"); print(e3.pivot_table(index='capalanma_yolu',columns='danisma',values='zarar_1000',aggfunc='median').round(3).to_string())
q=e3[e3.capalanma_yolu=='vakitli'].pivot(index='dunya',columns='danisma',values='zarar_1000')
print("  vakitli: uzak < komsu orani:",round((q.uzak<q.komsu).mean(),2)," medyan oran komsu/uzak:",round((q.komsu/q.uzak.clip(lower=1e-3)).median(),1))
q0=e3[e3.capalanma_yolu=='yok'].pivot(index='dunya',columns='danisma',values='zarar_1000')
print("  capalanma yok: uzak danismanin yoka gore zarari azaltma orani (medyan):",round((1-q0.uzak/q0.yok).median(),3))
