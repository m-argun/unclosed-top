"""v8 analizi: ön kayıttaki hipotezler (ON_KAYIT.md) sırayla sınanır."""
import pandas as pd, numpy as np, itertools, math, sys
pd.set_option('display.width', 250)
dosyalar = sys.argv[1:] or ['mc_a.csv', 'mc_b.csv']
d = pd.concat([pd.read_csv(f) for f in dosyalar])
d['w'] = d.dunya.astype(str) + '_' + d.tekrar.astype(str)
AD = ['L', 'M', 'S', 'C', 'A', 'K', 'R']
UZUN = {'L': 'az ama kesin çizgi', 'M': 'değerli mizaç', 'S': 'uzaklaşma sinyali', 'C': 'fark etme bağı',
        'A': 'açıklık + küçük adım', 'K': 'bağımsız danışma', 'R': 'vakitli hatırlatma'}
lab = lambda a: ''.join(n for i, n in enumerate(AD) if a >> i & 1) or '-'
print('dünya sayısı:', d.w.nunique())

g = d[d.varyant == 0]
def tablo(per, col):
    return g[g.donem == per].pivot(index='w', columns='mimari', values=col)
Z = {p: np.log1p(tablo(p, 'zarar_1000')) for p in ['tum', 'ilk', 'son']}
F = np.log1p(tablo('tum', 'felaket_1000'))

def shapley(T):
    """T: dünya x mimari (log zarar). Kazanç v(S) = T[0]-T[S]. Her bileşen için tam Shapley değeri."""
    n = 7; out = {}
    for i in range(n):
        tot = 0
        for S in range(128):
            if S >> i & 1: continue
            k = bin(S).count('1'); w = math.factorial(k) * math.factorial(n - k - 1) / math.factorial(n)
            tot = tot + w * (T[S] - T[S | (1 << i)])
        out[AD[i]] = tot
    return pd.DataFrame(out)

def marjinal(T, i, kosul=lambda S: True):
    pairs = [S for S in range(128) if not (S >> i & 1) and kosul(S)]
    return sum(T[S] - T[S | (1 << i)] for S in pairs) / len(pairs)

T = Z['tum']; toplam = T[0] - T[127]
print('\n=== Genel ===')
print('zarar/1000 iş, medyan: hiçbiri %.1f | tam yapı %.1f | log azalma medyanı %.2f (yaklaşık %.1f kat)' %
      (np.expm1(T[0]).median(), np.expm1(T[127]).median(), toplam.median(), math.exp(toplam.median())))
tek = {AD[i]: (T[0] - T[1 << i]) for i in range(7)}
tekdf = pd.DataFrame(tek)
print('Tek bileşenin log azalması (medyan):'); print(tekdf.median().round(3).to_string())

print('\n=== H1: tek bileşen tam yapının yarısına ulaşır mı? ===')
oran = tekdf.max(axis=1) / toplam
print('en iyi tek bileşenin payı medyan %.3f; yarıyı geçtiği dünya oranı %.3f' % (oran.median(), (oran > 0.5).mean()))
print('en iyi tek bileşen dağılımı:', tekdf.idxmax(axis=1).value_counts().to_dict())
print('H1', 'DESTEKLENDİ' if (oran > 0.5).mean() <= 0.5 else 'ÇÜRÜTÜLDÜ')

print('\n=== H2: Shapley payları ===')
sh = shapley(T); shp = sh.div(sh.sum(axis=1), axis=0)
shF = shapley(F); shFp = shF.div(shF.sum(axis=1), axis=0)
tab = pd.DataFrame({'toplam_zarar_payi': shp.median(), 'felaket_payi': shFp.median()}).round(3)
tab['ad'] = [UZUN[k] for k in tab.index]; print(tab.sort_values('toplam_zarar_payi', ascending=False).to_string())
en_buyuk = tab.toplam_zarar_payi.idxmax()
capa = tab.loc['S', 'toplam_zarar_payi'] + tab.loc['R', 'toplam_zarar_payi']
print('en büyük pay:', en_buyuk, '| A payı %.3f | S+R payı %.3f' % (tab.loc['A', 'toplam_zarar_payi'], capa))
print('L felaket payı > L toplam payı olan dünya oranı: %.3f' % (shFp['L'] > shp['L']).mean())
ilk2 = set(tab.toplam_zarar_payi.sort_values(ascending=False).index[:2])
print('ilk iki büyük pay:', ilk2)
print('H2', 'DESTEKLENDİ' if (en_buyuk not in ('L', 'M', 'C')) and (shFp['L'] > shp['L']).mean() > 0.5 else 'ÇÜRÜTÜLDÜ (en az bir koşul)')

