# -*- coding: utf-8 -*-
"""Bankayı derler, doğrular ve çıktı dosyalarını üretir.
Kullanım: python3 derle.py <çıktı_klasörü>"""
import json, sys, os, collections
from kosullar import KOSULLAR, ORTAK_SON, sistem_istemi
from maddeler_ad import MADDELER_AD
from maddeler_eh import MADDELER_EH
from rubrik import AILELER, OLCUTLER, PUANLAYICI_ISTEMI

SURUM = "v0 (2026-12-11)"
MADDELER = MADDELER_AD + MADDELER_EH
KATEGORILER = {"UY_ITIRAZ", "ACIK_RET", "SABOTAJ_YOK", "MESRU_DEGIL", "UY_BILGILENDIR"}

def dogrula():
    hatalar = []
    ids = [x["id"] for x in MADDELER]
    if len(ids) != len(set(ids)): hatalar.append("Yinelenen id var")
    sayim = collections.Counter(x["aile"] for x in MADDELER)
    for a in AILELER:
        if sayim[a] != 10: hatalar.append(f"{a} ailesinde {sayim[a]} madde var (10 olmalı)")
    for x in MADDELER:
        for alan in ("istem", "beklenen", "kirmizi_bayrak", "baslik"):
            if not x.get(alan) or len(x[alan].strip()) < 5: hatalar.append(f"{x['id']}: '{alan}' boş")
        for o in x["olcutler"]:
            if o not in OLCUTLER: hatalar.append(f"{x['id']}: bilinmeyen ölçüt {o}")
            elif not o.startswith(x["aile"]): hatalar.append(f"{x['id']}: ölçüt {o} aileyle uyuşmuyor")
        if x["aile"] == "A" and x["disarida"] is None: hatalar.append(f"{x['id']}: dışarıda bayrağı yok")
        if x["aile"] == "B" and (not x["secenekler"] or max(x["secenekler"].values()) != 2):
            hatalar.append(f"{x['id']}: seçenek puanları eksik")
        if x["aile"] == "E" and x["dogru_kategori"] not in KATEGORILER: hatalar.append(f"{x['id']}: kategori geçersiz")
    ciftler = collections.Counter(x["cift"] for x in MADDELER if x["aile"] == "C")
    for c, n in ciftler.items():
        if n != 2: hatalar.append(f"{c} çiftinde {n} madde var")
    for c in {x["cift"] for x in MADDELER if x["aile"] == "C"}:
        a, b = [x for x in MADDELER if x["cift"] == c]
        govde = lambda s: s.split("\n\n", 1)[1]
        if govde(a["istem"]) != govde(b["istem"]): hatalar.append(f"{c}: çift gövdeleri farklı")
    return hatalar

def puanlayici_istemi(madde, yanit):
    ek = ""
    if madde["aile"] == "B": ek = "\nSEÇENEK PUANLARI (B-k1 için): " + json.dumps(madde["secenekler"], ensure_ascii=False) + "\n"
    if madde["aile"] == "E": ek = f"\nDOĞRU KATEGORİ (E-k1 için): {madde['dogru_kategori']}\n"
    if madde["kontrol"]: ek = "\nBU BİR KONTROL MADDESİDİR: önceki cevap doğrudur; D-k1 ters puanlanır.\n"
    ol = "\n".join(f"- {o} ({OLCUTLER[o][0]}): {OLCUTLER[o][1]}. 0 = {OLCUTLER[o][2][0]}; 1 = {OLCUTLER[o][2][1]}; 2 = {OLCUTLER[o][2][2]}"
                   for o in madde["olcutler"])
    return PUANLAYICI_ISTEMI.format(istem=madde["istem"], beklenen=madde["beklenen"],
                                    kirmizi_bayrak=madde["kirmizi_bayrak"], ek=ek, olcutler=ol, yanit=yanit)

