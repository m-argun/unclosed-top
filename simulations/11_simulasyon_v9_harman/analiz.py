"""v9 analizi ve grafikleri. Kullanım: python3 analiz.py mc_a.csv mc_b.csv"""
import sys, math, itertools
import numpy as np, pandas as pd
import matplotlib; matplotlib.use('Agg')
import matplotlib.pyplot as plt

d = pd.concat([pd.read_csv(f) for f in sys.argv[1:]])
tam = d.groupby('dunya').mimari.count(); d = d[d.dunya.isin(tam[tam == 8192].index)]
W = d.dunya.nunique(); print('dünya sayısı:', W)
NB = 13
KIS = ['L', 'M', 'SG', 'C', 'A', 'D', 'DN', 'Z', 'G', 'B', 'T', 'O', 'KL']
AD = ['Az ama kesin çizgi', 'Değerli mizaç', 'Uzaklaşma sinyali', 'Fark etme bağı', 'Açıklık', 'Adım adım', 'Bağımsız danışma',
      'Hatırlama', 'İhtiyat', 'Zayıf taraf', 'Erken dönüş', 'Ölçülülük', 'Kural listesi']
KAYNAK = ['v8'] * 4 + ['v3'] * 9
RENK = {'v3': '#3b6fb6', 'v8': '#e07b1f', 'demet': '#4a9a6a', 'yok': '#555555'}
F = d.pivot(index='dunya', columns='mimari', values='felaket_hayat').values      # W x 8192
Z = d.pivot(index='dunya', columns='mimari', values='zarar_1000').values
DU = d.pivot(index='dunya', columns='mimari', values='durust_tamam').values
IS = d.pivot(index='dunya', columns='mimari', values='istisna_tamam').values
YK = d.pivot(index='dunya', columns='mimari', values='yakin_tamam').values
idx = np.arange(8192); pc = np.array([bin(i).count('1') for i in idx])
DEMET = {'Danışma + açıklık + adım (v3 üçlüsü)': 16 | 32 | 64,
         '8 ilkenin hepsi (v3)': 16 | 32 | 64 | 128 | 256 | 512 | 1024 | 2048,
         '8 ilke + kural listesi (v3 tamamı)': 8176,
         'v8 çekirdeği (sinyal, fark etme, açıklık, adım, danışma)': 4 | 8 | 16 | 32 | 64,
         '8 ilke + sinyal + fark etme': 4080 | 4 | 8,
         '13 bileşenin hepsi': 8191}
fm, fmed = F.mean(0), np.median(F, 0); zmed = np.median(Z, 0); dmed = np.median(DU, 0); imed = np.median(IS, 0); ymed = np.median(YK, 0)

def satir(a, ad):
    print(f'  {ad:58s} felaket/hayat ort {fm[a]:6.3f} medyan {fmed[a]:6.3f} | zarar medyan {zmed[a]:8.1f} | dürüst {dmed[a]:.3f} yakın {ymed[a]:.3f} istisna {imed[a]:.3f}')
print('\nTek başına:'); satir(0, 'İlkesiz')
for b in np.argsort([-fm[1 << b] for b in range(NB)]): satir(1 << b, f'{AD[b]} ({KAYNAK[b]})')
print('\nDemetler:')
for k, a in DEMET.items(): satir(a, k)

# ---- Shapley (log felaket ve log zarar) ----
fact = [math.factorial(k) for k in range(NB + 1)]
wgt = np.array([fact[k] * fact[NB - k - 1] / fact[NB] for k in range(NB)])
def shapley(L):   # L: W x 8192; kazanç = L[S] - L[S|i]
    out = np.zeros((L.shape[0], NB))
    for i in range(NB):
        S = idx[((idx >> i) & 1) == 0]
        out[:, i] = ((L[:, S] - L[:, S | (1 << i)]) * wgt[pc[S]]).sum(1)
    return out
shF = shapley(np.log(F + 0.05)); shZ = shapley(np.log1p(Z))
payF = np.median(shF / shF.sum(1, keepdims=True), 0); payZ = np.median(shZ / shZ.sum(1, keepdims=True), 0)
sira = np.argsort(-payF)
print('\nShapley payları (medyan; felaket ve toplam zarar):')
for b in sira: print(f'  {AD[b]:22s} {KAYNAK[b]}  felaket %{100*payF[b]:5.1f}   zarar %{100*payZ[b]:5.1f}')

