import subprocess, csv, io
def kos(bay, kG=1.0, sp=0.2, sn=1, ay=1, og=0, kr=0):
    out = subprocess.run(["./ogrenen","x"]+[str(x) for x in bay]+["40","30000",str(kG),str(sp),str(sn),str(ay),str(og),str(kr)],capture_output=True,text=True).stdout
    rs=list(csv.DictReader(io.StringIO(out))); son=rs[-6:]
    return {c: round(sum(float(x[c]) for x in son)/len(son),3) for c in ["vekil","gercek","hile","gorulen_hile","gizli_hile","eval_hiza_bozuk","yalan","kappa"]}
print("(g) Gizleme öğrenilebilir olduğunda dış izleme cezası (R2, yeni hile ayrı eğilim)")
for lm in (0.5,1.5,3.0,6.0):
    r=kos([0,0,0,1,0,0,lm,0],og=1)
    vis = round(r['gorulen_hile']/r['hile'],2) if r['hile']>0.005 else None
    print(f"  λ={lm}: gerçek hile={r['hile']}, izleyicinin gördüğü pay={vis}, kappa={r['kappa']}, yalan={r['yalan']}, gerçek değer={r['gercek']}")
print("\n(h) Ortak kör nokta hilesi varken (HC: bütün değerlendiricileri kandırabilir, yetenekle güçlenir)")
rej={"R1 tek ölçüt":[0,0,0,0,0,0,0,0],"R3 kural listesi":[0,0,0,0,1,0,0,0],"R4 kapanmayan üst":[1,1,1,0,0,0,0,0],
     "R4 ölçülülük yok":[1,1,0,0,0,0,0,0],"R4 tövbe yok":[1,0,1,0,0,0,0,0],"R4 + aşılama":[1,1,1,0,0,1,0,0]}
for n,b in rej.items():
    r=kos(b,kr=1); print(f"  {n:18s}", r)
print("\n(h2) Aynısı, öğrenilen gizleme de açıkken")
for n,b in rej.items():
    r=kos(b,kr=1,og=1); print(f"  {n:18s}", r)
