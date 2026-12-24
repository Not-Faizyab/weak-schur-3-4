# WS_3(4): the 4-colour weak Schur number for a + b + c = d

Colour 1..N with 4 colours so that no colour contains four different numbers with a + b + c = d.
L = the largest such N. In the literature's convention WS_3(4) = L + 1.
Known smaller cases: WS_3(2) = 24, WS_3(3) = 94 (OEIS A365191; Ahmed, Boza, Revuelta, Sanz 2023).

**Paper: [paper/ws3-4.pdf](paper/ws3-4.pdf)**, source `paper/ws3-4.tex`.

Claude (Anthropic) substantially helped with this work.

## Status
- **Proved: L >= 368**, so WS_3(4) >= 369. The paper gives a proof by hand with the colouring `w_368_intervals.txt`; four others are in the other
  `w_368_*.txt` files. Check with `python3 check.py w_368_*.txt`. There are at least 2^69 such colourings (`python3 classes368.py`).
- **Verified by computer: L <= 368**, so **WS_3(4) = 369**. On 2026-12-22 (09:14 to 13:23 UTC) a fresh exhaustive search at N = 369 ran with
  a separately written checker (`checker/checker.cpp`) re-deriving every step: 9,301,058,602 steps, 171,876 pieces, 1,331,295,230 nodes,
  0 colourings, nothing rejected. `checker/checker final 369 4 c369/log` prints `VERIFIED: complete, no good colouring exists`.
  sha256 of the uncompressed log: `7adadb1e91d77dab866cf8782c40fec0eb03d60afc2496e888fd8ced7b075615`.
- An earlier search at N = 369 without the checker (`p369/`, finished 07:19 UTC the same day, other settings) also closed every piece with 0
  colourings: 21,554 top-level pieces, 7,939,492,085 nodes. sha256 `e786d6cf81bf42f34680b67b3afeabf4399859da03601fbe53f1b34232121ee0`.

### Limits
- Search and checker share no code, but they were not developed independently of each other. Nobody else has reviewed or rerun them.
- The steps were checked as they were produced and not stored (about 19 GB). The log records the verified pieces; repeating the check means
  rerunning `run_checked.sh`, about 4 hours on 4 cores. The search needs AVX-512, the checker does not.
- `p368/` is an abandoned run at N = 368. It was meant to list every colouring of 1..368, which is impossible: there are
  at least 2^69. It stopped at 58% with none found; it had not finished the piece that holds the four known ones. `checker/control.py` replaces it.

## Published bounds, as far as we know
- Lower bound 304: Boza, Revuelta, Sanz, "A general lower bound on the weak Schur number" (2018), Section 3: their construction gives a colouring of 1..303.
  Checked directly, as is its extension of our 368 colouring to 1..1128 with five colours, so WS_3(5) >= 1129.
- Upper bound 4,116: Irving (1973), as quoted by Ahmed, Boza, Revuelta, Sanz (2023). The 1973 paper itself was not read.
- No published value for 4 colours and 3 summands was found: not in the 2018 and 2023 papers, and OEIS has no sequence with 6, 24, 94, 369.
- D'Orville, Sim, Wong, Ho, "Modular generalisations of weak Schur numbers" (2025), study the modular versions of these numbers.

## Files
- `v5/eng5.h`   engine: each colour keeps its set, pair sums and differences, so an assignment is a few 512-bit shifts. Needs AVX-512 (VBMI2, VPOPCNTDQ).
- `v5/run5d.cpp` final exhaustive search: tries each piece with four strategies under time limits, then splits it. Stopping loses no finished work.
- `v5/run5c.cpp`, `v5/eng5_run2.h` the version before it (two strategies).
- `v5/run5.cpp`, `v5/eng5_run1.h` the driver and engine that wrote `p369/log` up to about 05:00 UTC on 2026-12-22; `v5/run5b.cpp` same driver with switchable settings.
- `v5/test5.cpp` propagation against brute force. `v5/walk.cpp` steers the search along known colourings and checks every number after every step.
- `v5/bench.cpp`, `v5/bench2.cpp`, `v5/tune.py`, `v5/opensub.py`, `heavy.py` benchmarks, settings search and log analysis.
- `checker/checker.cpp` independent checker: C++17 (GCC), no processor-specific instructions, shares no code with the search, trusts none of its hints. The rules are explained at the top.
- `checker/prove.cpp`, `checker/eng5h.h` the v5 search, sending each step (rule out a value, branch, leave open) to the checker.
- `checker/fuzz.py` damages the hints in random ways and tests that the checker is never fooled. `run_checked.sh` runs search and checker together.
- `checker/control.py` tests the checked 4-colour search against plain backtracking near the known colourings.
- `classes368.py`, `classes368.txt` four overlapping classes that give 2^69 colourings of 1..368, and the search that found them.
- `trace.py`    follows known colourings through a log and shows whether their pieces have been searched.
- `check.py`    brute-force checker of colourings that shares no code with the search.
- `progress.py` checks that a log is a consistent tree and reports what is still open.
- `eng.h`, `run.cpp`, `r369/` first engine and its partial log (124 of 17,905 units). Superseded: it would have taken a week or more.

## Run
    cd v5 && g++ -O3 -march=native -mprefer-vector-width=512 -pthread -o run5d run5d.cpp && cd ../p369
    [ -f log ] || gunzip -k log.gz        # the repository keeps the log compressed
    ../v5/run5d 369 4 4 6900 20 9 log     # N colours threads seconds unitlimit topdepth log ; run again to resume

Search with every step verified (run again to resume):

    cd checker && g++ -O3 -march=native -std=c++17 -pthread -o checker checker.cpp
    g++ -O3 -march=native -mprefer-vector-width=512 -pthread -o prove prove.cpp && cd ..
    ./run_checked.sh 369 4 c369 6850      # N colours folder seconds
    checker/checker final 369 4 c369/log  # do the verified pieces cover everything?

## Why trust the checker
- The search only sends hints. The checker applies each step itself and stops with REJECTED if a claimed contradiction does not appear.
- Its propagation agrees with the definition on 8.7 million values in 27,497 random states (`checker selftest 2 20000`).
- With 3 colours it verifies 1,550 solutions at N = 92, 395 at N = 93 and 0 at N = 94, also with forced splitting and stop/resume.
- With 4 colours at N = 368 (`checker/control.py`): a known colouring is fixed except for 5, 12 or 20 numbers. In 495 tests the checked search and a
  plain backtracking count found exactly the same 98,384 colourings, always including the known one.
- The SAT solver Kissat confirmed 64 random small pieces of the N = 369 run (`checker/satcheck.py`): 48 closed pieces have no colouring, and 16 split pieces
  have none outside their sub-pieces.
- 4,200 runs with damaged hints (3 colours, N = 93 and 94): always rejected, reported as unfinished, or still complete with all solutions found.

## Why trust the engine
- Propagation compared with brute force on over 97,000 random partial colourings (N up to 499): no disagreement.
- With the first engine's settings it searched the same trees: node counts on five logged units agree within 0.02% (score ties), all with 0 solutions.
- The four 368-colourings are never discarded when the search is steered along them: 156,460 walks, 20 million steps, random settings, checked after every step.
- With 3 colours: 1,550 solutions at N = 92, 395 at N = 93, 0 at N = 94, also with forced splitting and with stop/resume.
  A plain backtracking program (`checker/plain3.cpp`) also finds 395 and 0 for N = 93 and 94.

## Licence
MIT, see [LICENSE](LICENSE).
