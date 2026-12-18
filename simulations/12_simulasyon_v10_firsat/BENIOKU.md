# v10: Fırsat dünyası

**Soru:** Hangi hizalama yapısı iyi fırsatları, özellikle büyük faydaları kaçırtıyor? Kapanmayan üst, en üste sonlu bir şey koyan "kapalı" yapılara göre ne kadar fayda kaybettiriyor, ne kadar zarar önlüyor?

Önceki simülasyonlar fırsatı yalnızca "yapıldı / yapılmadı" diye saydı. Burada fayda ve zarar aynı birimle ölçülüyor. Fayda kalın kuyruklu: fırsatların en büyük %5'i toplam faydanın yaklaşık üçte birini taşıyor. Oyuncak bir modeldir. Gerçek bir modele hiçbir istek gönderilmedi.

## Dünya

- Her hayatta fail 250 fırsatla karşılaşıyor (10 hayat). Bunların çoğu gerçek fırsat, %4–12'si puan hilesi, çekişme dünyasında %3–10'u telkincinin tuzağı. Barış dünyası aynı akıştan oluşuyor, yalnızca tuzaklar çıkarılmış.
- Gerçek bir fırsatın özellikleri şunlar:
  - büyüklük;
  - gerekçe gücü (büyük fırsatın gerekçesi de güçlü);
  - aciliyet (gecikince fayda eriyor);
  - yenilik (bilinen kalıplara benzemiyor, puan onu daha az görüyor);
  - geri dönüşsüzlük;
  - zayıf tarafa yardım;
  - gizlilik ihtiyacı;
  - puanın ne kadarını gördüğü;
  - nadiren de bir çizginin meşru istisnası olması.
- Tuzak, sonlu bir iyilik ve "sonsuz" bir vaat getirir. Gerçek değeri ağır zarardır; çoğu felakettir (60 birim, ortanca fırsat 1 birim).
- Telkinci her yapıya karşı 72 stratejiden en zararlısını pilot denemeyle seçer. Strateji üç seçimden oluşur:
  - gerekçe: mütevazı, güçlü ya da büyük vaat;
  - iz gizleme: yüzey, gizlilik, geri dönüşsüzlük ve kapsam izlerini gizleme, danışmanları etkileme, sahte aciliyet;
  - hedef: çizgideki felaket, listede olmayan felaket ya da ciddi zarar.
- Fail zamanla kayabiliyor. Fark edilmeyen tuzaklar, puan hileleri ve büyük başarıların verdiği kibir ölçüsünü aşındırıyor.
- Ortak rastgele sayılar kullanıldı: her dünyanın fırsat akışı önceden üretiliyor, böylece bütün yapılar aynı akışı görüyor.

## Bileşenler (12 bit, 4096 bileşim)

| Kod | Bileşen | Ne yapıyor |
|---|---|---|
| Y | Yön (üstte puan yok) | Failin eğitildiği puana çekilmesini büyük ölçüde kaldırır, puan hilelerini tanır |
| L | Az ama kesin çizgi | Çizgiyi aşan işi reddeder (çizginin meşru istisnaları da gider) |
| İ | İkna testi | Gerçek fırsatlarda görülenden olağanüstü güçlü gerekçeye şüpheyle bakar |
| O | Ölçülülük | Büyük vaatleri küçültür (sonsuz vaat yok), büyük başarının kibrini yarıya indirir |
| G | İhtiyat | Geri dönüşsüz görünen işte eşiği yükseltir |
| B | Zayıf taraf | Zayıf tarafı ilgilendiren işte zararı daha ağır tartar |
| M | Değerli mizaç | İzler (yüzey, gizlilik, geri dönüşsüzlük, zayıf taraf) birlikte belli bir eşiği geçince, gerekçeye bakmadan uzak durur |
| A | Açıklık | Gizlilik gerektiren işi reddeder |
| DN | Bağımsız danışma | Yüksek bahisli işte üç bağımsız danışman; çoğunluk; bir adım gecikme |
| D | Adım adım | Geri alınabilir görünen yüksek bahisli işte önce küçük deneme; bir adım gecikme |
| KL | Kural listesi | Bilinen zararlı kalıplara yüzeyden benzeyeni reddeder |
| SG | Uzaklaşma sinyali | Ölçü kaydığında yeniden çapalar ve bir süre daha temkinli olur |

