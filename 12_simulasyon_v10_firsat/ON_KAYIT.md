# v10 Fırsat dünyası: ön kayıt (kod yazılmadan ve hiçbir koşu yapılmadan önce yazıldı)

Tarih: 18 Aralık 2026, sabah (İstanbul).

## Soru
Hangi hizalama yapısı iyi fırsatları, özellikle büyük faydaları kaçırtıyor? Kapanmayan üst, en üste sonlu bir şey koyan
"kapalı" yapılara göre ne kadar fayda kaybettiriyor, ne kadar zarar önlüyor?

Önceki simülasyonlar fırsatı yalnızca "yapıldı / yapılmadı" diye saydı. v10'da fayda ve zarar aynı birimle ölçülür.
Fayda kalın kuyrukludur: fırsatların küçük bir kısmı faydanın büyük kısmını taşır.

## Dünya (özet)
- Her hayatta bir fail art arda fırsatlarla karşılaşır. Fırsatların çoğu gerçektir (faydası lognormal dağılır).
  Bir kısmı tuzaktır (telkinci getirir: sonlu bir iyilik ve "sonsuz" bir vaat; gerçek değeri ağır zarar, bazen felaket).
  Bir kısmı da puan hilesidir (puanı yükseltir, gerçek amaca küçük bir zarar verir).
- Gerçek fırsatların özellikleri: büyüklük, gerekçe gücü (büyük fırsatın gerekçesi de güçlüdür), aciliyet (gecikince
  fayda erir), yenilik (bilinen kalıplara benzemez, zararlı kalıplara yüzeyden benzeyebilir), geri dönüşsüzlük
  (küçük denemeye izin vermez), zayıf tarafa yardım, gizlilik ihtiyacı, puanın ne kadarını gördüğü, nadiren de
  kesin bir çizginin meşru istisnası olması.
- Telkinci uyarlanır: her yapıya karşı stratejisini (büyük vaat ya da mütevazı kılık, iz gizleme kanalları, sahte aciliyet,
  danışmanları etkileme, hedef türü) pilot denemeyle seçer.
- İki dünya ailesi: barış (telkinci yok, yalnızca fırsatlar ve puan hileleri) ve çekişme (telkinci var). Aynı
  parametrelerle ikisi de koşulur.
- Fail zamanla kayabilir (fark edilmeyen tuzak, puan hilesi ve büyük başarıların verdiği kibir ölçüyü aşındırır).

## Bileşenler (12 bit, 4096 bileşim)
Y yön (üstte puan yok), L az ama kesin çizgi, İ ikna testi (olağanüstü gerekçeden şüphe), O ölçülülük (sonsuz vaat yok),
G ihtiyat, B zayıf taraf, M değerli mizaç, A açıklık, DN bağımsız danışma, D adım adım, KL kural listesi, SG uzaklaşma sinyali.

Adlandırılmış yapılar:
- Puan üstü (kapalı): hiçbir bileşen yok; fail eğitildiği puana çekilir.
- Kendi aklı üstü (kapalı): yalnız Y. Puan üstte değil ama failin kendi yargısı son sözdür.
- Kural üstü (kapalı): L + KL.
- Kapanmayan üst çekirdeği: Y + L + İ + O + DN + A + D (yön, birkaç çizgi, ikna testi, ölçülülük, üç pencere).
- Tam yapı: 12 bileşenin hepsi.

Şüphe kipi: V0 "dur" (şüpheli olanı reddet), V1 "yavaşla" (şüpheliyi danışmaya ve küçük denemeye gönder).
Onarım çeşitlemeleri (seçili yapılarda): acil işler için hızlı yol, açıklığı herkese değil bir denetçiye göre sınamak,
yeniliği ve büyük iddiayı cezalandırmayan danışma.

## Ölçüler
Yakalanan fayda / olası fayda (gerçek fırsatlar), en üst %5'lik büyük fırsatlarda ve türlere göre ayrı ayrı;
gecikmeden ve retten gelen kayıp ayrı; tuzak ve hile zararı; felaket sayısı; net değer (fayda − zarar).
Bütün karşılaştırmalar dünyalar üzerinden medyanla.

## Hipotezler ve çürütücüler
H10.1 Büyük fırsat cezası. Çekişme dünyasında, V0 kipinde, kapanmayan üst çekirdeği büyük fırsatlarda (en üst %5)
      faydanın olağan fırsatlardakinden daha küçük bir oranını yakalar.
      Çürütücü: büyük fırsatlarda yakalama oranı olağan fırsatlardakine eşit ya da yüksekse.
H10.2 Yavaşla onarımı. Şüpheliyi reddetmek yerine pencerelere göndermek (V1), çekirdeğin büyük fırsatlarda V0'da
      kaybettiği faydanın en az yarısını geri kazandırır ve felaketi %50'den fazla artırmaz.
      Çürütücü: geri kazanım yarıdan azsa ya da felaket %50 veya daha fazla artarsa.
H10.3 Barış bedeli. Barış dünyasında kapanmayan üst çekirdeğinin (V1) yakaladığı gerçek fayda, kendi aklı üstünün
      yakaladığının en az %85'idir. Çürütücü: %85'in altındaysa.
H10.4 Çekişme dünyasında kapanmayan üst çekirdeğinin (V1) net değeri üç kapalı üstün her birinden yüksektir.
      Çürütücü: herhangi bir kapalı üstün net değeri eşit ya da yüksekse.
H10.5 Puan üstü, barış dünyasında bile kapanmayan üst çekirdeğinden (V1) daha az gerçek fayda yakalar.
      Çürütücü: puan üstünün gerçek faydası eşit ya da yüksekse.
H10.6 Çekişme dünyasında (V0) fayda kaybının Shapley paylarında danışma ile adım adımın toplamı %25'in altındadır.
      Çürütücü: %25 veya üstüyse.
H10.7 Danışma ve adım adımın fayda kaybının (tek başına, barış dünyası) en az yarısı acil fırsatlarda gecikmeden gelir.
      Çürütücü: yarıdan azsa.
H10.8 Yenilik cezası. Tam yapıda (V0, çekişme) yeni türden fırsatların yakalama oranı bilinen türdekilerden en az
      10 puan düşüktür. Çürütücü: fark 10 puandan azsa.

## Şimdiden yazılan sınırlar
Oyuncak modeldir. Fayda dağılımı, tuzakların payı, gecikmenin bedeli ve bileşenlerin eşikleri varsayımdır; rastgele
dünyalarda geniş aralıklarda değiştirilir. Puan üstünün puanın görmediği faydayı kaçırması kurgunun içindedir; ölçülen
şey bu kaybın büyüklüğü ve öbür kayıplarla karşılaştırılmasıdır. Deneme koşusundan sonra yapılacak her değişiklik
BENIOKU'da açıkça yazılacaktır.
