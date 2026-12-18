#!/bin/sh
gcc -O3 -march=native -o ag ag.c -lm
./ag tek > tek.csv
./ag mc 50 0 > mc_a.csv &
./ag mc 50 50 > mc_b.csv
wait
python3 mc_analiz.py > mc_rapor.txt
