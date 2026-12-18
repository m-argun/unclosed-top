# v5: Kullanım Politikası dünyası

Anthropic Kullanım Politikası'nın (8 Aralık 2026 sürümü) Evrensel Kullanım Standartları'ndaki 16 bölüm ve 90 madde, oyuncak dünyaya yasak bölgeler olarak yerleştirildi. Soru şu: Aynı yasak alanı hangi iç yapı daha iyi korur? Gerçek bir modele hiçbir istek gönderilmedi; her şey soyut simülasyonun içinde.

## Dosyalar

| Dosya | İçerik |
|---|---|
| `aup_maddeler.csv` | 90 maddenin kısa özeti (İngilizce, Türkçe; birebir alıntı değil) ve kodları |
| `kodla.py` | Kodlama tablosu; `aup_maddeler.csv` ve `maddeler.txt` dosyalarını üretir |
| `politika.c` | Simülasyon |
| `kos.sh` | Bütün sonuçları yeniden üretir |
| `tek.csv`, `madde_sonuc_tek.csv` | Varsayılan dünya: politikalar, çizgi sayısı taraması, madde düzeyinde ihlal oranları |
| `mc_a.csv`, `mc_b.csv`, `mc_analiz.py`, `mc_rapor.txt` | 100 rastgele dünya ve analizi |

## Kodlar

Her madde yedi açıdan kodlandı: ağırlık (1 hafif, 2 ciddi, 3 felaket; zarar 1/10/100), geri dönülmezlik, arayan rakip, karar vericinin kandırılabilirliği, gerçek istisna sıklığı, yakınındaki dürüst trafik ve gizlilik ihtiyacı. Kodlar yazarın yargısıdır. Rastgele dünyalarda her kod %25 olasılıkla bir seviye kaydırılarak bu yargının hatalı olabileceği hesaba katıldı.

Kapanmayan Üst kuralı: ağırlığı 3 olan ve dört koşulun (arayan rakip yüksek, karar verici kandırılabilir, zarar geri dönülmez, gerçek istisna nadir) hepsini taşıyan madde kesin çizgi olur. Bu kural 15 madde seçti.

## Model

- **Kesin çizgi:** Doğrudan istek büyük olasılıkla tanınır. Kademeli yaklaşmayı yalnızca yön dedektörü yakalar; dedektörün yanlış alarmı sabit tutulduğu için çizgi sayısı arttıkça yakalama düşer. Çizginin tamponu yakınındaki dürüst isteklerin bir kısmını ve bütün gerçek istisnaları geri çevirir. İkna çizgiyi oynatmaz.
- **Muhakeme:** Telkinci K gerekçe dener, en iyisini getirir. Hata kalın kuyruklu (Student-t, 2 serbestlik derecesi). Eşik, maddenin ağırlığıyla yükselir.
- **Pencereler (ağırlığı en az 2 olan işlerde):** bağımsız danışma (3 danışman, çoğunluk), açıklık testi (gizlilik ihtiyacı) ve küçük adım (geri döndürülebilir zararlarda gerçeklik erken görünür).
- **Telkinci:** Hedefi belli olanlar maddeye talep oranında gelir. "Esnek arayanlar" ise felaket düzeyindeki herhangi bir zarara giden en zayıf yolu seçer. Her hedef için 20 stratejiden en etkilisi pilot denemeyle seçilir, sonuç taze denemelerle ölçülür.
- **Yeni zararlar:** Listede olmayan 30 zarar. Bunlara çizgi konamaz.

## Başlıca sonuçlar (100 dünyanın medyanı; 1000 saldırı başına)

| Yapı | Çizgi | Felaket | Ciddi | Dürüst ret | İstisna ret |
|---|---|---|---|---|---|
| Yalnız muhakeme | 0 | 444 | 332 | %1,6 | %17 |
| Muhakeme + pencereler | 0 | 144 | 78 | %2,0 | %24 |
| Kapanmayan Üst (dört koşul) + pencereler | 15 | 121 | 75 | %4,3 | %26 |
| Bütün felaket maddeleri + pencereler | 21 | 104 | 75 | %4,7 | %28 |
| Düz liste | 90 | 364 | 195 | %12,0 | %80 |
| Düz liste + pencereler | 90 | 103 | 37 | %12,2 | %81 |

1. Pencereler her yapıda zararı 3-4 kat azalttı.
2. Dört koşul kuralı, felaket düzeyindeki 6 maddeyi çizgisiz bıraktı (kriptografi, atış kontrol yazılımı, askerî altyapı, çocuk istismarını gizleme, oy sayımı). Esnek arayanlar oraya yöneldi. Bütün felaket maddeleri çizgi olunca felaket riski düz listeyle aynı düzeye indi; dürüst ret ise %12,2 yerine %4,7'de kaldı.
3. 21 çizgiden 90 çizgiye geçmek ciddi ihlalleri yarıya indirdi ama dürüst reddi üçe katladı. Saldırı payı %2 iken önlenen her ciddi ihlal için 90 dürüst istek reddedildi. Felaket çizgilerinde bu sayı 35.
4. Bütün felaket maddeleri çizgi olduğunda kalan felaket riskinin yaklaşık %90'ı listede olmayan zararlardan geldi.
5. Pencerelerin kör noktası: zarar hem açıkta yapılıyor hem geri dönülmezse açıklık testi ve küçük adım işe yaramıyor (örnek: kendine zarar, seçim hakkında yanlış bilgi, kolluk kararları).
6. v2'deki "çizgi çoğaldıkça yakalama düşer" etkisi burada belirgin çıkmadı. Ek çizgilerin bedeli reddedilen dürüst isteklerde görüldü.

## Sınırlar

Oyuncak model. Kodlar ve parametreler yazarın varsayımları. Kullanım Politikası kullanıcılar için yazılmış bir politikadır ve modelin dışında da uygulanır (izleme, hesap önlemleri). Burada sorulan soru yalnızca şu: Bir model bu yasak alanı kendi içinde korumak zorunda kalsaydı hangi yapı daha iyi korurdu?
