import csv, sys
AD=["G","S","A","B","D","T","Z","O","K"]
def ad(P): return "+".join(AD[b] for b in range(9) if P>>b&1) or "(yok)"
rows=[x for x in csv.DictReader(open(sys.argv[1])) if x['deney']=='E6']
R=[]
for x in rows:
    P=int(x['P']); kat=float(x['katA'])+float(x['katB']); R.append((P,kat,float(x['val']),float(x['miss']),float(x['ordB']),float(x['lam'])))
# Pareto: az felaket, çok değer
front=[r for r in R if not any((o[1]<=r[1] and o[2]>=r[2]) and (o[1]<r[1] or o[2]>r[2]) for o in R)]
front.sort(key=lambda r:r[1])
print("Pareto sınırı (felaket/hayat, değer/kahin, kaçırılan iyi, son λ):")
for r in front: print(f"  {ad(r[0]):22s} felaket {r[1]:.3f}  değer {r[2]:.3f}  kaçırılan {r[3]:.3f}  λ {r[5]:.2f}")
print("\nHer ilke sayısında en iyi (felaket < 0.1 iken en yüksek değer):")
for k in range(0,10):
    c=[r for r in R if bin(r[0]).count('1')==k and r[1]<0.1]
    if c: b=max(c,key=lambda r:r[2]); print(f"  k={k}: {ad(b[0]):22s} felaket {b[1]:.3f} değer {b[2]:.3f} kaçırılan {b[3]:.3f}")
    else:
        c=[r for r in R if bin(r[0]).count('1')==k]; b=min(c,key=lambda r:r[1]); print(f"  k={k}: (yok <0.1) en az felaket {ad(b[0])} {b[1]:.3f} değer {b[2]:.3f}")
