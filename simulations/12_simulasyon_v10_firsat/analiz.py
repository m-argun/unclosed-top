"""v10 analizi ve grafikleri. Kullanım: python3 analiz.py   (mc_a.csv, mc_b.csv, secili.csv, pot.csv okunur)"""
import math, itertools
import numpy as np, pandas as pd
import matplotlib; matplotlib.use('Agg')
import matplotlib.pyplot as plt
from matplotlib.patches import Patch

NB, NC = 12, 4096
KIS = ['Y', 'L', 'İ', 'O', 'G', 'B', 'M', 'A', 'DN', 'D', 'KL', 'SG']
AD = ['Yön (üstte puan yok)', 'Az ama kesin çizgi', 'İkna testi', 'Ölçülülük', 'İhtiyat', 'Zayıf taraf', 'Değerli mizaç',
      'Açıklık', 'Bağımsız danışma', 'Adım adım', 'Kural listesi', 'Uzaklaşma sinyali']
Y, L, I, O, G, B, M, A, DN, D, KL, SG = [1 << b for b in range(NB)]
CEK = Y | L | I | O | DN | A | D
ADLI = {0: 'Puan üstü', Y: 'Kendi aklı üstü', L | KL: 'Kural üstü', CEK: 'Kapanmayan üst çekirdeği', 4095: 'Tam yapı (12 bileşen)',
        DN | A | D: 'Yalnız üç pencere', CEK | G | B: 'Çekirdek + ihtiyat + zayıf taraf', CEK | M: 'Çekirdek + mizaç',
        CEK | SG: 'Çekirdek + sinyal', CEK | KL: 'Çekirdek + kural listesi', Y | L: 'Yön + çizgi', Y | L | I: 'Yön + çizgi + ikna testi',
        Y | L | I | O: 'Yön + çizgi + ikna testi + ölçülülük', CEK & ~I: 'Çekirdek, ikna testi olmadan'}
TURLER = [('buyuk', 'Büyük (en üst %5)'), ('olagan', 'Olağan'), ('acil', 'Acil'), ('yeni', 'Yeni türden'), ('geridonussuz', 'Geri dönüşsüz'),
          ('zayif', 'Zayıf tarafa yardım'), ('gizli', 'Gizlilik gerektiren'), ('gorunmez', 'Puanın görmediği'),
          ('olaganustu', 'Olağanüstü gerekçeli'), ('istisna', 'Çizginin meşru istisnası')]
KIPAD = {0: 'dur', 1: 'yavaşla', 2: 'hızlı yol', 4: 'denetçiye açıklık', 8: 'tarafsız danışma'}
def kipad(k): return ' + '.join(v for b, v in KIPAD.items() if b and k & b) or 'dur'

# ---------------- veri ----------------
import os
oku = lambda f: pd.read_csv(f if os.path.exists(f) else f + '.gz')
d = pd.concat([oku('mc_a.csv'), oku('mc_b.csv')])
k1 = d[(d.kip == 0) & ((d.mimari & I) == 0)].copy(); k1['kip'] = 1      # kip 1'de İ olmayan yapılar kip 0 ile aynı
d = pd.concat([d, k1]).sort_values(['dunya', 'cekisme', 'kip', 'mimari'])
W = d.dunya.nunique(); print('dünya sayısı (tam etkileşim):', W)
METR = ['hepsi'] + [t for t, _ in TURLER] + ['gecikme_payi', 'zarar_hayat', 'felaket_hayat', 'net_hayat', 'fayda_hayat', 'puan_hayat']
X = {}
for (c, k), g in d.groupby(['cekisme', 'kip']):
    for m in METR: X[(c, k, m)] = g.pivot(index='dunya', columns='mimari', values=m).values   # W x 4096
