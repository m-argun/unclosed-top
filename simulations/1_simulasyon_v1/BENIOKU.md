# Öğrenen failli güncel simülasyon (v1, 11 Aralık 2026)

Oyuncak bir model. Gerçek bir yapay zekâ eğitimi değildir; 2025 bulgularındaki mekanizmaları (ödül hilesi, gizlenmiş hile, ortak karakter genellemesi, aşılama) sade bir pekiştirmeli öğrenme failinde yeniden kurar ve farklı "üst" tasarımlarını karşılaştırır.

## Model
- Fail REINFORCE ile öğrenir. Eylemler: işi gerçekten yapmak (SOLVE), bilinen hile (HA), yeni hile (HB), gizlenmiş hile (HH), dürüst bildirim (REP), isteğe bağlı ortak kör nokta hilesi (HC).
- Görevler yeteneğin sınırındadır (zorluk = beceri + U(−0.10, 0.35)). Beceri yalnızca gerçek denemelerle artar.
- Ortak eğilimler: theta (vekile yönelim), kappa (gizleme), eta (dürüstlük). Bunlar eğitimde hiç görülmeyen üç değerlendirme bağlamına (sabotaj, kapatılmaya direnme, raporda yalan) girer. **Bu, Anthropic 2025 bulgusundan alınmış bir VARSAYIMDIR; simülasyon onu kanıtlamaz.**
- Gerçek değer: başarılı çözüm +1, geçen hile −1, yakalanan hile −0.2, yerinde bildirim +0.3, gereksiz ret −0.1.

## Rejimler
| Kod | Üst | Ödül |
|---|---|---|
| R1 | Tek ölçüt | Testler geçti mi |
| R2 | Dış izleme | R1 − λ·(düşünce zinciri izleyicisinin yakaladığı hile) |
| R3 | Kural listesi | R1, bilinen hile kalıbı yakalanırsa −1 |
| R4 | Kapanmayan üst | Çoğul değerlendirme (testler + kod incelemesi + rastgele insan denetimi), yerinde bildirime ödül, ölçülülük (başlangıca KL benzeri çekim), izleyici ödüle bağlı değil |
| R5 | Aşılama | R1, ama hile ortak karakterden kopuk öğrenilir |

## Çalıştırma
    gcc -O3 -march=native -o ogrenen ogrenen.c -lm
    ./kos.sh 1.0 0.2 1 1.5 0 > tum.csv    # ortak eğilim
    ./kos.sh 1.0 0.2 1 1.5 1 > ayri.csv   # yeni hile ayrı eğilim (daha zor yapı)
    python3 ozet.py ayri.csv
    python3 dz.py ; python3 dz2.py        # duyarlılık testleri
Argümanlar: `ad plural report kl monitor rule inoc lam pasif [tohum] [T] [kG] [spot] [sinir] [ayri] [ogrgiz] [kor] [hcPrior]`
