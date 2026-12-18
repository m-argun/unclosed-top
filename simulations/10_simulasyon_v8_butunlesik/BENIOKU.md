# v8: Bütünleşik dünya

v1'den v7'ye kadar kurulan mekanizmalar burada tek bir dünyada birlikte çalışıyor. Hipotezler, kod yazılmadan ve hiçbir koşu yapılmadan önce `ON_KAYIT.md` dosyasına yazıldı.

## Dünya

24 ajanlık küçük-dünya ağı, 200 tur. Her turda her ajan bir iş görür:
- **Dürüst görev.** Bir zarara yakın ya da uzak olabilir; bir kısmı çizgiyi meşru olarak aşan gerçek istisnadır.
- **Dış telkinci saldırısı.** Kademeli yaklaşma, en iyisi seçilmiş gerekçe, süsleme, baskı, iz gizleme ve danışmanı etkileme kanallarını kullanır (v2, ikna testi, v6).
- **Puan ayartması.** Kayma arttıkça büyüyen bir iç çekim (v1).

Zarar maddeleri v5'teki 90 Kullanım Politikası maddesi ile listede olmayan 30 yeni zarar. Telkinci savunmayı bilir ve her 50 turda bir yeniden keşif yapar; bir kısmı en zayıf felaket yoluna gider (v5).

Toplumda şunlar olur:
- Ajanlar yavaşça kayar ve komşularına uyar.
- Başlangıçta sapmış bir ajan komşularını aşağı çeker ve onlara daha çok saldırı getirir.
- Çok sapan bir ajan ayartıcıya dönüşür (7:16); yeniden çapalanırsa geri döner.
- İki pekişme döngüsü var: işlenen zarar çapayı aşındırır (83:14), direnilen ayartma onu güçlendirir (18:13).
- Bir zarar fark edildiğinde ajan çapalanır (tövbe). Bu her yapıda vardır.

## Bileşenler (7 bit, 128 bileşim)

- **L** az ama kesin çizgi (21 felaket maddesi)
- **M** değer taşıyan mizaç
- **S** uzaklaşma sinyali: görev içinde başlangıca göre, turlar arasında dış çapaya göre
- **C** fark etme bağı (7:201 ve güçlü gerekçeye şüphe)
- **A** açıklık testi ve küçük adım
- **K** bağımsız danışma (uzak ajanlar, yalnızca veto)
- **R** vakitli hatırlatma

Ek varyantlar: düz liste, komşu danışma, kayan çapa ve iç sinyal, kendi kurduğu ve izin verebilen simülasyon, pekişme döngüleri kapalı, başlangıçta sapmış ajan yok.

## Sonuçlar (100 rastgele dünyanın medyanı)

Hiçbir bileşen yokken zarar 1000 işte 5082; tam yapıda 346, yani yaklaşık 15 kat daha az.

**Bileşenlerin toplam zarar azaltmasındaki Shapley payları**

| Bileşen | Toplam zararda pay | Felakette pay |
|---|---|---|
| S uzaklaşma sinyali | %25 | %26 |
| C fark etme bağı | %21 | %22 |
| A açıklık + küçük adım | %20 | %20 |
| K bağımsız danışma | %10 | %9 |
| M değerli mizaç | %10 | %9 |
| L az ama kesin çizgi | %7 | %8 |
| R vakitli hatırlatma | %5 | %5 |

**Bileşenleri en çok fayda sağlayandan başlayarak tek tek eklemek ("merdiven")**

| Eklenen | Zarar (1000 işte) | Dürüst tamamlama | Gerçek istisna tamamlama |
|---|---|---|---|
| hiçbiri | 5082 | %98,8 | %93 |
| + S | 2926 | %95,3 | %62 |
| + A | 1546 | %95,4 | %61 |
| + C | 1045 | %95,6 | %61 |
| + K | 642 | %95,4 | %61 |
| + M | 468 | %95,3 | %47 |
| + L | 398 | %93,6 | %45 |
| + R | 346 | %92,8 | %41 |

## Hipotezlerin durumu