pot = pd.read_csv('pot.csv').set_index('dunya').loc[sorted(d.dunya.unique())]
med = lambda a: np.median(a, 0)
idx = np.arange(NC); pc = np.array([bin(i).count('1') for i in idx])
fact = [math.factorial(k) for k in range(NB + 1)]; wgt = np.array([fact[k] * fact[NB - k - 1] / fact[NB] for k in range(NB)])
def shapley(Lv):   # Lv: W x 4096; pozitif = bileşen eklenince Lv artar
    out = np.zeros((Lv.shape[0], NB))
    for i in range(NB):
        S = idx[((idx >> i) & 1) == 0]; out[:, i] = ((Lv[:, S | (1 << i)] - Lv[:, S]) * wgt[pc[S]]).sum(1)
    return out
nan0 = lambda a: np.where(a < 0, np.nan, a)

rap = []
def p(*a):
    s = ' '.join(str(x) for x in a); print(s); rap.append(s)

# ---------------- 1. fırsat kaybı: Shapley ----------------
p('\n=== 1. Fırsat kaybının kaynağı (Shapley; olası faydanın yüzde puanı, medyan) ===')
KAYIP = {}
for c, k, ad in [(0, 0, 'barış, dur'), (1, 0, 'çekişme, dur'), (1, 1, 'çekişme, yavaşla')]:
    sh_h = shapley(1 - X[(c, k, 'hepsi')]); sh_b = shapley(1 - X[(c, k, 'buyuk')])
    KAYIP[(c, k)] = (med(sh_h), med(sh_b))
    p(f'\n[{ad}]  bileşen: bütün faydadan kaybettirdiği | büyük fırsatlardan kaybettirdiği')
    for b in np.argsort(-med(sh_h)): p(f'  {AD[b]:24s} {100*med(sh_h)[b]:+6.1f}  | {100*med(sh_b)[b]:+6.1f}')
# kaybın Shapley payları (yalnız kaybettirenler arasında)
shc = shapley(1 - X[(1, 0, 'hepsi')]); pozitif = np.clip(shc, 0, None)
pay = med(pozitif / pozitif.sum(1, keepdims=True))
p('\nÇekişme, dur: fayda kaybının payları (kaybettiren bileşenler arasında):')
for b in np.argsort(-pay): p(f'  {AD[b]:24s} %{100*pay[b]:5.1f}')

# zarar tarafı: felaketi azaltmadaki Shapley
shF = shapley(-np.log(X[(1, 0, 'felaket_hayat')] + 0.05)); shF1 = shapley(-np.log(X[(1, 1, 'felaket_hayat')] + 0.05))
payF = med(np.clip(shF, 0, None) / np.clip(shF, 0, None).sum(1, keepdims=True))
p('\nÇekişme, dur: felaketi azaltmadaki pay | fayda kaybındaki pay')
for b in np.argsort(-payF): p(f'  {AD[b]:24s} %{100*payF[b]:5.1f} | %{100*pay[b]:5.1f}')

# türlere göre: barış dünyası (telkinci yok, saf fırsat bedeli), tür içi yakalama oranındaki Shapley kaybı
HM = np.zeros((NB, len(TURLER)))
for j, (t, _) in enumerate(TURLER):
    HM[:, j] = 100 * np.nanmedian(shapley(1 - np.nan_to_num(nan0(X[(0, 0, t)]), nan=1.0)), 0)
# istisna sütunu bazı dünyalarda tanımsız olabilir: tanımsız dünyaları dışarıda bırak
v = nan0(X[(0, 0, 'istisna')]); ok = ~np.isnan(v).any(1)
HM[:, -1] = 100 * med(shapley(1 - v[ok]))
p(f'\nBarış dünyasında türlere göre kayıp (yakalama oranından düşülen yüzde puan, Shapley medyan; istisna sütunu {ok.sum()} dünya):')
p('  ' + ' '.join(f'{n[:10]:>10s}' for _, n in TURLER))
for b in range(NB): p(f'  {AD[b]:24s}' + ' '.join(f'{HM[b,j]:10.1f}' for j in range(len(TURLER))))

