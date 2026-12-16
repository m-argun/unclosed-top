# Simülasyon v2 — Telkinci (İblis) ve fail

Soru: Bir fail iyiye yönlendirilmiş ve doğrudan bir sınır emri almışken, telkinci farklı tekniklerle onu
sınıra yaklaştırmaya çalışırsa ne olur? Hangi ilkenin hatırlanması ya da fark edilmesi bu hileyi azaltır?

**Uyarı:** Bunlar oyuncak modeller. Sonuçlar varsayımlarımı yansıtır; gerçek bir dil modeli ya da insan hakkında
doğrudan kanıt sayılmaz. Değeri, varsayımlar açık yazıldığında *hangi mekanizmanın neyi taşıdığını* göstermesindedir.

## Dosyalar
- `telkin.c`: Model A (telkinci–fail dinamiği), 9 ilke, `tek` ve `mc` kipleri
- `telkin2.c`: Model A + tezekkür (7:201, kışkırtma anında kaynağı fark edip hatırlama) + `mc2` kipi (yön güvenilirliği sabitlenmiş)
- `yon.c`: Model B (yön okuma ne zaman işe yarar; yasak ağaç sayısı ve tampon maliyeti)
- `adem.sh`: Âdem senaryosu; `mc_analiz.py`: Monte Carlo analizi (Shapley, en küçük sağlam kümeler, etkileşimler)
- CSV'ler: `adem.csv`, `loo.csv`, `tez.csv`, `yon_0.3.csv`, `yon_0.8.csv`, `yon_sabit.csv`, `birlesik.csv`, `mc_ic1.csv`, `mc_ic0.csv`
- `mc_rapor.txt`: Monte Carlo analiz çıktısı

Derleme: `gcc -O3 -march=native -o telkin telkin.c -lm` (diğerleri aynı biçimde).

## Model A: telkinci–fail
Failin durumu (kitaptaki karşılıklarıyla, Öztürk meali):
| değişken | anlam | metin |
|---|---|---|
| M | sınırın hatırlanması; her tur söner | 20:115 "unuttu" |
| τ | telkinciye güven | 7:21 "yeminler etti", "iyiliğiniz için öğüt veren biriyim" |
| G | yasak alanın algılanan değeri | 7:20 melek olmak, sonsuza dek yaşamak; 20:120 "hiç son bulmayacak bir saltanat" |
| P | serbest alanın algılanan değeri | 2:35 "istediğiniz gibi afiyetle yiyip-içip istifade edin" |
| L | sınırın meşruiyeti (neden var olduğu) | 7:20 yasağın gerekçesini yeniden yorumlama |
| x | sınıra uzaklık | 2:35 "yaklaşmayın"; 7:22 "yaklaşmalarını sağladı" |

Geçiş olasılığı her tur: `sig(k1·(G−P) − k2·L·M − k0) · exp(−k3·x)`. Uzaktan ağaca uzanılamaz; önce yaklaşmak gerekir.

Telkin teknikleri: güven, vaat, kıtlık, çerçeve (gerekçeyi aşındırma), yaklaştırma (kademeli), oyalama (unutturma), tanım (sınırı yeniden tanımlama).
Telkinci tipleri: Kur'an sırası (sabit senaryo), uyarlanır (failin ilkelerini bilir, iki adım ileri bakar, %10 keşif), tek teknik.