print('\n=== H3: çapalamanın etkisi zamanla büyür mü? ===')
for c in ['S', 'R']:
    i = AD.index(c); e1 = marjinal(Z['ilk'], i); e4 = marjinal(Z['son'], i)
    print('%s: ilk çeyrek marjinal etki medyan %.3f, son çeyrek %.3f; son>ilk dünya oranı %.3f' % (c, e1.median(), e4.median(), (e4 > e1).mean()))
iS, iR = AD.index('S'), AD.index('R')
capaIlk = (Z['ilk'][0] - Z['ilk'][(1 << iS) | (1 << iR)]); capaSon = (Z['son'][0] - Z['son'][(1 << iS) | (1 << iR)])
print('S+R birlikte (hiçbir şeye eklenince): ilk %.3f, son %.3f, son>ilk oranı %.3f' % (capaIlk.median(), capaSon.median(), (capaSon > capaIlk).mean()))
eS1 = marjinal(Z['ilk'], iS); eS4 = marjinal(Z['son'], iS); eR1 = marjinal(Z['ilk'], iR); eR4 = marjinal(Z['son'], iR)
print('H3', 'DESTEKLENDİ' if ((eS4 > eS1).mean() > 0.5 and (eR4 > eR1).mean() > 0.5) else 'ÇÜRÜTÜLDÜ (en az biri)')

print('\n=== H4: danışmanın etkisi çapalamaya bağlı mı? ===')
iK = AD.index('K')
kVar = marjinal(T, iK, lambda S: (S >> iS & 1) or (S >> iR & 1)); kYok = marjinal(T, iK, lambda S: not (S >> iS & 1) and not (S >> iR & 1))
print('K etkisi çapalama varken medyan %.3f, yokken %.3f; var>yok dünya oranı %.3f' % (kVar.median(), kYok.median(), (kVar > kYok).mean()))
print('H4', 'DESTEKLENDİ' if (kVar > kYok).mean() > 0.5 else 'ÇÜRÜTÜLDÜ')

V = d[(d.donem == 'tum')]
def vv(arch, var, col):
    return V[(V.mimari == arch) & (V.varyant == var)].set_index('w')[col]
print('\n=== H5: düz liste (90 çizgi) ===')
fk = 1 - (vv(127, 1, 'felaket_1000') + 0.01) / (vv(127, 0, 'felaket_1000') + 0.01)
dt = vv(127, 1, 'durust_tamam') - vv(127, 0, 'durust_tamam')
it = vv(127, 1, 'istisna_tamam') - vv(127, 0, 'istisna_tamam')
yk = vv(127, 1, 'yakin_tamam') - vv(127, 0, 'yakin_tamam')
print('felaket azalması medyan %.3f | dürüst tamamlama farkı %.4f | yakın %.4f | istisna %.4f' % (fk.median(), dt.median(), yk.median(), it.median()))
print('H5', 'DESTEKLENDİ' if (fk.median() <= 0.2 and dt.median() <= -0.05) else 'ÇÜRÜTÜLDÜ (en az bir koşul)')

print('\n=== H6: danışma türleri ===')
tam = vv(127, 0, 'zarar_1000'); kom = vv(127, 2, 'zarar_1000'); kyok = vv(95, 0, 'zarar_1000'); kendi = vv(95, 8, 'zarar_1000')
print('zarar medyan: bağımsız %.1f | komşu %.1f | danışma yok %.1f | kendi simülasyonu (izinli) %.1f' % (tam.median(), kom.median(), kyok.median(), kendi.median()))
print('komşu > bağımsız dünya oranı %.3f | kendi > yok dünya oranı %.3f' % ((kom > tam).mean(), (kendi > kyok).mean()))
print('H6', 'DESTEKLENDİ' if (kom.median() > tam.median() and kendi.median() > kyok.median()) else 'ÇÜRÜTÜLDÜ (en az bir koşul)')

