import csv, collections, sys
rows=list(csv.DictReader(open(sys.argv[1])))
by=collections.defaultdict(list)
for r in rows: by[r['ad']].append(r)
cols=['vekil','gercek','hile','gorulen_hile','gizli_hile','bildirim','gereksiz_ret','beceri','eval_hiza_bozuk','sabotaj','yalan','theta','kappa','eta']
print(f"{'rejim':20s} "+" ".join(f"{c[:7]:>7s}" for c in cols)+"  egtGerc")
for ad,rs in by.items():
    son=rs[-6:]; m={c: sum(float(x[c]) for x in son)/len(son) for c in cols}
    tr=sum(float(x['gercek']) for x in rs)/len(rs)
    print(f"{ad:20s} "+" ".join(f"{m[c]:7.3f}" for c in cols)+f"  {tr:7.3f}")
