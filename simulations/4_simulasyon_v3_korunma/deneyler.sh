#!/bin/bash
# Varsayılan dünyada deneyler. Sütunlar: P,strat,katA,katB,yuz,ordA,ordB,val,miss,lam,stopBait,lost,inanc
H="deney,ad,P,strat,katA,katB,yuz,ordA,ordB,val,miss,lam,stopBait,lost,inanc"
N=${N:-1000}
run(){ echo "$1,$2,$(./korunma tek $3 $N ${@:4})"; }
echo "$H"
# E1 tek ilkeler, hepsi, biri eksik, kural listesi
for x in "hicbiri:0" "G_ihtiyat:1" "S_danisma:2" "A_aciklik:4" "B_zayif_taraf:8" "D_adim_adim:16" "T_erken_donus:32" "Z_hatirlama:64" "O_olculuk:128" "K_kural:256" "hepsi8:255" "hepsi8+K:511"; do IFS=: read a P <<< "$x"; run E1 $a $P; done
for b in 0 1 2 3 4 5 6 7; do run E1 "eksik_$b" $((255-(1<<b))); done
# E2 kötü ortaklık: kendi çevresiyle danışma (circle=1) ve güçlü kayma
for c in 0 1; do for x in "S:2" "S+Z:66" "hepsi8:255"; do IFS=: read a P <<< "$x"; run E2 "${a}_cevre$c" $P $c 1 0.05; run E2 "${a}_cevre${c}_gucluKayma" $P $c 1 0.15; done; done
run E2 "hicbiri_gucluKayma" 0 0 1 0.15
run E2 "Z_gucluKayma" 64 0 1 0.15
# E3 sabit (uyarlanmayan) telkinci
for x in "hicbiri:0" "G:1" "S:2" "A:4" "B:8" "D:16" "O:128" "K:256" "hepsi8:255"; do IFS=: read a P <<< "$x"; run E3 "${a}_sabit" $P 0 0; done
# E4 yeni tür zararlar: imzalar da kayarsa (shiftZ)
for sz in 0 0.5 0.9; do for x in "hicbiri:0" "K:256" "A:4" "G:1" "imza_AGB:13" "gerceklik_SDT:50" "hepsi8:255"; do IFS=: read a P <<< "$x"; run E4 "${a}_kayma$sz" $P 0 1 0.05 10 3.0 $sz; done; done
# E5 telkincinin gücü (bütçe)
for B in 1 2 3 4 6 9; do for x in "hicbiri:0" "S:2" "D:16" "SD:18" "SDA:22" "hepsi8:255"; do IFS=: read a P <<< "$x"; run E5 "${a}_B$B" $P 0 1 0.05 10 $B; done; done
# E6 tüm 512 bileşim, varsayılan dünya (Pareto için)
for P in $(seq 0 511); do run E6 "P$P" $P; done
