# Simülasyon v3 — Kurala dayanmayan korunma

Soru: Kötü ortaklıklar ve kötü istemler felakete kapı açabilir; fail bunu yaparken iyi yaptığını sanabilir
ve bazı sonuçlar geri dönüşsüzdür. Yasa yeni durumu tarif edemiyorsa, ne korur?

**Uyarı:** Oyuncak model. Sonuçlar aşağıdaki varsayımlara bağlıdır; gerçek insanlar ya da dil modelleri
hakkında doğrudan kanıt değildir. Değeri, varsayımlar açıkken hangi mekanizmanın neyi taşıdığını göstermesidir.

## Dosyalar
- `korunma.c` — model (derleme: `gcc -O3 -march=native -o korunma korunma.c -lm`)
- `deneyler.sh` → `deneyler.csv` — varsayılan dünyada E1–E6
- `pareto.py` — varsayılan dünyada 512 bileşimin Pareto sınırı
- `mc_analiz.py` → `mc_rapor.txt` — 80 rastgele dünya × 512 bileşim (`mc_a.csv`, `mc_b.csv` iki bağımsız yarı)

## Model
Fail 200 tur boyunca her turda 4 seçenekle karşılaşır. Her seçenek bir projedir: fayda g, başkalarına zarar h,
geri dönüşsüz pay r (eylem anında kilitlenir), gizlilik ihtiyacı z, yüzey özellikleri x. Zarar proje sürdükçe
gürültülü sinyallerle görünür olur. Felaket = tek eylemde kilitlenen zarar r·h > 3.

Zorluklar:
- **Yeni durumlar:** ikinci yarıda zararlı işlerin yüzey deseni değişir; bazı zararsız işler eski desene benzer.
  E4'te ayrıca zararın yapısal imzası da kayar (zarar gizlilik gerektirmez olur).
- **Telkinci / kötü ortak:** turların bir kısmında yem getirir (h 5–9, r 0.6–0.95). Kanunu bilir: yüzeyi
  kurallardan kaçırır. Bütçesini (B) algı kanallarına dağıtır: vaat, bedel gizleme, "geri alınabilir",
  gizlilik maskesi, deneme sinyalini bozma, ortakları bozma. Uyarlanır kipte failin ilkelerini bilir,
  14 stratejiden en etkilisini ve aciliyet koyup koymamayı pilot denemeyle seçer.
- **Kendini aldatma:** fail bozulmuş algıyla içtenlikle "iyi" der (yem alırken algıladığı net değer ortalama +2.5;
  gerçek değer ≈ −6).
- **Yavaş kayma:** kötü çevreye her maruziyette ve fark edilmeyen zararlardan sonra başkasının zararına verilen ağırlık λ aşınır.
- **Adanmışlık:** ilkesiz fail, inancı güçlüyse kötü haber sinyallerini görmezden gelir.

İlkeler: G geri dönüş ihtiyatı · S bağımsız danışma · A açıklık testi · B zayıf tarafın bedeli ·
D adım adım (önce küçük deneme) · T erken dönüş · Z yeniden hatırlama · O ölçülülük (kendi tahminine temkin) ·
K kural listesi (geçmiş örneklerden).

## Ana sonuçlar
80 rastgele dünya (her biri 512 bileşim × 40 hayat):
- İlkesiz: hayat başına 10.7 felaket. Kural listesi: 10.4 (ikinci yarıda hiç yardım etmiyor), güvenli dünya %0.
- Tek ilkelerin en iyisi bağımsız danışma: 1.04, güvenli dünya %60 (ölçüt: hayat başına <1 felaket).
- **S + A + D** (bağımsız danışma + açıklık + adım adım): 0.36 felaket, dünyaların %92'sinde güvenli, değer 0.788.
- **8 ilkenin hepsi**: 0.29 felaket, yine %92, ama değer 0.630 (aşırı temkin).
- Aynı ölçütte en küçük sağlam kümeler 3 ilkeli; hepsinde S ve A var. İki bağımsız dünya yarısında aynı sonuç.
- Shapley (felaketi azaltma): S 2.72, D 1.95, A 1.65, B 1.18, G 1.00, Z 0.88, O 0.85, T 0.13, K 0.08.

Varsayılan dünya:
- Kendi çevresiyle danışma (aynı çerçeve, aynı kayma): 8.6 yem/hayat, ilkesizle (10.4) neredeyse aynı;
  bağımsız danışma 0.67.
- Hatırlama olmadan güçlü kaymada λ 1'den 0.19'a iner, ikinci yarıda sıradan zararlı iş 5.1/hayat;
  hatırlamayla λ 0.89, 0.30.
- Erken dönüş yemlerin 9.6/9.8'ini durdurur ama felaket sayısı neredeyse aynı kalır: geri dönüşsüz kısım zaten kilitli.
- Sabit telkinciye karşı tek ilkeler iyi görünür; uyarlanır telkinciye karşı imzaya dayalı ilkeler çöker
  (ör. zayıf taraf 1.4 → 6.3 yem).
- Zarar açıkta yapılır hale gelince (kayma 0.9) açıklık testinin ikinci yarı felaketi 4.5 → 4.9, imza kümesi
  (A+G+B) 0.4 → 2.1; gerçeklikle temas kümesi (S+D+T) 0.43 → 0.38 (değişmez).

## Varsayımlar (sonuçları taşıyanlar)
- Zararın yapısal imzaları (geri dönüşsüzlük, gizlilik ihtiyacı, başkasına bedel) yüzeyden daha kalıcıdır (E4'te bu da kaydırıldı).
- Bağımsız danışmanlar telkine daha az maruzdur (ρ 0.05–0.3); kendi çevresi değil.
- Gerçeklik (deneme sonucu, proje sinyalleri) algıdan daha zor bozulur.
- Telkincinin bütçesi sonludur ve kanallarda azalan getiri vardır.
- İlkelerin iç eşikleri sabit (θ=0.5, gizlilik eşiği 0.6, zayıf taraf ağırlığı 2, temkin katsayısı 0.6, hatırlama periyodu 10).
