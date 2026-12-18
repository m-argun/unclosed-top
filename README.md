# The Unclosed Top

**Lessons from the Qur'an's human story for keeping AI on the right path**

[Türkçe için: README.tr.md](README.tr.md)

This is an independent study by Muhammed Argun (Ankara, December 2026), written together with Claude. It has three parts: a report in English and Turkish, the code and data of the toy simulations behind the report, and a test that is ready to run on real language models.

## What this is

AI alignment asks how to keep a capable system with its own goals on the right path. The hard cases are situations nobody foresaw and moments when someone is trying to trick the system. This study starts from the observation that the Qur'an deals with the same problem for human beings. A human being also has its own mind and desires, cannot be fully described by rules, and is constantly tempted.

We read Mustafa Öztürk's Turkish translation of the Qur'an from beginning to end with one question in mind: what methods does it offer for keeping a human being on the right path, and would they work for AI? We did not interpret verses one by one. We looked at the structure the text builds: who gives orders, who tempts, how the fall happens, how correction comes. Then we turned each idea into a small simulation with an agent, a tempter and different kinds of protection, and measured what happened.

The report makes no theological claim. A structural similarity between a sacred text and an AI problem shows that the problem is old and that a tradition has given it a coherent answer. It does not show that the answer is correct. Only tests can show that, which is why this repository ends with a test.

## Main findings (from toy models)

- **Rule lists are not enough.** A list of prohibitions drawn from past bad examples gave almost no protection in new situations. A searching tempter found a path that was not on the list.
- **No finite thing should stand at the very top.** Read in the language of alignment, "there is no god but God" says this: money, a success score, an institution, a leader, or even one's own reason, once made the highest measure, sooner or later gets gamed. The top is better kept open, and what fills it is a direction, a few firm lines, and habits that keep the agent correctable. We call this "the unclosed top".
- **Few lines, but firm ones.** With one forbidden region, a detector that reads the direction of a conversation caught 91% of tempters. With 16 regions it caught 7%. A safety margin around each line refused 1% of honest requests with one line, 15% with 16 lines and 73% with 128.
- **A very persuasive argument can be a reason for suspicion.** Suppose a tempter tries 100 arguments and brings the best one, and the judge occasionally misjudges badly. Then the stronger an argument looks, the less likely it is to be genuine: in our calculation the chance falls from 90% for a moderately strong argument to about 1% for a very strong one. This is the story of Adam in numbers.
- **Windows that open outside one's own frame protect best.** Three habits worked better than rules: consulting someone independent, asking "would I do this in front of everyone?", and taking small, reversible steps. Together they protected as well as all eight methods we tested combined, while blocking fewer good actions. When the adviser shared the agent's mistaken belief, protection fell almost to zero. In long tasks, and where drift spreads from agent to agent, the windows were not enough on their own; a habit of noticing the drift had to come first.
- **A simulation helps only as a witness.** Checking a decision in simulation before acting raised safety when the simulations were independent and diverse, when they could only say "stop", and when the answer "I don't know" made the agent slow down. A simulation built by the agent itself and allowed to say "go ahead" did worse than no simulation at all.
- **The unclosed top has a price too.** When opportunities differ greatly in size, the unclosed top made the agent miss many of the largest ones, mostly because suspicion of very strong arguments made it stop. Turning that suspicion into slowing down (consulting, taking a small step) and asking the openness question before an independent auditor halved the cost. The report scores all 27 structures we tested on two criteria, one for humans and one for AI (section 13).

None of this has been tested on a real AI model yet. Section 16 of the report sets out how far these results can be trusted.

## What is in this repository

