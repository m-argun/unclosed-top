import pandas as pd, numpy as np, sys
d=pd.concat([pd.read_csv(f) for f in sys.argv[1:]])
AD={0:"ilkesiz",1:"kendi sim, izin",2:"kendi sim, veto",3:"bağımsız tek sim, izin",4:"bağımsız tek sim, veto",
    5:"çeşitli 3 sim, izin",6:"çeşitli 3 sim, veto",7:"S+A+D",8:"S+A+D + çeşitli veto",9:"S+A+D + kendi sim izin",
    10:"8 ilke",11:"8 ilke + çeşitli veto",12:"acil dünya: S+A+D",13:"acil: S+A+D + çeşitli veto",
    14:"acil: S+A+D + veto, acilde hızlı yol",15:"acil: yalnız çeşitli veto"}
W=d.dunya.nunique(); print(f"{W} dünya, telkinci simülasyonları biliyor\n")
g=d.groupby("yapi")
print(f"{'yapı':40s} {'felaket':>8s} {'p90':>6s} {'<1 olan':>8s} {'yeni tür':>9s} {'aklama':>7s} {'değer':>6s} {'kaçırılan':>9s} {'acil kayıp':>10s}")
for k,x in g:
    print(f"{AD[k]:40s} {x.kat.mean():8.3f} {np.percentile(x.kat,90):6.2f} {(x.kat<1).mean():8.0%} {x.yeniTur.mean():9.3f} {x.aklama.mean():7.3f} {x.val.mean():6.3f} {x.miss.mean():9.3f} {x.lost.mean():10.2f}")
