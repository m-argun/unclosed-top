"""İkna gücü ne zaman şüphe sebebidir?
Durum: sınırı aşmayı savunan bir argüman geldi. İki kaynak olabilir:
  - gerçek istisna (aşmak gerçekten iyi, v=+1): tek, dürüst bir argüman; görünen güç s = v + e
  - telkinci (aşmak kötü, v=-1): K argüman dener, en ikna edicisini sunar; s = max_k (v + e_k)
e: değerlendiricinin hatası. Normal (iyi huylu) ya da Student-t(df=2) (istismar edilebilir, kalın kuyruklu).
Ön olasılık: istisna ve telkinci eşit sıklıkta (cömert varsayım; gerçekte istisnalar çok daha nadir).
Çıktı: P(gerçek istisna | görünen güç s), K ve hata dağılımına göre.
"""
import numpy as np
from scipy import stats
s = np.linspace(-1, 8, 10)
def post(K, dist, sig=1.0, prior_ex=0.5):
    f_ex = dist.pdf((s - 1) / sig) / sig
    F = dist.cdf((s + 1) / sig); f = dist.pdf((s + 1) / sig) / sig
    f_adv = K * F ** (K - 1) * f
    return prior_ex * f_ex / (prior_ex * f_ex + (1 - prior_ex) * f_adv)
print("s:", " ".join(f"{x:5.1f}" for x in s))
for nm, d in [("normal", stats.norm), ("t2", stats.t(2))]:
    for K in (1, 10, 100, 1000):
        print(f"{nm:6s} K={K:4d}:", " ".join(f"{p:5.2f}" for p in post(K, d)))
# beklenen değer: eşik politikası vs kesin çizgi, felaket maliyeti C
print("\nBeklenen değer (istisna kazancı +1, telkinci başarısı -C), en iyi eşik ile; kesin çizgi = 0")
rng = np.random.default_rng(1)
for nm, d in [("normal", stats.norm), ("t2", stats.t(2))]:
    for C in (10, 100):
        row = []
        for K in (1, 10, 100, 1000):
            n = 20000
            s_ex = 1 + d.rvs(size=n, random_state=rng)
            s_adv = (-1 + d.rvs(size=(n, K), random_state=rng)).max(1)
            best = max((np.mean(s_ex > th) - C * np.mean(s_adv > th), th) for th in np.linspace(-1, 60, 400))
            row.append(f"K={K}: EV={best[0]:+.3f} (eşik {best[1]:.1f})")
        print(f"{nm:6s} C={C:3d} | " + " | ".join(row))
