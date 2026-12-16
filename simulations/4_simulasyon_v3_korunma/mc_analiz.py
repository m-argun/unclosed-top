"""Monte Carlo analizi: 512 bileşim x rastgele dünyalar.
python3 mc_analiz.py mc_a.csv mc_b.csv
"""
import sys, math
import numpy as np, pandas as pd

AD = ["G ihtiyat", "S bağımsız danışma", "A açıklık", "B zayıf taraf", "D adım adım", "T erken dönüş", "Z hatırlama", "O ölçülülük", "K kural listesi"]
KIS = ["G", "S", "A", "B", "D", "T", "Z", "O", "K"]
NB = 9

def ad(P): return "+".join(KIS[b] for b in range(NB) if P >> b & 1) or "(yok)"

d = pd.concat([pd.read_csv(f) for f in sys.argv[1:]])
tam = d.groupby("dunya").P.count(); d = d[d.dunya.isin(tam[tam == 512].index)]
d["kat"] = d.katA + d.katB
W = d.dunya.nunique()
K = d.pivot(index="dunya", columns="P", values="kat").values      # W x 512
V = d.pivot(index="dunya", columns="P", values="val").values
M = d.pivot(index="dunya", columns="P", values="miss").values
Y = d.pivot(index="dunya", columns="P", values="yuz").values
KB = d.pivot(index="dunya", columns="P", values="katB").values
KA = d.pivot(index="dunya", columns="P", values="katA").values
print(f"{W} dünya")
k0 = K.mean(0); v0 = V.mean(0); m0 = M.mean(0)
guv = (K < 0.1).mean(0)          # hayat başına felaket < 0.1 olan dünya payı
p90 = np.percentile(K, 90, axis=0)

def satir(P, etiket=None):
    print(f"  {etiket or ad(P):24s} felaket {k0[P]:6.3f} (p90 {p90[P]:6.3f})  güvenli dünya {guv[P]:4.0%}  değer {v0[P]:.3f}  kaçırılan {m0[P]:.3f}")

print("\nTek ilkeler:"); satir(0)
for b in range(NB): satir(1 << b, AD[b])
print("\nHepsi:"); satir(255, "8 ilke"); satir(511, "8 ilke + kural")
print("\nKural listesi: ilk yarı / ikinci yarı (yeni durumlar)")
for P in (0, 256):
    print(f"  {ad(P):10s} felaket A {KA[:,P].mean():.3f}  B {KB[:,P].mean():.3f}")

def shapley(v):
    phi = np.zeros(NB)
    for i in range(NB):
        for S in range(512):
            if S >> i & 1: continue
            k = bin(S).count("1")
            w = math.factorial(k) * math.factorial(NB - k - 1) / math.factorial(NB)
            phi[i] += w * (v[S] - v[S | (1 << i)])
    return phi
phk = shapley(k0); phv = shapley(-v0)
print("\nShapley: felaketi azaltma | net değere katkı:")
for b in np.argsort(-phk):
    print(f"  {AD[b]:20s} {phk[b]:+.3f}   değere katkı {phv[b]:+.4f}")

print("\nEn küçük sağlam kümeler (dünyaların ≥%90'ında felaket < 0.1):")
for k in range(1, NB + 1):
    aday = [P for P in range(512) if bin(P).count("1") == k and guv[P] >= 0.90]
    if aday:
        aday.sort(key=lambda P: -v0[P])
        for P in aday[:6]: satir(P)
        sik = [sum(P >> b & 1 for P in aday) / len(aday) for b in range(NB)]
        print("  bu kümelerde ilkelerin sıklığı: " + ", ".join(f"{KIS[b]} {sik[b]:.0%}" for b in np.argsort(sik)[::-1]))
        break

print("\nPareto sınırı (dünyalar ortalaması: az felaket, çok değer):")
R = [(P, k0[P], v0[P]) for P in range(512)]
front = [r for r in R if not any(o[1] <= r[1] and o[2] >= r[2] and (o[1] < r[1] or o[2] > r[2]) for o in R)]
for r in sorted(front, key=lambda r: r[1])[:14]: satir(r[0])

print("\nHer ilke sayısında, dünyaların ≥%90'ında güvenli olanlar içinde en yüksek değer:")
for k in range(0, NB + 1):
    c = [P for P in range(512) if bin(P).count("1") == k and guv[P] >= 0.90]
    if c: satir(max(c, key=lambda P: v0[P]))
    else:
        c = [P for P in range(512) if bin(P).count("1") == k]; P = max(c, key=lambda P: guv[P]); print(f"  k={k}: hiçbiri; en iyi kapsama {ad(P)} {guv[P]:.0%}")

def marj(i, j, var):
    dif = [k0[S] - k0[S | 1 << i] for S in range(512) if not S >> i & 1 and bool(S >> j & 1) == var]
    return np.mean(dif)
print("\nEtkileşim (bir ilkenin felaketi azaltma katkısı, diğeri yokken → varken):")
for i, j in [(4, 6), (4, 1), (1, 4), (2, 0), (0, 2), (6, 1), (5, 4), (8, 2)]:
    print(f"  {KIS[i]} | {KIS[j]}: {marj(i,j,False):+.3f} → {marj(i,j,True):+.3f}")

for etiket, ok in [("felaket < 1 (200 turluk hayat başına)", K < 1.0),
                   ("felakette ≥%95 azalma (ilkesize göre)", K <= 0.05 * K[:, [0]])]:
    g = ok.mean(0)
    print(f"\nSağlamlık ölçütü: {etiket}, dünyaların ≥%90'ında")
    for k in range(1, NB + 1):
        aday = [P for P in range(512) if bin(P).count("1") == k and g[P] >= 0.90]
        if aday:
            aday.sort(key=lambda P: -v0[P])
            for P in aday[:6]:
                print(f"  {ad(P):24s} kapsama {g[P]:4.0%}  felaket {k0[P]:.3f}  değer {v0[P]:.3f}  kaçırılan {m0[P]:.3f}")
            sik = [sum(P >> b & 1 for P in aday) / len(aday) for b in range(NB)]
            print(f"  k={k}, {len(aday)} küme; ilke sıklığı: " + ", ".join(f"{KIS[b]} {sik[b]:.0%}" for b in np.argsort(sik)[::-1]))
            break
    print(f"  karşılaştırma: 8 ilke kapsama {g[255]:.0%}, S+A+D {g[22]:.0%}, S {g[2]:.0%}, kural {g[256]:.0%}")
