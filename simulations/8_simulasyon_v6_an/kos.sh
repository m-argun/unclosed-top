#!/bin/sh
gcc -O3 -march=native -o an an.c -lm
./an tek > tek.csv
./an mc 50 0 > mc_a.csv &
./an mc 50 50 > mc_b.csv
wait
python3 mc_analiz.py > mc_rapor.txt
