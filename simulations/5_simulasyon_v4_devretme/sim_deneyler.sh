#!/bin/bash
N=${N:-800}
echo "deney,ad,P,strat,katA,katB,yuz,val,miss,lost,aklama,inanc,yeniTur,ordB"
r(){ echo "$1,$2,$(./korunma_sim sim ${@:3})"; }
for adv in 1 0; do
 for x in "yok:0 0 0 1 0" "kendi_izin:0 1 0 1 0" "kendi_veto:0 2 0 1 0" "bagimsiz_tek_izin:0 1 1 1 0" "bagimsiz_tek_veto:0 2 1 1 0" \
          "cesitli3_izin:0 1 1 3 1" "cesitli3_veto:0 2 1 3 1" "SAD:22 0 0 1 0" "SAD+cesitli3_veto:22 2 1 3 1" "SAD+kendi_izin:22 1 0 1 0" "hepsi8:255 0 0 1 0" "hepsi8+cesitli3_veto:255 2 1 3 1"; do
  IFS=: read a c <<< "$x"; set -- $c
  r "telkinci_simi_bilir$adv" $a $1 $N $2 $3 $4 $5 $adv
 done
done
for x in "SAD:22 0 0 1 0 0" "cesitli3_veto:0 2 1 3 1 0" "SAD+cesitli3_veto:22 2 1 3 1 0" "SAD+cesitli3_veto_acilde_hizli:22 2 1 3 1 1"; do
  IFS=: read a c <<< "$x"; set -- $c
  r "acil_dunya" $a $1 $N $2 $3 $4 $5 1 0.4 $6
done