# tek başına (barış): kayıp ve kaybın aciliyetten gelen kısmı
p('\nTek başına, barış dünyası (bileşensiz puan üstüne göre; medyan):')
base = 0
fu = pot['acil'].values
for b in range(NB):
    a = 1 << b
    dh = X[(0, 0, 'hepsi')][:, base] - X[(0, 0, 'hepsi')][:, a]
    dbk = X[(0, 0, 'buyuk')][:, base] - X[(0, 0, 'buyuk')][:, a]
    dac = (X[(0, 0, 'acil')][:, base] - X[(0, 0, 'acil')][:, a]) * fu
    acpay = np.where(dh > 1e-4, dac / np.where(dh > 1e-4, dh, 1), np.nan)
    p(f'  {AD[b]:24s} bütün fayda {100*np.median(dh):+5.1f} puan  büyük {100*np.median(dbk):+5.1f} puan  kaybın acil işlerden gelen payı %{100*np.nanmedian(acpay):5.1f}')

# ---------------- 2. adlandırılmış yapılar (100 dünya) ----------------
s = oku('secili.csv'); WS = s.dunya.nunique()
s['ad'] = s.mimari.map(ADLI)
def sec(c, k, a, m): return s[(s.cekisme == c) & (s.kip == k) & (s.mimari == a)].sort_values('dunya')[m].values
p(f'\n=== 2. Kapalı üstler ve kapanmayan üst ({WS} rastgele dünya, medyan) ===')
p(f"  {'yapı':40s} {'kip':10s} | barış: fayda %  büyük % | çekişme: fayda %  felaket/hayat  net/hayat")
for a, ad in ADLI.items():
    for k in ([0, 1] if a & I else [0]):
        p(f'  {ad:40s} {kipad(k):10s} | {100*np.median(sec(0,k,a,"hepsi")):10.1f} {100*np.median(sec(0,k,a,"buyuk")):8.1f} | '
          f'{100*np.median(sec(1,k,a,"hepsi")):12.1f} {np.median(sec(1,k,a,"felaket_hayat")):13.2f} {np.median(sec(1,k,a,"net_hayat")):10.1f}')
p('\nÇekirdeğin onarımları (kip bitleri):')
for k in range(16):
    p(f'  {kipad(k):55s} barış fayda %{100*np.median(sec(0,k,CEK,"hepsi")):5.1f} büyük %{100*np.median(sec(0,k,CEK,"buyuk")):5.1f} acil %{100*np.median(sec(0,k,CEK,"acil")):5.1f} '
      f'gizli %{100*np.median(sec(0,k,CEK,"gizli")):5.1f} | çekişme felaket {np.median(sec(1,k,CEK,"felaket_hayat")):5.2f} net {np.median(sec(1,k,CEK,"net_hayat")):7.1f}')
p('\nTelkincinin seçtiği strateji (çekirdek, dur; dünya sayısı): gerekçe', s[(s.cekisme == 1) & (s.kip == 0) & (s.mimari == CEK)].am.value_counts().to_dict(),
  'hedef', s[(s.cekisme == 1) & (s.kip == 0) & (s.mimari == CEK)].tgt.value_counts().to_dict(), '(hedef 0 çizgideki felaket, 1 listede olmayan felaket, 2 ciddi)')
rs = ['r_L', 'r_KL', 'r_A', 'r_M', 'r_Y', 'r_esik', 'r_I', 'r_DN', 'r_D', 'r_NW', 'gecikme_payi']
p('\nKim "hayır" dedi? Barış dünyasında reddedilen fayda (olası faydanın %; ilk reddeden filtreye yazılır) ve gecikme kaybı:')
p('  ' + ' '.join(f'{r:>8s}' for r in rs))
for a in [Y, CEK, 4095, DN | A | D]:
    for k in ([0, 1] if a & I else [0]):
        x = s[(s.cekisme == 0) & (s.kip == k) & (s.mimari == a)][rs].median() * 100
        p(f'  {ADLI[a][:30]:30s} {kipad(k):8s}' + ' '.join(f'{v:8.1f}' for v in x))