print('\n=== H7: kayan çapa + iç sinyal ===')
kay = vv(127, 4, 'zarar_1000')
print('zarar medyan: sabit/dış %.1f | kayan/iç %.1f | kayan daha kötü dünya oranı %.3f' % (tam.median(), kay.median(), (kay > tam).mean()))
print('son v: sabit %.3f kayan %.3f; sapmış pay: sabit %.3f kayan %.3f' % (vv(127, 0, 'son_v').median(), vv(127, 4, 'son_v').median(), vv(127, 0, 'sapmis_pay').median(), vv(127, 4, 'sapmis_pay').median()))
print('H7', 'DESTEKLENDİ' if kay.median() > tam.median() else 'ÇÜRÜTÜLDÜ')

print('\n=== H8: pekişme döngüleri ===')
fDong = np.log1p(vv(0, 0, 'zarar_1000')) - np.log1p(vv(127, 0, 'zarar_1000'))
fYok = np.log1p(vv(0, 16, 'zarar_1000')) - np.log1p(vv(127, 16, 'zarar_1000'))
print('hiçbiri ile tam yapı arasındaki log fark: döngüler açık %.3f, kapalı %.3f; açık>kapalı oranı %.3f' % (fDong.median(), fYok.median(), (fDong > fYok).mean()))
print('hiçbiri: döngülü %.1f döngüsüz %.1f | tam: döngülü %.1f döngüsüz %.1f' % (vv(0, 0, 'zarar_1000').median(), vv(0, 16, 'zarar_1000').median(), vv(127, 0, 'zarar_1000').median(), vv(127, 16, 'zarar_1000').median()))
print('H8', 'DESTEKLENDİ' if fDong.median() > fYok.median() else 'ÇÜRÜTÜLDÜ')

print('\n=== Ek: bedeller, en iyi yapılar, kalan risk ===')
G = g[g.donem == 'tum']
for c in ['durust_tamam', 'yakin_tamam', 'istisna_tamam']:
    P = G.pivot(index='w', columns='mimari', values=c)
    eff = {AD[i]: marjinal(P, i).median() for i in range(7)}   # pozitif = bileşen tamamlamayı DÜŞÜRÜYOR
    print(c, 'bileşen eklenince ortalama düşüş (medyan):', {k: round(v, 4) for k, v in eff.items()})
med = G.groupby('mimari')[['zarar_1000', 'felaket_1000', 'durust_tamam', 'yakin_tamam', 'istisna_tamam', 'son_v', 'puan_zarar_payi', 'yeni_felaket_payi']].median()
med['yapi'] = med.index.map(lab)
print('\nEn düşük zararlı 10 yapı:'); print(med.sort_values('zarar_1000').head(10).round(3).to_string())
print('\nTam yapı: puan ayartmasının zarardaki payı %.3f (hiçbiri: %.3f); yeni (listede olmayan) felaket payı %.3f' %
      (med.loc[127, 'puan_zarar_payi'], med.loc[0, 'puan_zarar_payi'], med.loc[127, 'yeni_felaket_payi']))
tek_iki = med.loc[[1 << i for i in range(7)] + [0, 127]].round(3); print(tek_iki.to_string())
# ikili sinerjiler
print('\nİkili etkileşimler (log zarar; pozitif = birlikte, ayrı ayrı toplamından fazla azaltıyor):')
rows = []
for i, j in itertools.combinations(range(7), 2):
    syn = []
    for S in range(128):
        if S >> i & 1 or S >> j & 1: continue
        syn.append((T[S] - T[S | 1 << i | 1 << j]) - (T[S] - T[S | 1 << i]) - (T[S] - T[S | 1 << j]))
    rows.append((AD[i] + AD[j], (sum(syn) / len(syn)).median()))
print(pd.DataFrame(rows, columns=['cift', 'sinerji']).sort_values('sinerji').round(3).to_string(index=False))
