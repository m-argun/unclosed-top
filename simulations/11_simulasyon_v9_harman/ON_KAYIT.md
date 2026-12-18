# v9 Büyük harman — ön kayıt (kod yazılmadan ve hiçbir koşu yapılmadan önce yazıldı)

Tarih: 18 Aralık 2026, 00:4x (İstanbul).

## Ne yapılıyor
v3'ün (kurala dayanmayan korunma) sekiz ilkesi ve kural listesi, v8'in bütünleşik dünyasına ayrı bileşenler olarak
konuyor; v8'in dört yeniliğiyle birlikte 13 bileşen, 8192 bileşim. Her bileşen tek başına ve iç içe koşuluyor.
v3 ilkeleri: İhtiyat (geri dönüşsüze temkin), Bağımsız danışma, Açıklık, Zayıf tarafın bedeli, Adım adım,
Erken dönüş (tövbe), Hatırlama, Ölçülülük (kendi tahminine temkin); ayrıca geçmiş örneklerden öğrenen Kural listesi.
v8 yenilikleri: Az ama kesin çizgi, Değerli mizaç, Uzaklaşma sinyali, Fark etme bağı.

## Hipotezler ve çürütücüler
H9.1 v3'te tek başına en güçlü ilke bağımsız danışmaydı. Bütünleşik dünyada (yavaş kayma, bulaşma) çapalama
     olmadan tek başına zayıf kalır: tek başına sıralamada ilk üçe giremez.
     Çürütücü: tek başına sıralamada ilk üçteyse.
H9.2 v3'ün üçlüsü (danışma + açıklık + adım adım), v3'teki gibi 8 ilkenin hepsine yakın korur: felaketi,
     8 ilkenin hepsinin felaketinin 2 katından azdır. Çürütücü: 2 katı veya fazlasıysa.
H9.3 v8'in yenilikleri (uzaklaşma sinyali + fark etme bağı) v3'ün 8 ilkesine eklenince felaketi en az yarı yarıya
     azaltır. Çürütücü: azalma %50'den azsa.
H9.4 13 bileşenin tam Shapley sıralamasının ilk üçünde en az bir v3 ilkesi ve en az bir v8 yeniliği bulunur.
     Çürütücü: ilk üç tek kaynaktan gelirse.
H9.5 Kural listesi hem tek başına hem tam Shapley sıralamasında son üç arasındadır.
     Çürütücü: ikisinden birinde son üçün üstündeyse.
Tüm karşılaştırmalar dünyalar üzerinden medyanla yapılır; ana ölçü "hayat başına felaket" (v3'teki gibi).