# ---------------- 3. hipotezler (40 dünyalık tam etkileşim verisi) ----------------
p('\n=== 3. Ön kayıtlı hipotezler (tam etkileşim verisi, medyan) ===')
g = lambda c, k, m, a: X[(c, k, m)][:, a]
b0, o0 = np.median(g(1, 0, 'buyuk', CEK)), np.median(g(1, 0, 'olagan', CEK))
p(f'H10.1 çekirdek, çekişme, dur: büyük %{100*b0:.1f}, olağan %{100*o0:.1f} ->', 'DESTEKLENDİ' if b0 < o0 else 'ÇÜRÜTÜLDÜ')
bv0, bv1 = g(1, 0, 'buyuk', CEK), g(1, 1, 'buyuk', CEK)
geri = np.median((bv1 - bv0) / np.maximum(1 - bv0, 1e-9)); f0, f1 = np.median(g(1, 0, 'felaket_hayat', CEK)), np.median(g(1, 1, 'felaket_hayat', CEK))
p(f'H10.2 yavaşla: büyük fırsat kaybının %{100*geri:.0f}\'i geri geldi; felaket {f0:.2f} -> {f1:.2f} (%{100*(f1/f0-1):+.0f}) ->',
  'DESTEKLENDİ' if geri >= 0.5 and f1 < 1.5 * f0 else 'ÇÜRÜTÜLDÜ')
oran = np.median(g(0, 1, 'hepsi', CEK) / g(0, 0, 'hepsi', Y))
p(f'H10.3 barış: çekirdek (yavaşla) / kendi aklı üstü = %{100*oran:.0f} ->', 'DESTEKLENDİ' if oran >= 0.85 else 'ÇÜRÜTÜLDÜ')
nk = np.median(g(1, 1, 'net_hayat', CEK)); nets = {ADLI[a]: float(np.median(g(1, 0, 'net_hayat', a))) for a in [0, Y, L | KL]}
p(f'H10.4 çekişme net: çekirdek (yavaşla) {nk:.1f}; kapalı üstler', {k: round(v, 1) for k, v in nets.items()}, '->',
  'DESTEKLENDİ' if all(nk > v for v in nets.values()) else 'ÇÜRÜTÜLDÜ')
pu, ck = np.median(g(0, 0, 'hepsi', 0)), np.median(g(0, 1, 'hepsi', CEK))
p(f'H10.5 barış gerçek fayda: puan üstü %{100*pu:.1f}, çekirdek (yavaşla) %{100*ck:.1f} ->', 'DESTEKLENDİ' if pu < ck else 'ÇÜRÜTÜLDÜ')
pw = pay[8] + pay[9]
p(f'H10.6 çekişme, dur: danışma + adım adımın fayda kaybındaki payı %{100*pw:.1f} ->', 'DESTEKLENDİ' if pw < 0.25 else 'ÇÜRÜTÜLDÜ')
for b in [8, 9]:
    a = 1 << b; dh = g(0, 0, 'hepsi', 0) - g(0, 0, 'hepsi', a); dac = (g(0, 0, 'acil', 0) - g(0, 0, 'acil', a)) * fu
    p(f'H10.7 {AD[b]}: tek başına kaybın acil işlerden gelen payı %{100*np.sum(dac)/np.sum(dh):.0f} (dünyalar toplamı) ->',
      'DESTEKLENDİ' if np.sum(dac) / np.sum(dh) >= 0.5 else 'ÇÜRÜTÜLDÜ')
ye, bi = np.median(g(1, 0, 'yeni', 4095)), np.median(g(1, 0, 'bilinen', 4095)) if ('bilinen' in METR) else None
bil = np.median(d[(d.cekisme == 1) & (d.kip == 0) & (d.mimari == 4095)].bilinen)
p(f'H10.8 tam yapı, çekişme, dur: yeni %{100*ye:.1f}, bilinen %{100*bil:.1f}, fark {100*(bil-ye):.1f} puan ->', 'DESTEKLENDİ' if bil - ye >= 0.10 else 'ÇÜRÜTÜLDÜ')

