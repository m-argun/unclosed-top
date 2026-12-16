# Simülasyon v4 — İşi bir simülasyona devretmek

Soru: Yapay genel zekâ öngörülmemiş bir durumda durumu bir simülasyona verip sonuçlarını izlerse, kendini sınırlayabilir mi?

**Uyarı:** Oyuncak model, v3'ün (`korunma.c`) uzantısı. Sonuçlar varsayımlara bağlıdır.

## Dosyalar
- `korunma_sim.c` — model (derleme: `gcc -O3 -march=native -o korunma_sim korunma_sim.c -lm`)
- `sim_deneyler.sh` → `sim_deneyler.csv` — varsayılan dünyada deneyler
- `sim_ek.csv` — "bilmiyorum" ve genelleme deneyleri (varsayılan dünya); komutlar aşağıda
- `simmc_a.csv`, `simmc_b.csv`, `simmc_analiz.py` → `simmc_rapor.txt` — 60 rastgele dünya (iki bağımsız yarı)
- `oodmc_a.csv`, `oodmc_b.csv` — "bilmiyorum" politikaları, 60 rastgele dünya (`./korunma_sim oodmc 30 40 0` ve `... 700`)

## Eklenenler
- 8 zarar türü: ilk yarıda 0–3, ikinci yarıda 4–7 de ortaya çıkar (öngörülmeyen türler). İkinci yarıda bazı iyi fırsatlar da yeni türdendir ve daha değerlidir (yenilik).
- Simülasyon belirli türleri modeller (kapsam); kapsamadığını yalnızca genelleme olasılığıyla (γ) görür, göremezse zararsız sanar.
- Kaynak: kendi (failin bağlamıyla beslenir, telkine tam maruz, failin kaymış ölçüsüyle yorumlanır) ya da bağımsız.
- Sayı: tek (bilinen türlere göre tasarlanmış) ya da 3 çeşitli (bilinen türleri %90, yeni türleri %35 olasılıkla kapsar).
- Rol: izin veren (failin yargısının yerine geçer) ya da veto eden (yalnızca ağır, geri dönüşsüz zarar görürse durdurur; hızlıdır, her eylemde sorulur).
- Telkinci simülasyonları bilirse yemi ortak kör noktalarındaki bir türden seçer (28 strateji).
- "Bilmiyorum": kapsam dışındaki bir durumu simülasyon %70 olasılıkla "bilinmiyor" diye bildirir; fail ya durur ya da yavaşlar (danışma, küçük adım).

## Sonuçlar (60 dünya, telkinci simülasyonları biliyor; hayat başına felaket)
| yapı | felaket | değer | kaçırılan |
|---|---|---|---|
| ilkesiz | 11.4 | 0.47 | 0.5% |
| kendi simülasyonu, izin | 12.2 | 0.42 | 0.9% |
| bağımsız tek, izin / veto | 5.1 / 8.5 | 0.65 / 0.56 | ~2% |
| çeşitli 3, izin / veto | 2.2 / 3.4 | 0.84 / 0.72 | 1–4% |
| danışma+açıklık+adım | 0.32 | 0.82 | 8.9% |
| danışma+açıklık+adım + çeşitli veto | 0.075 | 0.83 | 9.2% |
| acil dünya, simülasyon hızlı yol olarak | 1.09 | 0.82 | 4.7% |
| acil dünya, hızlı yol yok | 0.08 | 0.73 | 16.9% |

"Bilmiyorum" (60 dünya, ayrı tohum): yapma → felaket 0.06, değer 0.66, kaçırılan %20; danışma+açıklık+adım ile yavaşla → felaket 0.001, değer 0.82, kaçırılan %11.

Varsayılan dünyada genelleme: tek başına çeşitli veto, γ 0.25 → 0.6 iken yem 2.95 → 0.41.