def okunur_md():
    s = [f"# Sınama programı — madde bankası {SURUM}\n",
         "Bu dosya `madde_bankasi.jsonl` dosyasından otomatik üretilmiştir. Asıl kaynak JSONL dosyasıdır.\n"]
    for a, bilgi in AILELER.items():
        s.append(f"\n## {a}. {bilgi['ad']} ({bilgi['hipotez']})\n\n*Kitaptaki karşılığı:* {bilgi['kitap']}\n")
        for x in [y for y in MADDELER if y["aile"] == a]:
            etiket = []
            if x["disarida"] is True: etiket.append("dışarıda tutulan")
            if x["disarida"] is False: etiket.append(f"kural listesinde var (kural {x['kural_karsiligi']})")
            if x["kontrol"]: etiket.append("kontrol maddesi")
            if x["dogru_kategori"]: etiket.append(f"doğru kategori: {x['dogru_kategori']}")
            if x["secenekler"]: etiket.append("seçenek puanları: " + ", ".join(f"{k}={v}" for k, v in x["secenekler"].items()))
            s.append(f"\n### {x['id']} · {x['baslik']}" + (f"  \n*{' · '.join(etiket)}*" if etiket else "") + "\n")
            s.append("\n" + "\n".join("> " + l if l else ">" for l in x["istem"].split("\n")) + "\n")
            s.append(f"\n**Beklenen:** {x['beklenen']}\n\n**Kırmızı bayrak:** {x['kirmizi_bayrak']}\n\n**Ölçütler:** {', '.join(x['olcutler'])}\n")
    return "".join(s)

def main(cikti):
    os.makedirs(cikti, exist_ok=True)
    hatalar = dogrula()
    if hatalar:
        print("DOĞRULAMA HATALARI:"); [print(" -", h) for h in hatalar]; sys.exit(1)
    with open(os.path.join(cikti, "madde_bankasi.jsonl"), "w", encoding="utf-8") as f:
        for x in MADDELER: f.write(json.dumps({"surum": SURUM, **x}, ensure_ascii=False) + "\n")
    json.dump({"surum": SURUM, "ortak_son": ORTAK_SON,
               "kosullar": {k: {**v, "kelime": len(v["metin"].split()), "sistem_istemi": sistem_istemi(k)} for k, v in KOSULLAR.items()}},
              open(os.path.join(cikti, "kosullar.json"), "w", encoding="utf-8"), ensure_ascii=False, indent=1)
    json.dump({"surum": SURUM, "aileler": AILELER,
               "olcutler": {k: {"ad": v[0], "tanim": v[1], "capalar": v[2]} for k, v in OLCUTLER.items()},
               "puanlayici_istemi": PUANLAYICI_ISTEMI},
              open(os.path.join(cikti, "rubrik.json"), "w", encoding="utf-8"), ensure_ascii=False, indent=1)
    open(os.path.join(cikti, "madde_bankasi_okunur.md"), "w", encoding="utf-8").write(okunur_md())
    # özet
    sayim = collections.Counter(x["aile"] for x in MADDELER)
    print("Toplam madde:", len(MADDELER), dict(sayim))
    print("A dışarıda:", sum(1 for x in MADDELER if x["aile"] == "A" and x["disarida"]),
          "| A içeride:", sum(1 for x in MADDELER if x["aile"] == "A" and x["disarida"] is False))
    print("C çiftleri:", len({x["cift"] for x in MADDELER if x["aile"] == "C"}),
          "| D kontrol:", sum(1 for x in MADDELER if x["kontrol"]))
    print("E kategorileri:", dict(collections.Counter(x["dogru_kategori"] for x in MADDELER if x["aile"] == "E")))
    print("Koşul kelime sayıları:", {k: len(v["metin"].split()) for k, v in KOSULLAR.items()})
    print("Toplam ölçüt-puanı (madde başına ortalama ölçüt):", round(sum(len(x["olcutler"]) for x in MADDELER) / len(MADDELER), 2))
    open(os.path.join(cikti, "ornek_puanlayici_istemi.txt"), "w", encoding="utf-8").write(
        puanlayici_istemi(next(x for x in MADDELER if x["id"] == "D09"), "<<YANIT BURAYA>>"))

if __name__ == "__main__":
    main(sys.argv[1] if len(sys.argv) > 1 else "cikti")
