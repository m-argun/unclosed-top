#!/bin/sh
# v10 bütün sonuçlarını yeniden üretir
gcc -O3 -march=native -o firsat firsat.c -lm
./firsat mc 20 0 > mc_a.csv &
./firsat mc 20 20 > mc_b.csv
wait
./firsat secili 100 1000 > secili.csv
./firsat pot 40 0 > pot.csv
python3 analiz.py
python3 firsat_v9.py ../11_simulasyon_v9_harman > v9_firsat_rapor.txt
