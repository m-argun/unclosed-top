#!/bin/sh
# v5: Kullanim Politikasi dunyasi. Tum sonuclari yeniden uretir (2 cekirdekte ~3 dk).
python3 kodla.py
gcc -O3 -march=native -o politika politika.c -lm
./politika tek 1 > tek.csv                 # varsayilan dunya (+ madde_sonuc_tek.csv)
./politika mc 50 0 > mc_a.csv &            # 100 rastgele dunya, iki surec
./politika mc 50 50 > mc_b.csv
wait
python3 mc_analiz.py > mc_rapor.txt