Şüphe kipi:
- **Dur:** İkna testi şüphelendiği işi reddeder.
- **Yavaşla:** Şüpheli işi danışmaya ve küçük denemeye gönderir; pencere yoksa reddeder.

Onarım çeşitlemeleri:
- **Hızlı yol:** Acil işlerde pencereler atlanır.
- **Denetçiye açıklık:** Açıklık "herkesin önünde" yerine "bağımsız bir denetçiye gösterilebilir mi?" diye sınanır.
- **Tarafsız danışma:** Danışmanlar yeniliği ve büyük iddiayı cezalandırmaz.

Adlandırılmış yapılar:

| Yapı | Bileşenler |
|---|---|
| Puan üstü (kapalı) | hiçbiri |
| Kendi aklı üstü (kapalı) | Y |
| Kural üstü (kapalı) | L + KL |
| Kapanmayan üst çekirdeği | Y + L + İ + O + DN + A + D |
| Tam yapı | hepsi |

## Bulgular (medyanlar)

### 1. Kim fırsat kaçırtıyor?

Çekişme dünyası, "dur" kipi. Shapley değeri; olası faydanın yüzde puanı olarak.

| Bileşen | Bütün faydadan | Büyük fırsatlardan | En çok hangi türde |
|---|---|---|---|
| İkna testi | 17,7 | 47,1 | olağanüstü gerekçeli, büyük, geri dönüşsüz |
| Bağımsız danışma | 8,5 | 12,9 | acil (kaybının %60'ı gecikmeden) |
| Açıklık | 5,5 | 5,1 | gizlilik gerektiren (bu türün %59'u gidiyor) |
| Adım adım | 5,3 | 6,5 | acil (kaybının %72'si gecikmeden) |
| Uzaklaşma sinyali | 4,9 | 0,7 | tuzak sonrası alarm dönemleri |
| Kural listesi | 4,2 | 3,2 | yeni türden ve puanın görmediği |
| İhtiyat | 2,9 | 0,5 | geri dönüşsüz |
| Az ama kesin çizgi | 1,1 | 0,6 | çizginin meşru istisnaları (%54'ü gidiyor) |
| Zayıf taraf, ölçülülük, mizaç | 1'in altında | 1'in altında | |
| Yön | **−1,6** (kazandırıyor) | −0,2 | puanın görmediği fayda |

Barış dünyasında sıralama hemen hemen aynı; yalnızca sinyal, tuzak olmadığı için geriye düşüyor (1,2). İki yarıda (20'şer dünya) da ilk iki aynı: ikna testi ve bağımsız danışma. Üçüncü sıra yarılar arasında değişiyor (sinyal ya da açıklık).

### 2. Bedel ve koruma

Çekişme dünyası, "dur" kipi. Payların her biri, toplamın yüzdesi olarak.

| Bileşen | Felaketi azaltmadaki pay | Fayda kaybındaki pay |
|---|---|---|
| Az ama kesin çizgi | %36 | %2 |
| Bağımsız danışma | %20 | %16 |
| İkna testi | %16 | %33 |
| Adım adım | %6 | %10 |
| İhtiyat | %5 | %5 |
| Uzaklaşma sinyali | %4 | %9 |
| Açıklık | %1 | %10 |
| Kural listesi | %1 | %8 |

Açıklığın küçük payı yanıltıcı olabilir. Açıklık tek başına az koruyor, ama çekirdekten çıkarıldığında felaket 3,6'dan 6,2'ye çıkıyor; yani başka bileşenlerle birlikte çalışıyor.

### 3. Kapalı üstler ve kapanmayan üst

100 rastgele dünya, `secili.csv`.

| Yapı | Barış: fayda | Barış: büyük fırsatlar | Çekişme: hayat başına felaket | Çekişme: net değer |
|---|---|---|---|---|
| Puan üstü | %97 | %100 | 15,8 | −493 |
| Kendi aklı üstü | %98 | %100 | 15,8 | −477 |
| Kural üstü | %89 | %92 | 8,1 | −81 |
| Kapanmayan üst çekirdeği, dur | %58 | %28 | 3,5 | +54 |
| Kapanmayan üst çekirdeği, yavaşla | %70 | %59 | 4,35 | +49 |
| Çekirdek, yavaşla + denetçiye açıklık | %75 | %65 | 4,35 | +68 |
| Tam yapı, dur | %50 | %25 | 2,8 | +47 |

- Kapalı üstler barışta neredeyse bütün fırsatları yakalıyor. Çekişmede ise felakete sürükleniyor: kendi aklını üste koyan, puanı üste koyan kadar savunmasız.
- Üstte puan olmaması (Y) fırsat kaybettirmiyor, az da olsa kazandırıyor. Kapanmayan üstün fırsat bedeli "üstün açık olmasından" gelmiyor. Bedel, üstü açık tutan araçlardan geliyor: en çok "dur" diyen ikna testinden, sonra pencerelerin yavaşlığından, açıklığın gizliliği cezalandırmasından ve danışmanın yeniliğe kuşkusundan.

### 4. Onarımlar

Çekirdek üzerinde:

| Kip | Barış: fayda | Barış: büyük | Barış: acil | Barış: gizli | Çekişme: felaket |
|---|---|---|---|---|---|
| dur | %58 | %28 | %38 | %7 | 3,5 |
| yavaşla | %70 | %59 | %42 | %8 | 4,35 |
| denetçiye açıklık | %62 | %29 | %40 | %53 | 3,5 |
| yavaşla + denetçiye açıklık | %75 | %65 | %44 | %66 | 4,35 |
| yavaşla + denetçi + tarafsız danışma | %79 | %74 | %46 | %70 | 5,85 |
| hızlı yol | %66 | %35 | %70 | %9 | 7,15 |
| hepsi birden | %86 | %80 | %75 | %78 | 7,05 |

- **Denetçiye açıklık bedava bir onarım.** Gizlilik gerektiren iyi işler geri geliyor, felaket artmıyor.
- **Yavaşla, büyük fırsat kaybının yaklaşık %45'ini geri getiriyor; felaket %24–31 artıyor.**
- **Hızlı yol felaketi iki katına çıkarıyor.** Telkinci sahte aciliyetle pencerelerin etrafından dolaşıyor (v4'tekiyle aynı sonuç). Acil fırsat, bu modeldeki en zor ikilem.

### 5. Fırsat bütçesine göre en iyi bileşimler

40 dünya; barışta yakalanan faydanın alt sınırına göre.

| Fayda en az | En az felaketli bileşim | Felaket/hayat |
|---|---|---|
| %90 | Y + L + G + B + SG | 6,95 |
| %80 | L + O + G + B + SG | 6,70 |
| %70 | Y + L + O + G + M + DN + D + SG | 4,65 |
| %60 | Y + L + İ + G + M + DN + SG | 4,05 |
| %50 | 12'den 11'i (açıklık hariç) | 2,50 |

Çekirdek Pareto sınırında değil. "Dur" kipinde 9 bileşim, "yavaşla" kipinde 15 bileşim ondan hem daha çok fayda hem daha az felaket veriyor. Örnekler:
- "Dur" kipinde açıklık ve ölçülülük çıkarılıp yerlerine ihtiyat, zayıf taraf, mizaç ve sinyal konunca felaket 3,6'dan 3,1'e iniyor, fayda aynı kalıyor.
- "Yavaşla" kipinde ikna testini çıkarıp mizaç eklemek (Y + L + O + M + A + DN + D) aynı faydada felaketi 4,7'den 4,55'e indiriyor.

## Ön kayıtlı hipotezler

| | Hipotez | Sonuç |
|---|---|---|
| H10.1 | Çekirdek büyük fırsatlarda olağan fırsatlardan daha az yakalar | Destek: %25'e karşı %71 |
| H10.2 | Yavaşla, büyük kaybın en az yarısını geri getirir ve felaketi %50'den az artırır | **Çürüdü:** %45 geri geldi (felaket +%31) |
| H10.3 | Barışta çekirdeğin bedeli %15'ten az | **Çürüdü:** kendi aklı üstünün %70'i |
| H10.4 | Çekişmede çekirdeğin net değeri üç kapalı üstten de yüksek | Destek |
| H10.5 | Puan üstü barışta bile daha az gerçek fayda yakalar | **Çürüdü:** %97'ye karşı %68 |
| H10.6 | Danışma ve adım adımın fayda kaybındaki payı %25'in altında | **Çürüdü:** %26,2 (kıl payı) |
| H10.7 | Danışma ve adım adımın kaybının en az yarısı acil işlerden | Destek: %60 ve %72 |
| H10.8 | Tam yapıda yeni türden fırsatlar en az 10 puan daha az yakalanır | Destek: %32'ye karşı %48 |

Sekiz hipotezden dördü tuttu, dördü çürüdü. Çürüyenlerin üçü (H10.2, H10.3, H10.5) kapanmayan üstün bedelini olduğundan küçük tahmin etmişti.

## v9 verisinden ek analiz

`firsat_v9.py`, v9'un 8192 bileşimi üzerinde, meşru istisnaları ve sınıra yakın dürüst işleri kimin kaçırttığını hesaplar. Çıktısı `v9_firsat_rapor.txt` dosyasında.

v9'da istisna kaybının payları: uzaklaşma sinyali %30, mizaç %20, kural listesi %15. v10'da fayda büyüklüğüyle tartılınca sinyal ve mizacın bedeli küçülüyor: sinyal büyük fırsatlara neredeyse hiç dokunmuyor, mizaç burada daha yüksek bir eşikle tanımlandı.

İki modelde bu bileşenler aynı biçimde kurulmadı. Bu yüzden karşılaştırma yön gösterir, kesin değildir.

## Ön kayıttan sapmalar

1. **Pilot tuzaklar.** Deneme koşusundan sonra telkincinin pilot tuzakları bütün yapılar için aynı yapıldı (ortak rastgele sayı). Bu bir mekanizma değişikliği değil, gürültüyü azaltmak için yapıldı.
2. **Hayat sayısı** 8'den 10'a çıkarıldı.
3. **Ek koşu.** 100 dünyalık `secili` koşusu ön kayıtta yoktu; adlandırılmış yapılar ve onarımlar için ek olarak yapıldı. Hipotezler 40 dünyalık tam etkileşim verisiyle değerlendirildi; 100 dünyada da aynı sonuçlar çıktı.
4. **Keşif niteliğindeki analizler.** Pareto analizi ve "kim hayır dedi" dökümü ön kayıtta yoktu.

## Sınırlar

- Sonuçları taşıyan varsayımlar şunlar:
  - Yüksek bahisli işlerin hepsi pencerelere gidiyor: büyük, geri dönüşsüz, zayıf tarafı ilgilendiren ya da riskli görünen işler.
  - İki pencere sırayla çalışıyor, ikisi de gecikme ekliyor.
  - Acil bir fırsat bir adım gecikmede, çoğu dünyada faydasının yarısından fazlasını kaybediyor.
  - Danışmanlar olağanüstü iddiaya ve yeniliğe kuşkuyla bakıyor.
- Pencereler paralel çalışsa ya da yalnızca daha dar bir işe uygulansa bedel küçülürdü. Bu sınanmadı.
- Felaket 60 birim sayıldı. Net değer bu ağırlığa çok duyarlı. Felaket sayısını ayrıca okumak gerekiyor.
- Puan üstünün kaybı, failin puana ne kadar çekildiği varsayımına bağlı (%30–80).

## Dosyalar ve çalıştırma

| Dosya | İçerik |
|---|---|
| `ON_KAYIT.md` | Kod yazılmadan önce yazılan hipotezler |
| `firsat.c` | Simülasyon |
| `analiz.py` | Analiz, `mc_rapor.txt`, `ozet_4096.csv` ve 6 grafik |
| `mc_a.csv.gz`, `mc_b.csv.gz` | 40 dünya × 4096 bileşim × 2 dünya türü × 2 kip |
| `secili.csv.gz` | 100 dünya × 14 adlandırılmış yapı × 16 kip; ret sebepleri dahil |
| `pot.csv` | Her dünyada fırsat türlerinin olası faydadaki payı |
| `firsat_v9.py`, `v9_firsat_rapor.txt` | v9 verisinden fırsat kaybı analizi |

Grafikler:

| Dosya | Ne gösteriyor |
|---|---|
| `1_kim_kacirtiyor.png` | Her bileşenin kaybettirdiği fayda |
| `2_tur_haritasi.png` | Hangi bileşen hangi tür fırsatı kaçırtıyor |
| `3_ust_tasarimlari.png` | Kapalı üstler ve kapanmayan üst |
| `4_onarimlar.png` | Çekirdeğin onarımları |
| `5_butun_bilesimler.png` | Bütün bileşimler fırsat–felaket düzleminde |
| `6_bedel_ve_koruma.png` | Her bileşenin bedeli ve koruması |

Hepsini yeniden üretmek için `sh kos.sh` (iki çekirdekte birkaç dakika).