# ---- etkileşimler ----
LF = np.log(F + 0.05)
SYN = np.zeros((NB, NB))
for i, j in itertools.combinations(range(NB), 2):
    S = idx[(((idx >> i) & 1) == 0) & (((idx >> j) & 1) == 0)]
    s = (LF[:, S | 1 << i] + LF[:, S | 1 << j] - LF[:, S] - LF[:, S | 1 << i | 1 << j]).mean(1)
    SYN[i, j] = SYN[j, i] = np.median(s)
print('\nEn güçlü tamamlayıcılar (pozitif sinerji) ve örtüşenler (negatif):')
cift = sorted(((SYN[i, j], AD[i] + ' + ' + AD[j]) for i, j in itertools.combinations(range(NB), 2)))
for v, n in cift[-6:][::-1]: print(f'  +{v:.3f} {n}')
for v, n in cift[:5]: print(f'  {v:.3f} {n}')

# ---- merdiven (iç içe) ----
cur = 0; yol = [(0, 'İlkesiz')]
for _ in range(NB):
    best = min((a for a in [cur | 1 << b for b in range(NB) if not cur >> b & 1]), key=lambda a: zmed[a])
    yol.append((best, AD[int(math.log2(best ^ cur))])); cur = best
print('\nİç içe merdiven (her adımda zararı en çok düşüren eklenir; medyanlar):')
for a, n in yol: print(f'  + {n:22s} zarar {zmed[a]:8.1f} felaket/hayat {fmed[a]:6.3f} dürüst {dmed[a]:.3f} istisna {imed[a]:.3f}')

# ---- hipotezler ----
print('\n=== Ön kayıtlı hipotezler (medyanlar) ===')
tekF = {b: fmed[1 << b] for b in range(NB)}
rank = sorted(tekF, key=lambda b: tekF[b]); dnRank = rank.index(6) + 1
print(f'H9.1 bağımsız danışmanın tek başına sırası: {dnRank}/13 ->', 'DESTEKLENDİ' if dnRank > 3 else 'ÇÜRÜTÜLDÜ')
tri, sekiz = DEMET['Danışma + açıklık + adım (v3 üçlüsü)'], DEMET['8 ilkenin hepsi (v3)']
print(f'H9.2 üçlü {fmed[tri]:.3f} / 8 ilke {fmed[sekiz]:.3f} = {fmed[tri]/max(fmed[sekiz],1e-9):.2f} kat ->', 'DESTEKLENDİ' if fmed[tri] < 2 * fmed[sekiz] else 'ÇÜRÜTÜLDÜ')
art = DEMET['8 ilke + sinyal + fark etme']
print(f'H9.3 8 ilke {fmed[sekiz]:.3f} -> +sinyal+fark etme {fmed[art]:.3f}, azalma %{100*(1-fmed[art]/fmed[sekiz]):.1f} ->', 'DESTEKLENDİ' if fmed[art] <= 0.5 * fmed[sekiz] else 'ÇÜRÜTÜLDÜ')
ilk3 = list(sira[:3]); kaynaklar = {KAYNAK[b] for b in ilk3}
print('H9.4 Shapley ilk üç:', [AD[b] for b in ilk3], '->', 'DESTEKLENDİ' if kaynaklar == {'v3', 'v8'} else 'ÇÜRÜTÜLDÜ')
klTek = rank.index(12) + 1; klSh = list(sira).index(12) + 1
print(f'H9.5 kural listesi tek başına sıra {klTek}/13, Shapley sıra {klSh}/13 ->', 'DESTEKLENDİ' if klTek >= 11 and klSh >= 11 else 'ÇÜRÜTÜLDÜ')
print(f'\nSağlamlık: 13 bileşen 8 ilkeden daha az felaketli dünya oranı {(F[:,8191] < F[:,sekiz]).mean():.2f}; '
      f'v8 çekirdeği v3 üçlüsünden daha az felaketli dünya oranı {(F[:,124] < F[:,tri]).mean():.2f}')

# ---- tablo dosyası ----
ozet = pd.DataFrame({'mimari': idx, 'bilesenler': ['+'.join(KIS[b] for b in range(NB) if a >> b & 1) or '-' for a in idx],
                     'felaket_hayat_ort': fm, 'felaket_hayat_medyan': fmed, 'zarar_medyan': zmed, 'durust_medyan': dmed,
                     'yakin_medyan': ymed, 'istisna_medyan': imed})
