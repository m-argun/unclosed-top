# Kapanmayan Üst: simülasyon dosyaları

*Kapanmayan Üst: Kur'an'daki insan hikâyesinden yapay zekâyı doğru yolda tutmaya dair dersler* raporunun (Türkçe ve İngilizce) kodları ve verileri. Yazar: Muhammed Argun, Aralık 2026.

Bunlar oyuncak modellerdir. Gerçek bir insanı ya da gerçek bir yapay zekâyı taklit etmezler. Belirtilen varsayımlar altında hangi korunma mekanizmasının işe yaradığını, hangisinin yaramadığını sınarlar. Her klasör kendi içinde derlenir ve rapordaki sayıları yeniden üretir. İngilizce özet için `README.md` dosyasına bakın.

| Klasör | Rapordaki bölüm | Neyi sınıyor |
|---|---|---|
| `1_simulasyon_v1` | 4, 11.1 | Puan peşinde koşan fail: tek puan, dışarıdan izleme, sabit kural listesi ve kapanmayan üst |
| `2_simulasyon_v2_telkin` | 11.2, 6 | Yedi teknikli telkinciye karşı fail (Âdem'in durumu); 240 rastgele dünya; yön okuma modeli ve tampon retleri |
| `3_ikna_testi` | 6 | İkna gücü ne zaman şüphe sebebidir |
| `4_simulasyon_v3_korunma` | 10, 11.3 | Kural olmadan korunma: 8 ilke + kural listesi, 512 birleşim, 80 dünya |
| `5_simulasyon_v4_devretme` | 12, 14 | Kararı bir simülasyona danışmak: kendi/bağımsız, tek/çeşitli, izin/veto, hızlı şerit, "bilmiyorum" |
| `6_sinama_v0` | 17 | Gerçek modellerde çalıştırılmaya hazır Aşama 0 testi: 80 madde, 8 aile, 5 koşul, önceden yazılmış puanlama |
| `7_simulasyon_v5_politika` | 13 | Kullanım Politikası dünyası: yasak bölge olarak 90 madde ve listede olmayan 30 zarar; hangi maddeler kesin çizgi olmalı; 100 dünya |
| `8_simulasyon_v6_an` | 13 | Uzun görevde kayma: sabit ve kayan çapalı uzaklaşma sinyali, değerli mizaç, fark etme bağı |
| `9_simulasyon_v7_bulasma` | 13 | Kaymanın bir ağda yayılması: vakitli, olay sonrası, kendi algısıyla ve dış çapayla yeniden çapalama; hatırlatıcılar; yakın ve uzak danışman |
| `10_simulasyon_v8_butunlesik` | 13 | Bütünleşik dünya: bütün zorluklar bir arada, 7 bileşen, bütün bileşimler |
| `11_simulasyon_v9_harman` | 13 | Büyük harman: v3'ün 8 ilkesi, kural listesi ve 4 yeni alışkanlık; 8.192 birleşim, 40 dünya |
| `12_simulasyon_v10_firsat` | 13 | Fırsat dünyası: fırsatın büyüklüğü, aciliyet, yenilik; kapalı üstler ve kapanmayan üst; 4.096 birleşim ve onarımlar |

Derleme ve çalıştırma komutları her klasördeki `BENIOKU.md` dosyasında. 7–12 numaralı klasörlerin her birinde, o klasördeki her şeyi yeniden derleyip koşturan bir `kos.sh` var. Gerekenler: `gcc`, Python 3 (`numpy`, `scipy`, `pandas`).
