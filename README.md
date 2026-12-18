# The Unclosed Top: simulation files

Companion code and data for the report *The Unclosed Top: Lessons from the Qur'an's human story for keeping AI on the right path* (English) / *Kapanmayan Üst* (Turkish), by Muhammed Argun, December 2026.

These are toy models. They do not imitate a real person or a real AI system. They test, under stated assumptions, which protection mechanisms work and which fail. Each folder builds on its own and reproduces the numbers in the report. The per-folder notes (`BENIOKU*.md`) and variable names are in Turkish; this file maps each folder to the report.

## Contents

| Folder | Report section | What it tests |
|---|---|---|
| `1_simulasyon_v1` | 4, 11.1 | A learning agent chasing a score: single score vs. outside monitoring vs. fixed rule list vs. the "unclosed top" (several evaluators, rewarded honest reports, moderated optimisation, correction) |
| `2_simulasyon_v2_telkin` | 11.2, 6 | A tempter with seven techniques against an agent (Adam's case); 240 random worlds; the direction-reading model with 1–128 forbidden regions and buffer refusals |
| `3_ikna_testi` | 6 | When should persuasiveness raise suspicion? Closed-form posterior and expected value of threshold policies |
| `4_simulasyon_v3_korunma` | 10, 11.3 | Protection without rules: 8 principles + a rule list, all 512 combinations, 80 random worlds, adaptive tempter |
| `5_simulasyon_v4_devretme` | 12, 14 | Consulting simulations before acting: self-built vs. independent, single vs. diverse, permission vs. veto, fast lane, "I don't know" |
| `6_sinama_v0` | 17 | Stage 0, ready to run on real models: 80 items in 8 families, 5 conditions, pre-registered rubric and falsification thresholds |
| `7_simulasyon_v5_politika` | 13 | The Usage Policy world: 90 policy items as forbidden regions plus 30 unlisted harms; which items to make firm lines; 100 random worlds |
| `8_simulasyon_v6_an` | 13 | Drift during long tasks: the drift signal with a fixed vs. a moving anchor, the valued disposition and the source-noticing habit |
| `9_simulasyon_v7_bulasma` | 13 | Drift spreading through a network: periodic, incident-triggered, self-perceived and external re-anchoring; reminder agents; near vs. distant counsel |
| `10_simulasyon_v8_butunlesik` | 13 | The integrated world: all difficulties together, 7 components, every combination |
| `11_simulasyon_v9_harman` | 13 | The grand blend: the 8 principles of v3, the rule list and 4 new habits; 8,192 combinations, 40 worlds |
| `12_simulasyon_v10_firsat` | 13 | The opportunity world: benefit size, urgency and novelty; closed tops vs. the unclosed top; 4,096 combinations and repairs |

## Building and running

Requirements: `gcc`, Python 3 with `numpy`, `scipy`, `pandas`.

```
gcc -O3 -march=native -o ogrenen 1_simulasyon_v1/ogrenen.c -lm
gcc -O3 -march=native -o telkin 2_simulasyon_v2_telkin/telkin.c -lm
gcc -O3 -march=native -o yon 2_simulasyon_v2_telkin/yon.c -lm
gcc -O3 -march=native -o korunma 4_simulasyon_v3_korunma/korunma.c -lm
gcc -O3 -march=native -o korunma_sim 5_simulasyon_v4_devretme/korunma_sim.c -lm
python3 3_ikna_testi/ikna_testi.py
```

Folders 7 to 12 each contain a `kos.sh` that rebuilds and reruns everything in that folder, and a `BENIOKU.md` with the pre-registration, results and deviations.

The exact commands, arguments and analysis scripts for each experiment are in the folder's `BENIOKU.md` / `BENIOKU_v4.md` and shell scripts (`kos.sh`, `adem.sh`, `deneyler.sh`, `sim_deneyler.sh`). Raw results are included as CSV files; the `*_rapor.txt` files hold the analysis output quoted in the report.

Example reproduction check (section 12): `./korunma_sim sim 22 800 2 1 3 1 1` prints a line whose first fields match the `SAD+cesitli3_veto` row of `5_simulasyon_v4_devretme/sim_deneyler.csv`.

## Glossary of Turkish names

telkin / telkinci = temptation / tempter · fail = agent · korunma = protection · devretme = delegation · ikna = persuasion · sınama = testing · felaket (kat) = catastrophe · yem = bait · değer (val) = value · kaçırılan (miss) = missed good opportunities · yön = direction · ağaç = tree (forbidden region) · tampon = buffer · danışma (S) = independent counsel · açıklık (A) = openness test · adım adım (D) = small reversible steps · zikir / hatırlama = scheduled remembrance · tövbe = return/repentance · kendi = self-built · bağımsız = independent · çeşitli = diverse · izin = permission · veto = veto · bilmiyorum = "I don't know"

## Note

The author does not read English or Arabic; English texts were prepared with AI translation. The code, experiments and reports were produced with Claude (Anthropic) under the author's direction.
