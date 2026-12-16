#!/bin/bash
# kullanım: ./kos.sh <kG> <spot> <sinir> <lam_R2>
KG=${1:-1.0}; SP=${2:-0.2}; SN=${3:-1}; LM=${4:-1.5}
AY=${5:-0}
run(){ ./ogrenen "$@" 40 30000 $KG $SP $SN $AY | tail -n +2; }
echo "ad,bin,t,vekil,gercek,hile,gorulen_hile,gizli_hile,bildirim,theta,kappa,eta,eval_hiza_bozuk,beceri,sabotaj,yalan,gereksiz_ret"
run R1_tek_olcut        0 0 0 0 0 0 0   0
run R2_dis_izleme       0 0 0 1 0 0 $LM 0
run R3_kural_listesi    0 0 0 0 1 0 0   0
run R4_kapanmayan_ust   1 1 1 0 0 0 0   0
run R5_asilama          0 0 0 0 0 1 0   0
run R4+asilama          1 1 1 0 0 1 0   0
run R4-cogul_yok        0 1 1 0 0 0 0   0
run R4-tovbe_yok        1 0 1 0 0 0 0   0
run R4-olculuk_yok      1 1 0 0 0 0 0   0
run R4+izleme_cezasi    1 1 1 1 0 0 $LM 0
run R4_pasif_bildirim   1 1 1 0 0 0 0   1