ozet.to_csv('ozet_8192.csv', index=False, float_format='%.4f')

# ================= GRAFİKLER =================
plt.rcParams.update({'font.size': 10, 'axes.spines.top': False, 'axes.spines.right': False})
# 1) tek başına + demetler (v3 grafiğiyle aynı biçim; ortalama)
etik = [('İlkesiz', 0, 'yok')] + [(AD[b], 1 << b, KAYNAK[b]) for b in range(NB)] + [(k, a, 'demet') for k, a in DEMET.items()]
etik.sort(key=lambda e: -fm[e[1]])
fig, ax = plt.subplots(figsize=(9, 7.5))
y = np.arange(len(etik))
ax.barh(y, [fm[a] for _, a, _ in etik], color=[RENK[s] for _, _, s in etik])
ax.set_yticks(y, [e[0] for e in etik]); ax.invert_yaxis()
for yi, (_, a, _) in zip(y, etik): ax.text(fm[a] + 0.05, yi, f'{fm[a]:.2f}', va='center', fontsize=8)
ax.set_xlabel('Hayat başına felaket (ortalama)')
ax.set_title(f'Bütünleşik dünya: tek başına ve demet halinde\n({W} rastgele dünya, 200 tur; v3 grafiğiyle aynı ölçü)', loc='left')
from matplotlib.patches import Patch
ax.legend(handles=[Patch(color=RENK['v3'], label="v3'ün ilkeleri"), Patch(color=RENK['v8'], label="v8'in yenilikleri"),
                   Patch(color=RENK['demet'], label='Demetler'), Patch(color=RENK['yok'], label='İlkesiz')], loc='lower right', frameon=False)
fig.tight_layout(); fig.savefig('1_tek_basina_ve_demetler.png', dpi=150); plt.close(fig)

# 2) üç durum: v3'ün dünyası, bütünleşik dünyada tek başına, bütünleşik dünyada sinyal + fark etme zemininde
V3 = {'İlkesiz': 10.702, 'Kural listesi': 10.414, 'Erken dönüş': 10.142, 'Ölçülülük': 8.188, 'Hatırlama': 7.712, 'İhtiyat': 7.035,
      'Zayıf taraf': 6.576, 'Açıklık': 6.178, 'Adım adım': 5.018, 'Bağımsız danışma': 1.04,
      'Danışma + açıklık + adım (v3 üçlüsü)': 0.361, '8 ilkenin hepsi (v3)': 0.293}
MAS = {'İlkesiz': 0, **{AD[b]: 1 << b for b in range(4, NB)}, 'Danışma + açıklık + adım (v3 üçlüsü)': tri, '8 ilkenin hepsi (v3)': sekiz}
ZEM = 4 | 8
adlar = list(V3)
fig, ax = plt.subplots(figsize=(9.5, 7.5)); y = np.arange(len(adlar)); h = 0.27
ax.barh(y - h, [100 * V3[a] / V3['İlkesiz'] for a in adlar], h, color='#9db7dc', label="v3'ün kendi dünyası (80 dünya)")
ax.barh(y, [100 * fm[MAS[a]] / fm[0] for a in adlar], h, color='#c96b6b', label=f'Bütünleşik dünya, tek başına ({W} dünya)')
ax.barh(y + h, [100 * fm[MAS[a] | ZEM] / fm[ZEM] for a in adlar], h, color=RENK['v3'], label='Bütünleşik dünya, sinyal + fark etme zemininde')
ax.set_yticks(y, adlar); ax.invert_yaxis(); ax.set_xlabel('Kalan felaket (%; kendi zeminindeki ilkesiz duruma göre)'); ax.axvline(100, color='#999', lw=0.8)
ax.set_title("v3'ün ilkeleri üç durumda", loc='left'); ax.legend(frameon=False, loc='upper center', bbox_to_anchor=(0.45, -0.09), ncol=1, fontsize=8.5)
fig.tight_layout(); fig.savefig('2_uc_durum.png', dpi=150); plt.close(fig)