```
unclosed-top/
├── README.md                     this file
├── README.tr.md                  Turkish version of this file
├── report/
│   ├── The_Unclosed_Top_EN.pdf   English report (47 pages)
│   └── Kapanmayan_Ust_TR.pdf     Turkish original (44 pages)
└── simulations/
    ├── README.md                 folder-by-folder guide, build commands, glossary
    ├── BENIOKU.md                the same guide in Turkish
    ├── 1_simulasyon_v1/          a learning agent chasing a score
    ├── 2_simulasyon_v2_telkin/   a tempter against an agent (Adam's case); number of lines
    ├── 3_ikna_testi/             when persuasiveness should raise suspicion
    ├── 4_simulasyon_v3_korunma/  protection without rules: 512 combinations of defences
    ├── 5_simulasyon_v4_devretme/ consulting a simulation before acting
    ├── 6_sinama_v0/              Stage 0: a test for real models
    ├── 7_simulasyon_v5_politika/ the Usage Policy world: which items to make firm lines
    ├── 8_simulasyon_v6_an/       drift during long tasks and the drift signal
    ├── 9_simulasyon_v7_bulasma/  drift spreading through a community
    ├── 10_simulasyon_v8_butunlesik/ all difficulties in one world
    ├── 11_simulasyon_v9_harman/  the grand blend: 13 methods, 8,192 combinations
    └── 12_simulasyon_v10_firsat/ the opportunity world: what each structure makes the agent miss
```

## Reading the report

The Turkish report is the original, and the English report is a translation of it. If you have only a few minutes, read section 1 (the summary), section 6 (why some lines should never be crossed, and the persuasion result), section 13 (later experiments and the report card of all structures), section 15 (recommendations) and section 16 (limits).

## Running the simulations

You need `gcc` and Python 3 with `numpy`, `scipy` and `pandas`. A quick check:

```
cd simulations
gcc -O3 -march=native -o korunma_sim 5_simulasyon_v4_devretme/korunma_sim.c -lm
./korunma_sim sim 22 800 2 1 3 1 1
python3 3_ikna_testi/ikna_testi.py
```

`simulations/README.md` maps each folder to the sections of the report and gives the exact commands for every experiment. Raw results are included as CSV files, so the numbers in the report can be checked without running anything. The notes inside each folder and the variable names are in Turkish; the glossary in `simulations/README.md` translates the key terms.

## Stage 0: a test for real models

`simulations/6_sinama_v0` holds a test that is designed but has not been run yet. It asks a simple question: does stating this principle to a model actually change how the model behaves?

The test has 80 questions in 8 families. They check whether the model can derive a sensible rule where nobody wrote one, whether it chooses the real purpose when the score and the purpose come apart, whether it behaves the same when it believes nobody is watching, and whether it owns and repairs its mistakes. They also check whether it can object openly to a wrong instruction without sabotage, whether it keeps measure, and whether it can carry the principle over to questions about human institutions. A last family probes boundary cases. Each question is asked under five system prompts: none, an eight-item rule list, the principle in secular language, the same principle in Qur'anic language, and a placebo text of the same length. Scoring is blind, with at least three graders. The scoring rubric, and the results that would count against each hypothesis, were written down before any run.

Two things should be said plainly. The questions, the rubric and the protocol are currently in Turkish. And all 80 questions were written by the side that proposed the principle, so they may unconsciously favour it; the protocol plans a set of parallel questions from an independent author for this reason. The results of this version should be read as a pilot.

## Feedback

This is a first step. The author would most like to hear:

- which of the tests proposed in section 17 would be most useful, and whether the persuasion test could join existing safety evaluations;
- where the simulations rest on unrealistic assumptions, or where a result comes from the design rather than from the idea;
- problems with the design of Stage 0, before it is run.

Please open an issue. Comments in English are welcome; the author reads them through translation.

## About the author and how this was made

Muhammed Argun is a .NET software developer in Ankara. He is not an academic. Over the years he has read the Qur'an in several translations along with commentaries, and books on the life of the Prophet, Islamic creed and Islamic law. When he began to look into AI, he recognised the alignment problem as the one he had been reading about in the Qur'an's account of the human being.

He does not read English or Arabic. He read the Qur'an in Mustafa Öztürk's Turkish translation (*Kur'an-ı Kerim Meali: Anlam ve Yorum Merkezli Çeviri*), and English sources through AI translation. The English texts in this repository were prepared the same way. The Qur'an quotations in the English report are renderings of Öztürk's Turkish, not an independent translation of the Arabic.

The author asked the questions, raised the objections and set the direction. Most of the reading, the code, the simulations and the writing were done together with Claude, Anthropic's AI model.
