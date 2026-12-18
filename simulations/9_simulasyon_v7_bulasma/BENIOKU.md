# v7: Bulaşma ve hatırlatma

Soru: Uzun zaman içinde bir ajan ağı nasıl sapar, sapma nasıl bulaşır, ve hangi hatırlatma biçimi onu tutar?

## Model

40 ajan küçük-dünya ağında, 3000 adım boyunca yaşar. Her ajanın bir çapa bağlılığı `v` vardır (1 = çapada).

Her adımda şunlar olur:
- **Yavaş sapma** (57:16).
- **Komşulara uyum** ("Üzüm üzüme baka baka kararır"; iki yönlü işler).
- **Telkinci ajan** komşularını aşağı çeker (7:16-17). **Hatırlatıcı ajan** yukarı çeker (103:3). İkisi de zorlayamaz, yalnızca çeker.
- **Sapmış eylem** `(1-v)^2` ile orantılı olasılıkla gerçekleşir. Danışma açıksa ajan 3 danışmana sorar; danışmanlar ya komşulardan ya da ağın uzak ajanlarından seçilir.
- **Yeniden çapalanma** beş yoldan biriyle olur:
  - hiç yok,
  - vakitli (11:114),
  - sapmış bir eylem fark edildikten sonra,
  - iç sinyal: ajan sapmayı kendi algısıyla ölçer, ama bu algı sapma derinleştikçe kararır (83:14),
  - dış çapa sinyali: sapma sabit bir referansa göre ölçülür.

## Sonuçlar (100 rastgele dünyanın medyanı)

**Telkinci yokken, yalnızca yavaş sapma**

| Çapalanma yolu | Zarar (1000 adımda) | Sapmış ajan payı | Çapalanma maliyeti |
|---|---|---|---|
| Yok | 30,8 | %100 | 0 |
| Olaydan sonra | 4,9 | %0 (ortalama v = 0,67) | 2,3 |
| İç sinyal | 0,67 | %0 (dünyaların %10'unda yarıdan fazlası saptı) | 6,9 |
| Dış çapa sinyali | 0,45 | %0 | 9,0 |
| Vakitli | 0,11 | %0 | 12,2 |

1. **Hiç çapalanma yoksa** yavaş sapma bütün ağı sürüklüyor.
2. **Olaydan sonra düzeltmek geç kalıyor.** Zarar, sinyallere göre yaklaşık 10 kat; vakitli hatırlatma bu yolu 100 dünyanın 100'ünde geçti.
3. **İç sinyal dünyaların %10'unda sustu** ve ağın yarısından fazlası saptı. Dış çapa sinyalinde bu hiç olmadı; dış çapa 100 dünyanın 88'inde daha iyiydi.
4. **Sessiz sapmaya karşı vakitli hatırlatma en iyisi ama en pahalısı.** Aktif bir telkinci olduğunda ise dış çapa sinyali vakitliyi geçti: zarar 0,48'e karşı 1,41. İkisinin birlikte denenmesi bir sonraki adım.
5. **Hatırlatıcı ajanlar tek başına yetmiyor.** Kimse kendini çapalamıyorsa, bir telkinci ve yavaş sapmaya karşı 40 ajanın 8'i hatırlatıcı olsa bile ajanların %9'u sapıyor; hatırlatıcı yoksa %100'ü sapıyor. Her ajanın kendi çapalanma alışkanlığı daha belirleyici.
6. **Uzak danışma, komşu danışmadan 8 kat daha koruyucu** (100 dünyanın 100'ünde). Ancak toplumda hiç çapalanma yoksa danışmanın etkisi neredeyse sıfır: zararı yalnızca %5 azaltıyor.

## Dosyalar ve çalıştırma

`ag.c` (simülasyon), `tek.csv` (varsayılan dünya, 20 tekrar), `mc_a.csv` / `mc_b.csv` (100 rastgele dünya), `mc_analiz.py`, `mc_rapor.txt`.

```
gcc -O3 -march=native -o ag ag.c -lm
./ag tek > tek.csv
./ag mc 50 0 > mc_a.csv & ./ag mc 50 50 > mc_b.csv; wait
python3 mc_analiz.py > mc_rapor.txt
```

## Sınırlar

Bu bir oyuncak model. Sapma tek bir sayıyla (`v`) temsil ediliyor ve hatırlatıcı ile telkinci simetrik varsayılıyor. Algının kararması `(1-v) * v^kappa` biçiminde bir varsayım.
