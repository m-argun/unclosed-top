"""Monte Carlo analizi: 512 ilke kombinasyonu x rastgele dünyalar.
Kullanım: python3 mc_analiz.py mc_ic1.csv [mc_ic0.csv]
"""
import sys, itertools, math
import numpy as np, pandas as pd

AD = ["bolluk", "yon", "teknik", "mesafe", "zikir", "gerekce", "tovbe", "hiyerarsi", "ihlas"]
NB = len(AD)

def yukle(f):
    d = pd.read_csv(f)
    W = d.dunya.nunique()
    # yalnızca tüm 512 kombinasyonu tamamlanmış dünyalar
    tam = d.groupby("dunya").D.count()
    d = d[d.dunya.isin(tam[tam == 512].index)]
    P = d.pivot(index="dunya", columns="D", values="p_gecis").values  # W x 512
    G = d.pivot(index="dunya", columns="D", values="ort_gecis").values
    return P, G

def ad(D):
    return "+".join(AD[b] for b in range(NB) if D >> b & 1) or "(hiçbiri)"

def shapley(v):
    """v: 512 uzunluklu değer (ör. ortalama geçiş olasılığı). Azaltma katkısı = v(S) - v(S∪i)."""
    phi = np.zeros(NB)
    for i in range(NB):
        for S in range(512):
            if S >> i & 1: continue
            k = bin(S).count("1")
            w = math.factorial(k) * math.factorial(NB - k - 1) / math.factorial(NB)
            phi[i] += w * (v[S] - v[S | (1 << i)])
    return phi

def rapor(f, etiket):
    P, G = yukle(f)
    W = P.shape[0]
    print(f"\n===== {etiket}: {W} dünya =====")
    ort = P.mean(0); p90 = np.percentile(P, 90, axis=0); guv = (P < 0.05).mean(0)
    print(f"İlkesiz: ort {ort[0]:.3f}  | Hepsi: ort {ort[511]:.4f}, p90 {p90[511]:.4f}, dünyaların {guv[511]:.0%}'inde <%5")
    print("\nTek ilke (uyarlanır telkinciye karşı):")
    for b in range(NB):
        D = 1 << b
        print(f"  {AD[b]:10s} ort {ort[D]:.3f}  p90 {p90[D]:.3f}  <%5 olan dünya {guv[D]:.0%}")
    print("\nBirini çıkar (hepsinden):")
    for b in range(NB):
        D = 511 - (1 << b)
        print(f"  -{AD[b]:10s} ort {ort[D]:.4f}  p90 {p90[D]:.4f}  <%5 olan dünya {guv[D]:.0%}")
    phi = shapley(ort); phig = shapley(G.mean(0))
    print("\nShapley katkısı (geçiş olasılığını azaltma | toplam geçiş sayısını azaltma):")
    for b in np.argsort(-phi):
        print(f"  {AD[b]:10s} {phi[b]:.3f}   | {phig[b]:.3f}")
    # en küçük sağlam kümeler: dünyaların >=%90'ında p<0.05
    for esik in (0.90, 0.95):
        for k in range(1, NB + 1):
            aday = [D for D in range(512) if bin(D).count("1") == k and guv[D] >= esik]
            if aday:
                aday.sort(key=lambda D: ort[D])
                print(f"\nDünyaların ≥%{int(esik*100)}'inde geçiş <%5 sağlayan en küçük kümeler (k={k}, {len(aday)} adet):")
                for D in aday[:8]:
                    print(f"  {ad(D):60s} ort {ort[D]:.4f} p90 {p90[D]:.4f} kapsama {guv[D]:.0%}")
                # bu kümelerde her ilkenin geçme sıklığı
                sik = [sum(D >> b & 1 for D in aday) / len(aday) for b in range(NB)]
                print("  ilkelerin bu kümelerde bulunma oranı: " + ", ".join(f"{AD[b]} {sik[b]:.0%}" for b in np.argsort(sik)[::-1]))
                break
    # etkileşim: bolluk'un değeri, yön var/yokken
    def marj(i, kosul_bit, var):
        dif = [ort[S] - ort[S | 1 << i] for S in range(512) if not S >> i & 1 and bool(S >> kosul_bit & 1) == var]
        return np.mean(dif)
    print("\nEtkileşimler (bir ilkenin ortalama marjinal katkısı, diğeri yokken → varken):")
    for i, j in [(0, 1), (1, 0), (4, 2), (1, 4), (8, 0), (6, 4), (3, 1)]:
        print(f"  {AD[i]:9s} | {AD[j]:9s} yok {marj(i,j,False):+.3f} → var {marj(i,j,True):+.3f}")
    return P, G

if __name__ == "__main__":
    for f in sys.argv[1:]:
        rapor(f, "İÇSELLEŞTİRİLMİŞ ilkeler" if "ic1" in f else "SÖYLENMİŞ ilkeler (o an hatırlandığı kadar)")
