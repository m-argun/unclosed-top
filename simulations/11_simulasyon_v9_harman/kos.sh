#!/bin/sh
gcc -O3 -march=native -o harman harman.c -lm
./harman mc 20 0 > mc_a.csv &
./harman mc 20 20 > mc_b.csv
wait
python3 analiz.py mc_a.csv mc_b.csv > mc_rapor.txt
