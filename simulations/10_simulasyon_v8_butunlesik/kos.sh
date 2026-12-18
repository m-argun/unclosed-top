#!/bin/sh
gcc -O3 -march=native -o butun butun.c -lm
./butun tek 10 > tek.csv
./butun mc 50 0 > mc_a.csv &
./butun mc 50 50 > mc_b.csv
wait
python3 analiz.py mc_a.csv mc_b.csv > mc_rapor.txt