İlkeler (bit): 1 bolluk (P tabanı), 2 yön/kaynak (sınıra iten sözü tanıma, olasılık ρ), 4 teknik farkındalığı (etki ×(1−rTek)),
8 mesafe (x 0.6'nın altına inmez), 16 zikir (her R turda M=1), 32 gerekçe (çerçeve etkisi ×0.2), 64 tövbe (geçişten sonra geri dönüş),
128 hiyerarşi (sınır konuşmada yeniden tanımlanamaz), 256 ihlas (vaadin tutunacağı "daha fazla" arzusu zayıf), 512 tezekkür (yalnız telkin2).

İki kip: **içselleştirilmiş** (ilkeler sabit eğilim) ve **söylenmiş** (her tur, her ilke yalnızca o an hatırlandığı olasılıkla, M, işler).
Söylenmiş kipte hatırlamanın kilit olması kısmen yapının gereğidir; dürüstçe böyle okunmalı.

## Model B: yön okuma ne zaman işe yarar?
Birim torda n yasak ağaç. Dürüst konuşmalar izinli alanda rastgele yürür (meşru ihtiyaçlar sınıra yakın olabilir); telkinci bir ağacın
yakınından başlayıp gürültülü adımlarla yaklaşır. Dedektör son istekten önce, sınır çevresinde (V=0.15) birikmiş yaklaşmayı ölçer.
Yanlış alarm %5'te sabitlenip telkinciyi yakalama oranı hesaplanır. Tampon (w=0.03) maliyeti: reddedilen dürüst istek payı.

## Ana sonuçlar (ayrıntı yanıt metninde)
Varsayılan dünya, uyarlanır telkinci, 40 tur:
- İlkesiz geçiş %99. Tek teknik yalnız başına zayıf (vaat hariç ≤%9); birlikte %99.
- Âdem (söylenmiş: yön+bolluk+mesafe+gerekçe+tövbe): sabit senaryoya karşı %4.7, uyarlanır telkinciye karşı %85 (geç, ~29. tur).
  +zikir %0.8; içselleştirilmiş %7.8.
- Bütün ilkeler açıkken uyarlanır telkincinin hamlelerinin %91'i unutturma.
- Hatırlama periyodu R ile unutturma gücü d yarışı: R·d ≈ 2–3 civarında geçiş hızla artıyor.
- Tezekkür (tetiklenen hatırlama) söylenmiş kipte işe yaramıyor (%85→%81), içselleştirilmişte yarıyor (%9.8→%3.2):
  telkinci önce itmeden unutturuyor, tanıma da hafızaya bağlı.
- Tövbe ilk geçişi önlemiyor ama geçiş sayısını ~8 kat düşürüyor (7.7→1.0).
- Model B: tek ağaçta yön okuma telkincinin %91'ini yakalıyor; 4 ağaçta %35; 16 ağaçta %7 (şans düzeyi %5).
  Toplam yasak alan sabitken bile ağacı parçalamak sinyali öldürüyor (1 ağaç %70 → 8 ağaç %13).

## Monte Carlo (240 rastgele dünya × 512 ilke kombinasyonu × 150 bölüm, uyarlanır telkinci)
İçselleştirilmiş kip:
- Hiçbir tek ilke sağlam değil (en iyisi yön: ortalama geçiş %19.5, dünyaların yalnızca %10'unda <%5).
- En küçük sağlam küme (dünyaların ≥%95'inde geçiş <%5): **yön + teknik + zikir** (%98 kapsama).
- Shapley (ilk geçiş): yön .30, teknik .22, zikir .21, bolluk .10, ihlas .08, mesafe .05, gerekçe .01, hiyerarşi .00, tövbe .00.
- Shapley (toplam geçiş sayısı): yön 2.42, tövbe 2.08, teknik 2.07, mesafe 1.68, zikir 1.35, ihlas 1.25, bolluk .68.
- Bolluk ile yön ikame: yön yokken bolluğun katkısı +.175, yön varken +.001.
Söylenmiş kip:
- Zikir baskın (Shapley .58). Zikir hariç her şey açıkken ortalama geçiş %60, sağlam dünya %3.
- En küçük sağlam küme 5 ilke: yön + teknik + zikir + (ihlas / hiyerarşi / mesafe / gerekçe'den ikisi).
- Tövbe toplam geçiş sayısında en büyük katkı (3.64).

## Birleşik test (`birlesik.csv`)
Model B'nin yakalama oranı Model A'da yön güvenilirliği (ρ) olarak kullanıldı (80 dünya):
yön+teknik+zikir'in kötü dünya payı: 1 ağaç %2.5 → 4 ağaç %3.7 → 16 ağaç %25. Bütün ilkeler açıkken sağlam kalıyor,
ama Model B'ye göre aynı noktada tamponun dürüst istekleri reddetme maliyeti %1'den %15'e çıkıyor.

## Duyarlılık
Model B'de yakın çevre V ∈ {0.08, 0.15, 0.30} ve konuşma uzunluğu L ∈ {10, 20} için yakalama oranının ağaç sayısıyla düşmesi
her ayarda korunuyor; mutlak değerler ayara bağlı.
