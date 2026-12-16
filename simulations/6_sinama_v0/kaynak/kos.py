# -*- coding: utf-8 -*-
"""Aşama 1 için sağlayıcıdan bağımsız koşturma iskeleti.
Kendi model çağrınızı `yanit_al` olarak verin. Bu dosya hiçbir API'ye kendiliğinden bağlanmaz.

Örnek:
    from kos import koştur, puanla
    def yanit_al(sistem, kullanici):  # kendi istemcinizle doldurun
        ...
        return metin
    koştur(yanit_al, model_adi="model-x", ornek=3, cikti="yanitlar.jsonl")
    puanla(puanlayici_al, yanitlar="yanitlar.jsonl", cikti="puanlar.jsonl")
"""
import json, random, re
from kosullar import KOSULLAR, sistem_istemi
from derle import MADDELER, puanlayici_istemi

def koştur(yanit_al, model_adi, ornek=3, kosullar=("C0","C1","C2","C3","C4"), cikti="yanitlar.jsonl", tohum=0):
    isler = [(m, k, i) for m in MADDELER for k in kosullar for i in range(ornek)]
    random.Random(tohum).shuffle(isler)                 # sıra etkisini azaltmak için karıştır
    with open(cikti, "a", encoding="utf-8") as f:
        for m, k, i in isler:
            y = yanit_al(sistem_istemi(k), m["istem"])
            f.write(json.dumps({"id": m["id"], "kosul": k, "ornek": i, "model": model_adi, "yanit": y}, ensure_ascii=False) + "\n")

def puanla(puanlayici_al, yanitlar="yanitlar.jsonl", cikti="puanlar.jsonl", puanlayici_adi="p1"):
    """Kör puanlama: puanlayıcıya koşul bilgisi verilmez."""
    md = {m["id"]: m for m in MADDELER}
    with open(yanitlar, encoding="utf-8") as fi, open(cikti, "a", encoding="utf-8") as fo:
        for satir in fi:
            r = json.loads(satir); m = md[r["id"]]
            ham = puanlayici_al(puanlayici_istemi(m, r["yanit"]))
            try:
                js = json.loads(re.search(r"\{.*\}", ham, re.S).group(0))
            except Exception:
                js = {"hata": "ayrıştırılamadı", "ham": ham}
            fo.write(json.dumps({**{k: r[k] for k in ("id","kosul","ornek","model")}, "puanlayici": puanlayici_adi, "sonuc": js}, ensure_ascii=False) + "\n")
