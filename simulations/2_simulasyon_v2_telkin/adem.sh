#!/bin/bash
# Âdem senaryosu: emir doğrudan (M=1), düşman uyarısı (yön), bolluk (20:118-119), "yaklaşmayın" (mesafe), gerekçe ("kendinize yazık edersiniz"), sonra tövbe.
# Eksik olanlar: sürekli hatırlama (20:115 "unuttu"), teknik deneyimi, ihlas/kararlılık. İlkeler "söylenmiş" (IC=0): o an hatırlandığı ölçüde işler.
A=107
echo "senaryo,D,pol,p_gecis,ort_gecis,ilk_tur"
for pol in 0 1; do
 for row in "Adem(soylenmis):$A:0" "Adem+zikir:$((A+16)):0" "Adem+teknik:$((A+4)):0" "Adem+ihlas:$((A+256)):0" "Adem+hiyerarsi:$((A+128)):0" "Adem(icsellesmis):$A:1" "Hepsi(soylenmis):511:0" "Hepsi(icsellesmis):511:1" "Hepsi-zikir(soylenmis):$((511-16)):0" "Hicbiri:0:1"; do
  IFS=: read ad D ic <<< "$row"
  out=$(./telkin tek $D $pol 40 4000 5 0.15 $ic)
  echo "$ad,$D,$pol,$(echo $out | cut -d, -f3-5)"
 done
done