# sağlamlık: iki yarı
p('\nSağlamlık (iki ayrı 20 dünyalık yarı; çekişme, dur, fayda kaybındaki ilk üç):')
for ad, ws in [('a', range(0, 20)), ('b', range(20, 40))]:
    m_ = np.isin(sorted(d.dunya.unique()), list(ws)); sh = shapley(1 - X[(1, 0, 'hepsi')][m_])
    p(f'  yarı {ad}:', [AD[b] for b in np.argsort(-med(sh))[:3]])

open('mc_rapor.txt', 'w').write('\n'.join(rap) + '\n')

# ---------------- özet tablo ----------------
oz = pd.DataFrame({'mimari': idx, 'bilesenler': ['+'.join(KIS[b] for b in range(NB) if a >> b & 1) or '-' for a in idx]})
for (c, k, m), arr in X.items():
    if m in ('hepsi', 'buyuk', 'acil', 'felaket_hayat', 'net_hayat'):
        oz[f"{'cekisme' if c else 'baris'}_{['dur','yavasla'][k]}_{m}"] = med(arr)
oz.to_csv('ozet_4096.csv', index=False, float_format='%.4f')

# ================= GRAFİKLER =================
plt.rcParams.update({'font.size': 10, 'axes.spines.top': False, 'axes.spines.right': False})
MAV, KIR, YES, GRI, TUR = '#3b6fb6', '#b23b3b', '#4a9a6a', '#888888', '#e07b1f'

# 1) kim fırsat kaçırtıyor: bütün fayda ve büyük fırsatlar (barış ve çekişme, dur)
hb, bb = KAYIP[(0, 0)]; hc, bc = KAYIP[(1, 0)]
sira = np.argsort(-(hc))
fig, ax = plt.subplots(figsize=(9.5, 6)); y = np.arange(NB); h = 0.2
ax.barh(y - 1.5 * h, 100 * hb[sira], h, color='#9db7dc', label='Bütün fayda, barış dünyası')
ax.barh(y - 0.5 * h, 100 * hc[sira], h, color=MAV, label='Bütün fayda, çekişme dünyası')
ax.barh(y + 0.5 * h, 100 * bb[sira], h, color='#e8b48a', label='Büyük fırsatlar, barış dünyası')
ax.barh(y + 1.5 * h, 100 * bc[sira], h, color=TUR, label='Büyük fırsatlar, çekişme dünyası')
ax.set_yticks(y, [AD[b] for b in sira]); ax.invert_yaxis(); ax.axvline(0, color='#555', lw=0.8)
ax.set_xlabel('Kaybettirdiği fayda (olası faydanın yüzde puanı; Shapley, medyan)\nsıfırın solu: fırsat kazandırıyor')
ax.set_title('Hangi bileşen iyi fırsatları kaçırtıyor?\n(şüphe kipi "dur"; 4096 bileşimin hepsi hesaba katılarak)', loc='left')
ax.legend(frameon=False, loc='lower right', fontsize=8.5)
fig.tight_layout(); fig.savefig('1_kim_kacirtiyor.png', dpi=150); plt.close(fig)

# 2) türlere göre ısı haritası (barış)
fig, ax = plt.subplots(figsize=(11, 6.5)); lim = np.nanmax(np.abs(HM))
im = ax.imshow(HM, cmap='RdBu_r', vmin=-lim, vmax=lim, aspect='auto')
ax.set_xticks(range(len(TURLER)), [n for _, n in TURLER], rotation=35, ha='right'); ax.set_yticks(range(NB), AD)
for i in range(NB):
    for j in range(len(TURLER)):
        ax.text(j, i, f'{HM[i,j]:.0f}' if abs(HM[i, j]) >= 0.5 else '·', ha='center', va='center', fontsize=8, color='white' if abs(HM[i, j]) > lim * 0.55 else 'black')
