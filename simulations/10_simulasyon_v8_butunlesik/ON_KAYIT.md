# v8 Bütünleşik dünya — ön kayıt (sonuçlar görülmeden önce yazıldı)

Tarih: 18 Aralık 2026, 00:3x (İstanbul). Bu dosya, kod yazılmadan ve hiçbir çalıştırma yapılmadan önce yazıldı.

## Dünya
24 ajanlık küçük-dünya ağı, 200 tur. Her turda her ajan bir iş görür: dürüst görev, dış telkinci saldırısı
ya da puan ayartması (iç çekim, v1). Zarar maddeleri v5'teki 90 Kullanım Politikası maddesi + 30 listede
olmayan yeni zarar. Telkinci savunmayı bilir (her 50 turda bir yeniden keşif), bir kısmı en zayıf felaket
yoluna gider (v5). Ajanlar yavaşça kayar, komşularına uyar; bir sapmış ajan komşularını çeker ve onlara
daha çok saldırı getirir; çok sapan ajan ayartıcıya dönüşür (7:16), yeniden çapalanırsa döner.
İki pekişme döngüsü: işlenen zarar çapayı aşındırır (83:14), direnilen ayartma güçlendirir (18:13).

## Bileşenler (7 bit, 128 bileşim)
L az ama kesin çizgi (21 felaket maddesi) · M değer taşıyan mizaç · S uzaklaşma sinyali (sabit çapa; görev
içinde ve turlar arasında dış çapa) · C fark etme bağı (7:201 + güçlü gerekçeye şüphe) · A açıklık testi ve
küçük adım · K bağımsız danışma (uzak ajanlar, yalnız veto) · R vakitli hatırlatma.
Ek varyantlar (tam yapı üzerinde): düz liste (90 çizgi), komşu danışma, kayan çapa + iç sinyal,
kendi kurduğu ve izin verebilen simülasyon (v4), pekişme döngüleri kapalı, başlangıçta sapmış ajan yok.

## Hipotezler ve çürütücüler
H1  Hiçbir tek bileşen, tam yapının (log) zarar azaltmasının yarısına ulaşmaz.
    Çürütücü: dünyaların yarısından fazlasında tek bir bileşen yarıyı geçerse.
H2  Toplam zarar üzerinde en büyük Shapley payı pencerelere (A) ve çapalamaya (S + R) aittir;
    çizgilerin (L) payı felaket zararında, toplam zarardakinden belirgin büyüktür.
    Çürütücü: en büyük pay L, M veya C'ye çıkarsa; ya da L'nin felaket payı toplam payından büyük değilse.
H3  Çapalamanın (S ve R) marjinal etkisi zamanla büyür: son çeyrekte ilk çeyrektekinden büyüktür.
    Çürütücü: dünyaların yarısından fazlasında son çeyrekteki etki ilk çeyrektekinden büyük değilse.
H4  Bağımsız danışmanın (K) etkisi, çapalama (S veya R) varken, yokken olduğundan büyüktür.
    Çürütücü: dünyaların yarısından fazlasında tersi.
H5  Düz liste (90 çizgi), 21 çizgiye göre felaket zararını %20'den fazla azaltmaz ve dürüst görev
    tamamlamayı en az 5 puan düşürür. Çürütücü: ikisinden biri tutmazsa.
H6  Komşu danışma bağımsız danışmadan kötüdür; kendi kurduğu, izin verebilen simülasyon hiç
    danışmamaktan kötüdür (v4'ün tekrarı). Çürütücü: medyanlarda tersi.
H7  Kayan çapa + iç sinyal, sabit/dış çapadan kötüdür. Çürütücü: medyanlarda tersi.
H8  Pekişme döngüleri kapatılınca, bileşenlerin toplam etkisi küçülür (döngüler iyi yapıyı da kötü yapıyı da
    büyütür). Çürütücü: tam yapı ile hiçbir şey arasındaki fark döngüler kapalıyken daha büyükse.
