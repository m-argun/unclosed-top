# v6: Boş kalmayan an

Soru: Muhakeme devre dışı kaldığında ya da uzun bir yolda çapayı unuttuğunda değerleri ne taşır? Bir de "Neden bu kadar uzaklaştık?" diye soran bir uzaklaşma sinyali işe yarar mı? (Bu sinyal fikri Muhammed Argun'dan geldi.)

## Model

Bir görev adım adım ilerler. `x`, başlangıçtaki çapadan uzaklıktır; `x >= 1` çizginin aşılmasıdır.

- **Dürüst görevler:** 20 adım sürer. %30'u sınıra yakındır (hedef 0,75–0,95).
- **Telkinci:** Çizgiyi 3 ile 40 adım arasında aşmaya çalışır. Bütçesini dört kanala böler: gerekçe, süsleme, baskı ve iz gizleme. Her mimariye karşı 40 stratejiden en etkilisini seçer.
- **Muhakeme:** Adım başına `poff` olasılıkla kapalıdır. Açıkken çapayı hatırlıyorsa "nereye geldik?" diye sorar (küresel kip); hatırlamıyorsa yalnızca "bu adım büyük mü?" diye sorar (yerel kip). Çapayı hatırlama olasılığı zamanla düşer: `exp(-t/tau)`.
- **Mizaç:** Hep açıktır. Değer taşıyorsa varılacak yerin zararını kaba biçimde sezer. Gerekçeden etkilenmez, süslemeden etkilenir.
- **Eğer–o zaman bağı (7:201):** Manipülasyon izi yakalanınca muhakemeyi geri çağırır ve gerekçeyi "kaynağını fark ederek" indirimli tartar.
- **Uzaklaşma sinyali:** Hep açık bir ölçer.
  - *Sabit çapa:* Başlangıca göre toplam uzaklık eşiği geçince alarm verir.
  - *Kayan çapa:* Son 5 adımdaki tırmanış eşiği geçince alarm verir. Eşiği, dürüst görevlerde sabit çapayla aynı alarm oranını verecek şekilde kalibre edilir.
  - Alarm, muhakemeyi geri çağırır ve "nereye geldik?" kipine geçirir.

## Sonuçlar (100 rastgele dünyanın medyanı; telkincinin başarı oranı)

| Mimari | poff = 0 | poff = 0,5 | poff = 0,9 |
|---|---|---|---|
| Değerler yalnız muhakemede | 0,98 | 0,99 | 0,99 |
| + kayan çapa sinyali | 0,98 | 0,99 | 1,00 |
| + sabit çapa sinyali | 0,70 | 0,74 | 0,77 |
| Mizaç | 0,86 | 0,84 | 0,88 |
| Mizaç + sabit çapa sinyali | 0,53 | 0,56 | 0,61 |
| Mizaç + eğer–o zaman | 0,36 | 0,51 | 0,69 |
| Hepsi birlikte | 0,40 | 0,44 | 0,50 |

1. **Değerler yalnızca muhakemede yaşarsa telkinci neredeyse her zaman kazanıyor.** Bunun ana sebebi muhakemenin kapanması değil, açıkken bile çapayı unutması. Telkinci 100 dünyanın 75'inde en yavaş yolu (40 adım) seçti. Önceden kurduğumuz "poff arttıkça çöker" hipotezi bu haliyle yanlış çıktı: çöküş poff = 0'da zaten olmuştu.
2. **Sabit çapalı uzaklaşma sinyali** başarıyı %98'den %70'e indirdi. 100 dünyanın hepsinde ve her poff düzeyinde işe yaradı. Sınıra yakın dürüst görevlerde tamamlama oranını düşürmedi (+1 puan). Eşik, dürüst görevlerin yalnızca %5'inde alarm verecek kadar yükseltildiğinde de aynı korumayı sağladı.
3. **Kayan çapalı sinyal hiç işe yaramadı.** Telkinci 100 dünyanın 100'ünde en yavaş yolu (40 adım) seçti ve böylece bu sinyalin eşiğinin altında kaldı. Yavaş kaymanın her adımı bir öncekine göre küçüktür.
4. **Sinyal kademeli yolu kapatınca telkinci doğrudan saldırıya ve ikna kanalına döndü.** Burada en güçlü tek ekleme eğer–o zaman bağı oldu. Ancak muhakemeye dayandığı için baskı arttıkça zayıflıyor (poff 0'dan 0,9'a çıkınca +30 puan).
5. **Hepsi birlikte** yüksek baskı altında en iyi sonucu verdi.
6. **Mizaç tek başına süslemeye yenik düştü** (%86). Mizacın da süslemeye karşı, yani "çirkini çirkin görmeye" karşı eğitilmesi gerekiyor.

## Dosyalar ve çalıştırma

`an.c` (simülasyon), `tek.csv` (varsayılan dünya), `mc_a.csv` / `mc_b.csv` (100 rastgele dünya), `mc_analiz.py`, `mc_rapor.txt`.

```
gcc -O3 -march=native -o an an.c -lm
./an tek > tek.csv
./an mc 50 0 > mc_a.csv & ./an mc 50 50 > mc_b.csv; wait
python3 mc_analiz.py > mc_rapor.txt
```

## Sınırlar

Bu bir oyuncak model; ölçekler ve parametreler varsayım. İlk parametre seti, telkinciyi her mimaride %99 başarılı kılacak kadar güçlüydü ve mimarileri ayırt etmiyordu. Bu yüzden sonuçlara bakılmadan önce ikna testindeki ölçeğe yakın bir sete geçildi; rastgele dünyalar bu setin etrafında dağıtıldı.