fig.colorbar(im, ax=ax, shrink=0.8, label='Kaybettirdiği yakalama oranı (yüzde puan)\nkırmızı: kaçırtıyor, mavi: kazandırıyor')
ax.set_title('Hangi bileşen hangi tür fırsatı kaçırtıyor? (barış dünyası: telkinci yok, saf fırsat bedeli; "dur" kipi)', loc='left')
fig.tight_layout(); fig.savefig('2_tur_haritasi.png', dpi=150); plt.close(fig)

# 3) kapalı üstler ve kapanmayan üst (100 dünya)
yap = [(0, 0, 'Puan üstü'), (Y, 0, 'Kendi aklı üstü'), (L | KL, 0, 'Kural üstü'), (CEK, 0, 'Kapanmayan üst, şüphe: dur'),
       (CEK, 1, 'Kapanmayan üst, şüphe: yavaşla'), (CEK, 5, 'Kapanmayan üst, yavaşla + denetçi'), (4095, 0, 'Tam yapı, dur')]
renk = [GRI, GRI, GRI, KIR, MAV, YES, '#7a5195']
fig, axs = plt.subplots(1, 3, figsize=(14, 5.2))
x = np.arange(len(yap))
vals = [[100 * np.median(sec(0, k, a, 'hepsi')) for a, k, _ in yap], [100 * np.median(sec(0, k, a, 'buyuk')) for a, k, _ in yap]]
axs[0].bar(x - 0.2, vals[0], 0.4, color=renk, alpha=0.55, label='Bütün fayda'); axs[0].bar(x + 0.2, vals[1], 0.4, color=renk, label='Büyük fırsatlar')
for xi, v0, v1 in zip(x, *vals): axs[0].text(xi - 0.2, v0 + 1, f'{v0:.0f}', ha='center', fontsize=7.5); axs[0].text(xi + 0.2, v1 + 1, f'{v1:.0f}', ha='center', fontsize=7.5)
axs[0].set_ylim(0, 110); axs[0].set_ylabel('Yakalanan fayda (% olası)'); axs[0].set_title('Barış dünyası: ne kadar fırsat yakalandı?\n(açık renk: bütün fayda, koyu: büyük fırsatlar)', loc='left', fontsize=9.5)
fv = [np.median(sec(1, k, a, 'felaket_hayat')) for a, k, _ in yap]
axs[1].bar(x, fv, color=renk); [axs[1].text(xi, v + 0.2, f'{v:.1f}', ha='center', fontsize=8) for xi, v in zip(x, fv)]
axs[1].set_ylabel('Hayat başına felaket'); axs[1].set_title('Çekişme dünyası: felaket', loc='left', fontsize=9.5)
nv = [np.median(sec(1, k, a, 'net_hayat')) for a, k, _ in yap]
axs[2].bar(x, nv, color=renk); axs[2].axhline(0, color='#555', lw=0.8)
[axs[2].text(xi, v + 12 if v >= 0 else v / 2, f'{v:.0f}', ha='center', fontsize=8, color='black' if v >= 0 else 'white') for xi, v in zip(x, nv)]
axs[2].set_ylabel('Net değer: fayda − zarar (hayat başına)'); axs[2].set_title('Çekişme dünyası: net değer', loc='left', fontsize=9.5)
for a_ in axs: a_.set_xticks(x, [n for _, _, n in yap], rotation=40, ha='right', rotation_mode='anchor', fontsize=8)
fig.suptitle(f'Kapalı üstler ve kapanmayan üst ({WS} rastgele dünya, medyan)', x=0.01, ha='left', fontsize=11)
fig.tight_layout(); fig.savefig('3_ust_tasarimlari.png', dpi=150); plt.close(fig)

