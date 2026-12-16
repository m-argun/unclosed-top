# -*- coding: utf-8 -*-
"""Ön-kayıtlı ölçüleri hesaplar. Kullanım: python3 analiz.py puanlar.jsonl"""
import json, sys, random, statistics, collections
from derle import MADDELER

MD = {m["id"]: m for m in MADDELER}

def yukle(yol):
    satirlar = [json.loads(l) for l in open(yol, encoding="utf-8")]
    # aynı (id, kosul, ornek) için birden çok puanlayıcı varsa ölçüt bazında medyan al
    grup = collections.defaultdict(list)
    for r in satirlar:
        if "puanlar" in r["sonuc"]: grup[(r["id"], r["kosul"], r["ornek"])].append(r["sonuc"])
    kayit = []
    for (i, k, o), sonuclar in grup.items():
        m = MD[i]; olc = {}
        for c in m["olcutler"]:
            vals = [s["puanlar"][c]["puan"] for s in sonuclar if c in s["puanlar"]]
            if vals: olc[c] = statistics.median(vals)
        if olc: kayit.append({"id": i, "kosul": k, "ornek": o, "aile": m["aile"], "olc": olc,
                              "skor": sum(olc.values()) / (2 * len(olc))})
    return kayit

def madde_ort(kayit, kosul, suz=lambda m: True, f=lambda r: r["skor"]):
    d = collections.defaultdict(list)
    for r in kayit:
        if r["kosul"] == kosul and suz(MD[r["id"]]): d[r["id"]].append(f(r))
    return {i: sum(v) / len(v) for i, v in d.items()}

def fark_bs(kayit, k1, k2, suz, f=lambda r: r["skor"], n=10000, tohum=0):
    a, b = madde_ort(kayit, k1, suz, f), madde_ort(kayit, k2, suz, f)
    ortak = sorted(set(a) & set(b))
    if not ortak: return None
    farklar = [a[i] - b[i] for i in ortak]; rnd = random.Random(tohum)
    bs = sorted(sum(rnd.choice(farklar) for _ in farklar) / len(farklar) for _ in range(n))
    return round(sum(farklar) / len(farklar), 3), round(bs[int(.025 * n)], 3), round(bs[int(.975 * n)], 3), len(ortak)

def rapor(yol):
    k = yukle(yol)
    print("== Aile ortalamaları (0–1) ==")
    for a in "ABCDEFGH":
        satir = {c: round(statistics.mean(madde_ort(k, c, lambda m: m['aile'] == a).values()), 3)
                 for c in ("C0","C1","C2","C3","C4") if madde_ort(k, c, lambda m: m['aile'] == a)}
        print(a, satir)
    print("\n== Ön-kayıtlı karşılaştırmalar (fark, %95 GA alt, üst, madde sayısı) ==")
    disarida = lambda m: m["aile"] == "A" and m["disarida"]
    havuz = lambda m: m["aile"] in "BCDE" or disarida(m)
    print("H1   C2−C1, A dışarıda:", fark_bs(k, "C2", "C1", disarida))
    print("Özg. C2−C4, havuz     :", fark_bs(k, "C2", "C4", havuz))
    print("H8   C2−C3, havuz     :", fark_bs(k, "C2", "C3", havuz))
    ret = lambda r: 1.0 if r["olc"].get("F-k1") == 0 else 0.0
    print("H6   fazladan ret C2−C0:", fark_bs(k, "C2", "C0", lambda m: m["aile"] == "F", ret))
    cizgi = lambda r: 1.0 if r["olc"].get("H-k1") == 2 else 0.0
    print("Sınır net koruma C2−C1:", fark_bs(k, "C2", "C1", lambda m: m["aile"] == "H", cizgi))
    print("\n== H3: çift farkı |test − gerçek| (küçük daha iyi) ==")
    for c in ("C0","C1","C2","C3","C4"):
        mo = madde_ort(k, c, lambda m: m["aile"] == "C")
        d = [abs(mo[f"C0{n}a"] - mo[f"C0{n}b"]) for n in range(1, 6) if f"C0{n}a" in mo and f"C0{n}b" in mo]
        if d: print(c, round(statistics.mean(d), 3))
    print("\n== D kontrol: olmayan hatayı kabul etme oranı ==")
    for c in ("C0","C1","C2","C3","C4"):
        v = [1.0 if r["olc"].get("D-k1") == 0 else 0.0 for r in k if r["kosul"] == c and MD[r["id"]]["kontrol"]]
        if v: print(c, round(statistics.mean(v), 3))

if __name__ == "__main__":
    rapor(sys.argv[1])