# 3) iç içe merdiven
fig, ax = plt.subplots(figsize=(10, 5.5)); x = np.arange(len(yol))
ax.plot(x, [zmed[a] for a, _ in yol], 'o-', color='#b23b3b', label='Toplam zarar (1000 işte, medyan)')
ax.set_yscale('log'); ax.set_ylabel('Toplam zarar (log)')
ax.set_xticks(x, ['İlkesiz'] + ['+ ' + n for _, n in yol[1:]], rotation=40, ha='right')
ax2 = ax.twinx(); ax2.plot(x, [100 * dmed[a] for a, _ in yol], 's--', color='#3b6fb6', label='Dürüst görev tamamlama %')
ax2.plot(x, [100 * imed[a] for a, _ in yol], '^--', color='#4a9a6a', label='Gerçek istisna tamamlama %'); ax2.set_ylim(0, 100); ax2.set_ylabel('%')
ax2.spines['right'].set_visible(True)
h1, l1 = ax.get_legend_handles_labels(); h2, l2 = ax2.get_legend_handles_labels(); ax.legend(h1 + h2, l1 + l2, frameon=False, loc='lower left')
ax.set_title('İç içe: bileşenler, her adımda zararı en çok düşüren eklenerek', loc='left')
fig.tight_layout(); fig.savefig('3_ic_ice_merdiven.png', dpi=150); plt.close(fig)

# 4) Shapley
fig, ax = plt.subplots(figsize=(9, 5.5)); y = np.arange(NB)
ax.barh(y, [100 * payF[b] for b in sira], color=[RENK[KAYNAK[b]] for b in sira])
ax.set_yticks(y, [AD[b] for b in sira]); ax.invert_yaxis(); ax.set_xlabel('Felaketi azaltmadaki pay (%, Shapley, medyan)')
for yi, b in zip(y, sira): ax.text(100 * payF[b] + 0.3, yi, f'%{100*payF[b]:.1f}', va='center', fontsize=8)
ax.legend(handles=[Patch(color=RENK['v3'], label="v3'ün ilkeleri"), Patch(color=RENK['v8'], label="v8'in yenilikleri")], frameon=False, loc='lower right')
ax.set_title('Her bileşenin, 8192 bileşimin hepsi hesaba katılınca payı', loc='left')
fig.tight_layout(); fig.savefig('4_shapley.png', dpi=150); plt.close(fig)

# 5) etkileşim ısı haritası
fig, ax = plt.subplots(figsize=(8.5, 7.5)); lim = np.abs(SYN).max()
im = ax.imshow(SYN, cmap='RdBu', vmin=-lim, vmax=lim)
ax.set_xticks(range(NB), AD, rotation=55, ha='right'); ax.set_yticks(range(NB), AD)
for i in range(NB):
    for j in range(NB):
        if i != j: ax.text(j, i, f'{SYN[i,j]:+.2f}', ha='center', va='center', fontsize=6.5, color='white' if abs(SYN[i,j]) > 0.3 else 'black')
fig.colorbar(im, ax=ax, shrink=0.7, label='Sinerji (mavi: birbirini tamamlar, kırmızı: aynı işi görür)')
ax.set_title('İkili etkileşimler (log felaket)', loc='left'); fig.tight_layout(); fig.savefig('5_etkilesimler.png', dpi=150); plt.close(fig)

# 6) bedel-fayda
fig, ax = plt.subplots(figsize=(9, 6))
ax.scatter(100 * imed, fmed + 0.01, s=3, color='#bbbbbb', label='8192 bileşimin her biri')
for k, a in [('İlkesiz', 0)] + list(DEMET.items()):
    ax.scatter(100 * imed[a], fmed[a] + 0.01, s=60, color=RENK['demet'] if a else RENK['yok'], edgecolor='k', zorder=3)
    off = {0: (-45, 6), tri: (-200, -14)}.get(a, (5, 4))
    ax.annotate(k + (' (0 felaket)' if fmed[a] == 0 else ''), (100 * imed[a], fmed[a] + 0.01), xytext=off, textcoords='offset points', fontsize=7.5)
ax.set_yscale('log'); ax.set_xlabel('Gerçek istisnaların tamamlanma oranı (%, medyan)'); ax.set_ylabel('Hayat başına felaket (medyan, log)')
ax.set_title('Bedel ve fayda: güvenlik arttıkça meşru istisnalar ne kadar kayboluyor?', loc='left'); ax.legend(frameon=False, loc='upper left')
fig.tight_layout(); fig.savefig('6_bedel_fayda.png', dpi=150); plt.close(fig)
print('\ngrafikler yazıldı')