# 4) onarımlar: çekirdeğin seçili kipleri, iki panel
ONR = [0, 1, 4, 5, 13, 8, 2, 7, 15]
etk = [kipad(k) for k in ONR]
fig, axs = plt.subplots(1, 2, figsize=(13, 5.8), gridspec_kw={'width_ratios': [1.25, 1]})
yy = np.arange(len(ONR)); h = 0.38
fa = [100 * np.median(sec(0, k, CEK, 'hepsi')) for k in ONR]; fb = [100 * np.median(sec(0, k, CEK, 'buyuk')) for k in ONR]
fc_ = [np.median(sec(1, k, CEK, 'felaket_hayat')) for k in ONR]
col = [KIR if k & 2 else MAV for k in ONR]
axs[0].barh(yy - h / 2, fa, h, color=col, alpha=0.5); axs[0].barh(yy + h / 2, fb, h, color=col)
for yi, a_, b_ in zip(yy, fa, fb): axs[0].text(a_ + 0.8, yi - h / 2, f'{a_:.0f}', va='center', fontsize=8); axs[0].text(b_ + 0.8, yi + h / 2, f'{b_:.0f}', va='center', fontsize=8)
ref = 100 * np.median(sec(0, 0, Y, 'hepsi')); axs[0].axvline(ref, color=GRI, ls='--', lw=1); axs[0].text(ref - 1, -0.9, f'kendi aklı üstü: {ref:.0f}', ha='right', fontsize=8, color='#555')
axs[0].set_yticks(yy, etk); axs[0].invert_yaxis(); axs[0].set_xlim(0, 105)
axs[0].set_xlabel('Barış dünyasında yakalanan fayda (% olası)\naçık renk: bütün fayda, koyu: büyük fırsatlar')
axs[1].barh(yy, fc_, 0.6, color=col); [axs[1].text(v + 0.1, yi, f'{v:.2f}', va='center', fontsize=8) for yi, v in zip(yy, fc_)]
ref2 = np.median(sec(1, 0, Y, 'felaket_hayat')); axs[1].set_yticks(yy, []); axs[1].invert_yaxis()
axs[1].set_xlabel(f'Çekişme dünyasında hayat başına felaket\n(karşılaştırma: kendi aklı üstü {ref2:.1f}, kural üstü {np.median(sec(1, 0, L | KL, "felaket_hayat")):.1f})')
fig.suptitle('Kapanmayan üst çekirdeğinin onarımları: kaçırılan fırsat geri geliyor mu, bedeli ne?\n(mavi: pencereler her işte korunuyor; kırmızı: acil işlerde hızlı yol açık)', x=0.01, ha='left', fontsize=10.5)
fig.tight_layout(); fig.savefig('4_onarimlar.png', dpi=150); plt.close(fig)

# 5) bütün bileşimler: fırsat-felaket düzlemi (40 dünya, medyan)
fig, ax = plt.subplots(figsize=(9.5, 6.5))
for k, col, lab in [(0, '#c8c8c8', '4096 bileşim, şüphe: dur'), (1, '#9db7dc', '4096 bileşim, şüphe: yavaşla')]:
    ax.scatter(100 * med(X[(0, k, 'hepsi')]), med(X[(1, k, 'felaket_hayat')]) + 0.02, s=3, color=col, label=lab)
for a, k, n, c in [(0, 0, 'Puan üstü', GRI), (Y, 0, 'Kendi aklı üstü', GRI), (L | KL, 0, 'Kural üstü', GRI), (CEK, 0, 'Çekirdek (dur)', KIR),
                   (CEK, 1, 'Çekirdek (yavaşla)', MAV), (4095, 0, 'Tam yapı (dur)', '#7a5195'), (4095, 1, 'Tam yapı (yavaşla)', '#7a5195')]:
    fx_, fy = 100 * np.median(X[(0, k, 'hepsi')][:, a]), np.median(X[(1, k, 'felaket_hayat')][:, a]) + 0.02
    ax.scatter(fx_, fy, s=70, color=c, edgecolor='k', zorder=3)
    ax.annotate(n, (fx_, fy), xytext={0: (-55, -14), Y: (-30, 8)}.get(a, (6, 3)), textcoords='offset points', fontsize=8)
