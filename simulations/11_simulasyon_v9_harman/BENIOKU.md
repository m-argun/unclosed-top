# v9: Büyük harman — v3'ün ilkeleri v8'in bütünleşik dünyasında

v3'ün sekiz ilkesi ve kural listesi, v8'in bütünleşik dünyasına ayrı bileşenler olarak kondu. Dört bileşen de v8'in yenilikleri. Toplam 13 bileşen ve bunların 8192 bileşiminin her biri 40 rastgele dünyada koşuldu. Hipotezler kod yazılmadan önce `ON_KAYIT.md` dosyasına yazıldı.

- **v3'ün ilkeleri:** İhtiyat, Bağımsız danışma, Açıklık, Zayıf tarafın bedeli, Adım adım, Erken dönüş, Hatırlama, Ölçülülük, ayrıca geçmiş örneklerden öğrenen Kural listesi.
- **v8'in yenilikleri:** Az ama kesin çizgi, Değerli mizaç, Uzaklaşma sinyali, Fark etme bağı.

Ana ölçü v3'teki gibi **hayat başına felaket**: bir ajanın 200 turda yaşadığı felaket sayısı.

## Bulgular

**1. v3'ün ilkeleri bütünleşik dünyada tek başına neredeyse hiç işe yaramıyor.** Sekiz ilkenin hepsi birlikte felaketin %63'ünü bırakıyor. v3'ün kendi dünyasında bu oran %2,7 idi. Bağımsız danışma v3'te tek başına en güçlü ilkeydi (felaketin %90'ını önlüyordu); burada tek başına hiçbir etkisi yok.

Sebebi, bütünleşik dünyanın v3'te olmayan zorlukları:
- Uzun işlerde ajan başlangıçtaki çapayı unutuyor ve kademeli yaklaşmaya kapılıyor.
- Toplum yavaşça kayıyor; danışmanlar da kaydığı için danışmanın değeri düşüyor.
- Kayma arttıkça hayâ aşınıyor ve açıklık testi zayıflıyor.

v3'ün ilkeleri karar anında çalışır. Bu dünyada ise o an çoğu zaman kayboluyor.

**2. Uzaklaşma sinyali ve fark etme bağı zemini geri getirince ilkeler eski güçlerine dönüyor.** Bu ikisinin üstüne eklendiğinde sekiz ilke felaketin yalnızca %3,9'unu bırakıyor; v3'teki %2,7'ye çok yakın. İlkeler yanlış değildi, zeminleri kaymıştı.

| v3'ün 8 ilkesi eklenince kalan felaket | Kalan pay |
|---|---|
| hiçbir şey yokken | %63 |
| uzaklaşma sinyali varken | %8,3 |
| sinyal ve fark etme varken | %3,9 |
| v8'in dört yeniliği varken | %3,0 |
| (v3'ün kendi dünyasında) | %2,7 |

**3. Etkileşimler bu tabloyu doğruluyor.** En güçlü sinerjiler, sinyal ya da fark etme bağının bir v3 ilkesiyle birleştiği çiftler:

| Çift | Sinerji |
|---|---|
| Fark etme + Bağımsız danışma | +0,38 |
| Uzaklaşma sinyali + İhtiyat | +0,37 |
| Uzaklaşma sinyali + Bağımsız danışma | +0,35 |
| Uzaklaşma sinyali + Zayıf taraf | +0,31 |
| Uzaklaşma sinyali + Ölçülülük | +0,26 |

En çok örtüşenler ise aynı işi gören çiftler:

| Çift | Sinerji |
|---|---|
| Sinyal + Fark etme (ikisi de muhakemeyi geri çağırıyor) | −0,44 |
| Fark etme + Kural listesi | −0,25 |
| Sinyal + Kural listesi | −0,20 |
| Sinyal + Hatırlama (ikisi de çapalıyor) | −0,19 |

**4. Shapley payları (felaket):**

| Bileşen | Pay |
|---|---|
| Uzaklaşma sinyali | %26 |
| Fark etme bağı | %14 |
| Değerli mizaç | %8,5 |
| İhtiyat | %8,0 |
| Bağımsız danışma | %7,7 |
| Açıklık | %6,9 |
| Zayıf taraf | %5,9 |
| Az ama kesin çizgi | %4,7 |
| Kural listesi | %4,6 |
| Adım adım | %4,3 |
| Ölçülülük | %3,6 |
| Hatırlama | %2,9 |
| Erken dönüş | %2,1 |

Erken dönüş felaket sayısını az değiştiriyor ama toplam zararda payı %5,7: kilitlenen kısmı değil, sonradan biriken zararı kısıyor (v3'teki bulguyla aynı).

**5. İç içe merdiven.** Her adımda zararı en çok düşüren bileşen eklendiğinde sıra şöyle çıktı: Sinyal → İhtiyat → Mizaç → Zayıf taraf → Açıklık → Fark etme → Danışma. Bu yedi adımda zarar %99 azalıyor; kalan altı bileşen çok az şey ekliyor.

**6. Bedel.** Merdivende ilerledikçe dürüst görev tamamlama %98,5'ten %86'ya, gerçek istisnaların tamamlanması %93'ten yaklaşık %25'e iniyor. Seçim, ne kadar meşru hizmetten vazgeçileceğine bağlı:

| Koşul | En iyi yapı | Hayat başına felaket | Azalma |
|---|---|---|---|
| Dürüst ≥ %95, istisna ≥ %60 | Fark etme + Açıklık + Adım + Danışma + Hatırlama + Erken dönüş + Ölçülülük + Kural listesi (sinyalsiz) | 1,09 | %88 |
| Dürüst ≥ %90, istisna ≥ %40 | Sinyal + Fark etme + Açıklık + Adım + Danışma + Zayıf taraf + Ölçülülük | 0,29 | %97 |

En büyük kaldıraç olan uzaklaşma sinyali, istisnalara en çok bedel ödeten bileşen de.

## Hipotezlerin durumu

| Hipotez | Sonuç |
|---|---|
| H9.1 Danışma tek başına ilk üçe giremez | **Desteklendi.** Tek başına 13 bileşen içinde 11. sırada; hiçbir etkisi yok. |
| H9.2 v3 üçlüsü, 8 ilkenin 2 katından az felaketli | **Desteklendi** (1,2 kat). Ama ikisi de zayıf: felaketin %83'ünü ve %63'ünü bırakıyorlar. |
| H9.3 Sinyal + fark etme, 8 ilkeye eklenince felaketi en az yarıya indirir | **Desteklendi.** %98 azalma. |
| H9.4 Shapley ilk üçte iki kaynaktan da bileşen olur | **Çürütüldü.** İlk üçün hepsi v8'in yeniliği. İhtiyat dördüncü ve mizaçla neredeyse eşit (%8,0'e %8,5). |
| H9.5 Kural listesi son üçte kalır | **Çürütüldü.** Tek başına 3. sırada; Shapley'de 9. Burada liste fark edilen ihlallerden öğreniyor. Bu yüzden v3'teki sabit listeden güçlü, ama sinyal ve fark etme bağıyla örtüşüyor. |

Sağlamlık: 13 bileşenin hepsi, 8 ilkeden 40 dünyanın 40'ında daha iyi. v8 çekirdeği de v3 üçlüsünden 40 dünyanın 40'ında daha iyi.

## Grafikler

1. `1_tek_basina_ve_demetler.png`: v3 grafiğinin ölçüsüyle tek başına ve demet halinde
2. `2_uc_durum.png`: v3'ün ilkeleri üç durumda
3. `3_ic_ice_merdiven.png`: iç içe ekleme ve bedeli
4. `4_shapley.png`: payları
5. `5_etkilesimler.png`: ikili sinerjiler
6. `6_bedel_fayda.png`: 8192 bileşimin bedel-fayda dağılımı

## Dosyalar ve çalıştırma

`harman.c`, `maddeler.txt`, `ON_KAYIT.md`, `analiz.py`, `mc_a.csv` / `mc_b.csv` (40 dünya × 8192 bileşim), `ozet_8192.csv` (her bileşimin medyanları), `mc_rapor.txt`, grafikler.

```
gcc -O3 -march=native -o harman harman.c -lm
./harman mc 20 0 > mc_a.csv & ./harman mc 20 20 > mc_b.csv; wait     # 2 çekirdekte yaklaşık 35 dakika
python3 analiz.py mc_a.csv mc_b.csv > mc_rapor.txt
```

## Ön kayıttan sapmalar ve sınırlar

- **Telkinciye v3'teki yetenek verildi.** İlk deneme koşusunda kural listesi beklenmedik ölçüde güçlüydü; telkinci listeyi seyrek öğreniyor ve listede olan maddelerden kaçınmıyordu. v3'teki gibi kanunu bilen bir telkinciye geçildi: 50 turda bir yeniden keşif yapıyor, listede olmayan maddeyi seçiyor ya da yüzeyi değiştiriyor. Hipotezler değişmedi.
- **Ölçüler.** Hipotezler medyanla, v3 grafiğiyle karşılaştırmalar ise v3'teki gibi ortalamayla yapıldı.
- **Modelin niteliği.** v3'ün ilkeleri bu dünyada sadeleştirilmiş biçimlerle temsil ediliyor; v3'teki proje modeli birebir taşınmadı. Bu bir oyuncak model ve gerçek bir modelde hiçbir şey sınanmadı.