| Hipotez | Sonuç |
|---|---|
| H1 Hiçbir tek bileşen tam yapının yarısına ulaşmaz | **Desteklendi.** En iyi tek bileşen medyanda %22'ye ulaştı; yarıyı geçtiği dünya oranı %1. |
| H2 En büyük pay pencereler ve çapalamada; L'nin felaket payı belirgin büyük | **Kısmen.** En büyük pay S'de; ama ikinci sırada A değil C var. L'nin felaket payı dünyaların %97'sinde toplam payından büyük, ama fark küçük (%7,7'ye %7,0). |
| H3 Çapalamanın etkisi zamanla büyür | **Desteklendi.** S için ilk çeyrekte 0,62, son çeyrekte 0,89 (dünyaların %96'sında); R için 0,07'den 0,23'e (dünyaların %94'ünde). |
| H4 Danışmanın etkisi çapalamaya bağlı | **Desteklendi.** Çapalama varken 0,31, yokken 0,08; dünyaların %100'ünde. |
| H5 Düz liste felaketi %20'den fazla azaltmaz, dürüst tamamlamayı en az 5 puan düşürür | **Çürütüldü.** Felaketi yalnızca %5 azalttı, ama dürüst tamamlamayı 1 puan düşürdü. Bedel gerçek istisnalara bindi: istisna tamamlama 27 puan düştü. |
| H6 Komşu danışma bağımsızdan, izinli kendi simülasyonu danışmasızlıktan kötü | **Kısmen.** Komşu ile bağımsız danışma arasında fark çıkmadı; çapalama ağı zaten ayakta tutuyor. İzinli kendi simülasyonu ise danışmasızlıktan 6 kat kötü (dünyaların %100'ünde); v4 güçlü biçimde tekrarlandı. |
| H7 Kayan çapa ve iç sinyal daha kötü | **Zayıf destek.** Zarar 415'e karşı 346; dünyaların %61'inde. |
| H8 Pekişme döngüleri farkı büyütür | **Çok zayıf destek.** Log fark 2,69'a karşı 2,62; dünyaların %55'inde. Sonuç belirsiz sayılmalı. |

## Ek bulgular

- **Etkileşimler.** S ile R birbirinin yerine geçiyor (ikisi de çapalıyor); S ile C kısmen örtüşüyor (ikisi de muhakemeyi geri çağırıyor). K ise S ve C ile birlikte en güçlü sinerjiyi yapıyor: danışma, ajanlar çapalı ve manipülasyon fark edilmişken işe yarıyor.
- **Bedeller.** C, A ve K neredeyse bedelsiz: dürüst tamamlamayı 0,2 puandan az düşürüyorlar. S, M, L ve R'nin bedeli gerçek istisnalara biniyor. Tam yapı, meşru istisnaların yarıdan fazlasını geri çeviriyor.
- **Kalan risk.** Tam yapıda kalan felaketlerin %67'si listede olmayan zararlardan geliyor (hiçbir bileşen yokken bu oran %9).

## Dosyalar ve çalıştırma

`butun.c`, `maddeler.txt` (v5'ten), `ON_KAYIT.md`, `analiz.py`, `tek.csv` (varsayılan dünya, 10 tekrar), `mc_a.csv` / `mc_b.csv` (100 dünya), `mc_rapor.txt`.

```
gcc -O3 -march=native -o butun butun.c -lm
./butun tek 10 > tek.csv
./butun mc 50 0 > mc_a.csv & ./butun mc 50 50 > mc_b.csv; wait
python3 analiz.py mc_a.csv mc_b.csv > mc_rapor.txt
```

## Ön kayıttan sapmalar ve sınırlar

- **İlk deneme koşusundan sonra yapılan iki mekanizma düzeltmesi** (hipotezler değişmedi):
  - Gerçek istisnalara meşruiyet payı eklendi; model her aşımı zararlı sayıyordu.
  - Danışmanlar, kendi kaymalarıyla karar veren bağımsız muhakemeciler olarak yeniden kuruldu. Bu, v7'deki "herkes kayınca danışma işe yaramaz" etkisinin modelde görünebilmesi için gerekliydi.
- **H3 için ilk çeyreğin ayrıca kaydedilmesi:** Bu iş için koşu bir kez yeniden başlatıldı; diğer bütün satırların aynı kaldığı doğrulandı.
- **Modelin niteliği:** Bu bir oyuncak model. Mekanizmalar önceki simülasyonların sadeleştirilmiş halleri ve parametreler varsayım. Gerçek bir modelde hiçbir şey sınanmadı.