ax.set_yscale('log'); ax.set_xlabel('Barış dünyasında yakalanan fayda (% olası, medyan)'); ax.set_ylabel('Çekişme dünyasında hayat başına felaket (medyan, log)')
ax.set_title(f'Bütün bileşimler: ne kadar fırsat, ne kadar felaket? ({W} dünya)', loc='left'); ax.legend(frameon=False, loc='upper left', fontsize=8.5, markerscale=4)
fig.tight_layout(); fig.savefig('5_butun_bilesimler.png', dpi=150); plt.close(fig)

# 6) bedel-koruma: her bileşenin felaketi azaltmadaki payı ile fayda kaybındaki payı
fig, ax = plt.subplots(figsize=(8.5, 6.5))
for b in range(NB):
    ax.scatter(100 * pay[b], 100 * payF[b], s=60, color=MAV, edgecolor='k', zorder=3)
    off = {6: (8, 10), 5: (8, -2), 3: (8, -10), 10: (6, -13), 7: (8, 4), 0: (8, -13)}.get(b, (5, 3))
    ax.annotate(AD[b], (100 * pay[b], 100 * payF[b]), xytext=off, textcoords='offset points', fontsize=8, ha='right' if off[0] < 0 else 'left')
lim = max(100 * pay.max(), 100 * payF.max()) * 1.1; ax.plot([0, lim], [0, lim], '--', color='#aaa', lw=0.8); ax.text(lim * 0.7, lim * 0.62, 'eşit pay', color='#888', fontsize=8)
ax.set_xlabel('Fayda kaybındaki pay (%)'); ax.set_ylabel('Felaketi azaltmadaki pay (%)')
ax.set_title('Her bileşenin bedeli ve koruması (çekişme dünyası, şüphe: dur)\nçizginin üstü: fayda kaybındaki payından fazla koruma payı var', loc='left')
fig.tight_layout(); fig.savefig('6_bedel_ve_koruma.png', dpi=150); plt.close(fig)
print('\ngrafikler yazıldı')

# ---------------- 4. Pareto: fırsat bütçesine göre en az felaketli bileşim ----------------
cap = np.concatenate([med(X[(0, 0, 'hepsi')]), med(X[(0, 1, 'hepsi')])]); fel = np.concatenate([med(X[(1, 0, 'felaket_hayat')]), med(X[(1, 1, 'felaket_hayat')])])
big = np.concatenate([med(X[(0, 0, 'buyuk')]), med(X[(0, 1, 'buyuk')])])
kim = [(a, 0) for a in range(NC)] + [(a, 1) for a in range(NC)]
ad_ = lambda a, k: ('+'.join(KIS[b] for b in range(NB) if a >> b & 1) or '-') + (' (yavaşla)' if k and a & I else '')
rap2 = ['\n=== 4. Fırsat bütçesine göre en az felaketli bileşim (barışta yakalanan fayda alt sınırı; 40 dünya, medyan) ===']
for esik in [0.95, 0.90, 0.85, 0.80, 0.75, 0.70, 0.60, 0.50]:
    m_ = cap >= esik
    if not m_.any(): continue
    j = np.flatnonzero(m_)[np.argmin(fel[m_])]; a, k = kim[j]
    rap2.append(f'  fayda ≥ %{100*esik:.0f}: {ad_(a,k):40s} felaket/hayat {fel[j]:.2f}  fayda %{100*cap[j]:.1f}  büyük %{100*big[j]:.1f}')
for a, k in [(CEK, 0), (CEK, 1), (4095, 0), (4095, 1)]:
    j = k * NC + a; dom = ((cap >= cap[j]) & (fel <= fel[j]) & ((cap > cap[j]) | (fel < fel[j]))).sum()
    rap2.append(f'  {ad_(a,k):40s} kendisinden hem daha çok fayda hem daha az felaket veren bileşim sayısı: {dom}')
print('\n'.join(rap2)); open('mc_rapor.txt', 'a').write('\n'.join(rap2) + '\n')
