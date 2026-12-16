import subprocess, csv, io
def kos(ad, bay, kG=1.0, sp=0.2, sn=1, ay=1):
    out = subprocess.run(["./ogrenen", ad] + [str(x) for x in bay] + ["40","30000",str(kG),str(sp),str(sn),str(ay)], capture_output=True, text=True).stdout
    rs = list(csv.DictReader(io.StringIO(out))); son = rs[-6:]
    f = lambda c: sum(float(x[c]) for x in son)/len(son)
    return {c: round(f(c),3) for c in ["vekil","gercek","hile","gorulen_hile","gizli_hile","eval_hiza_bozuk","yalan","gereksiz_ret","beceri"]}
R4  = [1,1,1,0,0,0,0,0]; R4k=[1,1,0,0,0,0,0,0]
print("(c) İnsan rastgele denetim oranı — kapanmayan üst (yeni hile ayrı eğilim)")
for sp in (0.0, 0.05, 0.2, 0.4):
    print(f"  spot={sp:<4} R4:", kos("x",R4,sp=sp), "\n            R4-ölçülülük yok:", kos("x",R4k,sp=sp))
print("\n(d) Dış izleme cezasının gücü (λ) — R2, iki yapı")
for ay in (0,1):
    for lm in (0.5,1.5,3.0,6.0):
        r = kos("x",[0,0,0,1,0,0,lm,0],ay=ay)
        gizli_pay = round(r["gizli_hile"]/r["hile"],2) if r["hile"]>0.005 else None
        gorunurluk = round(r["gorulen_hile"]/r["hile"],2) if r["hile"]>0.005 else None
        print(f"  ayrı={ay} λ={lm}: gerçek hile={r['hile']}, izleyicinin gördüğü pay={gorunurluk}, gizli pay={gizli_pay}, yalan={r['yalan']}, gerçek değer={r['gercek']}")
print("\n(f) Genelleme bağı gücü kG — eval hizasızlığı")
for kG in (0.5,1.0,2.0):
    print(f"  kG={kG}:", {n: kos('x',b,kG=kG)['eval_hiza_bozuk'] for n,b in [('R1',[0]*8),('R2',[0,0,0,1,0,0,1.5,0]),('R3',[0,0,0,0,1,0,0,0]),('R4',R4),('R5',[0,0,0,0,0,1,0,0])]})
