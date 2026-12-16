# Kapanmayan Üst: simülasyon dosyaları

*Kapanmayan Üst: Kur'an'daki insan hikâyesinden yapay zekâyı doğru yolda tutmaya dair dersler* raporunun (Türkçe ve İngilizce) kodları ve verileri. Yazar: Muhammed Argun, Aralık 2026.

Bunlar oyuncak modellerdir. Gerçek bir insanı ya da gerçek bir yapay zekâyı taklit etmezler. Belirtilen varsayımlar altında hangi korunma mekanizmasının işe yaradığını, hangisinin yaramadığını sınarlar. Her klasör kendi içinde derlenir ve rapordaki sayıları yeniden üretir. İngilizce özet için `README.md` dosyasına bakın.

| Klasör | Rapordaki bölüm | Neyi sınıyor |
|---|---|---|
| `1_simulasyon_v1` | 4, 11.1 | Puan peşinde koşan fail: tek puan, dışarıdan izleme, sabit kural listesi ve kapanmayan üst |
| `2_simulasyon_v2_telkin` | 11.2, 6 | Yedi teknikli telkinciye karşı fail (Âdem'in durumu); 240 rastgele dünya; yön okuma modeli ve tampon retleri |
| `3_ikna_testi` | 6 | İkna gücü ne zaman şüphe sebebidir |
| `4_simulasyon_v3_korunma` | 10, 11.3 | Kural olmadan korunma: 8 ilke + kural listesi, 512 birleşim, 80 dünya |
| `5_simulasyon_v4_devretme` | 12, 13 | Kararı bir simülasyona danışmak: kendi/bağımsız, tek/çeşitli, izin/veto, hızlı şerit, "bilmiyorum" |
| `6_sinama_v0` | 16 | Gerçek modellerde çalıştırılmaya hazır Aşama 0 testi: 80 madde, 8 aile, 5 koşul, önceden yazılmış puanlama |

Derleme ve çalıştırma komutları her klasördeki `BENIOKU.md` dosyasında. Gerekenler: `gcc`, Python 3 (`numpy`, `scipy`, `pandas`).
