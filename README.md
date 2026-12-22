# WS_3(4): the 4-colour weak Schur number for a + b + c = d

Colour 1..N with 4 colours so that no colour contains four different numbers with a + b + c = d.
L = the largest such N. In the literature's convention WS_3(4) = L + 1.
Known smaller cases: WS_3(2) = 24, WS_3(3) = 94 (OEIS A365191; Ahmed, Boza, Revuelta, Sanz 2023).

## Status
- **Proved: L >= 368**, so WS_3(4) >= 369. Four explicit colourings: `w_368_*.txt`. Check with `python3 check.py w_368_*.txt`.
- **Computed: L <= 368**, so WS_3(4) = 369. The exhaustive search at N = 369 finished on 2026-12-22 at about 07:19 UTC: all 21,554
  top-level pieces closed, 0 solutions, 7,939,492,085 nodes, 72,805 CPU-seconds. `python3 progress.py p369/log` prints PROVED.
  sha256 of the uncompressed log: `e786d6cf81bf42f34680b67b3afeabf4399859da03601fbe53f1b34232121ee0`.
- This is a computer proof that relies on the search program: that log records which pieces were closed, but cannot be checked without trusting
  the engine. It was written by successive versions (run5, run5c, run5d).
- **In progress:** a fresh N = 369 run (`c369/`) in which a separately written checker (`checker/checker.cpp`) re-derives every step.
- Then: finish the run at N = 368 with other settings (`p368/`), which must find the known colourings; none may extend to 369.

## Published bounds, as far as we know
- Lower bound 304: Boza, Revuelta, Sanz, "A general lower bound on the weak Schur number" (2018), Lemma 3.1 and Theorem 3.2.
- Upper bound about 4,116: Irving, "An extension of Schur's theorem on sum-free partitions" (1973), Theorem 2.
- No published exact value was found. All of this comes from a literature search by another AI model that saw only excerpts of the papers; the
  arithmetic was redone here, the papers were not read. Not yet read by anyone involved: D'Orville, Sim, Wong, Ho, "Modular generalisations of
  weak Schur numbers" (2025), where the value would appear as WS(4,3) = 368.

## Files
- `v5/eng5.h`   engine: each colour keeps its set, pair sums and differences, so an assignment is a few 512-bit shifts. Needs AVX-512 (VBMI2, VPOPCNTDQ).
- `v5/run5d.cpp` final exhaustive search: tries each piece with four strategies under time limits, then splits it. Stopping loses no finished work.
- `v5/run5c.cpp`, `v5/eng5_run2.h` the version before it (two strategies).
- `v5/run5.cpp`, `v5/eng5_run1.h` the driver and engine that wrote `p369/log` up to about 05:00 UTC on 2026-12-22; `v5/run5b.cpp` same driver with switchable settings.
- `v5/test5.cpp` propagation against brute force. `v5/walk.cpp` steers the search along known colourings and checks every number after every step.
- `v5/bench.cpp`, `v5/bench2.cpp`, `v5/tune.py`, `v5/opensub.py`, `heavy.py` benchmarks, settings search and log analysis.
- `checker/checker.cpp` independent checker: standard C++17, shares no code with the search, trusts none of its hints. The rules are explained at the top.
- `checker/prove.cpp`, `checker/eng5h.h` the v5 search, sending each step (rule out a value, branch, leave open) to the checker.
- `checker/fuzz.py` damages the hints in random ways and tests that the checker is never fooled. `run_checked.sh` runs search and checker together.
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
- 4,000 runs with damaged hints (3 colours, N = 93 and 94): always rejected, reported as unfinished, or still complete with all solutions found.

## Why trust the engine
- Propagation compared with brute force on over 97,000 random partial colourings (N up to 499): no disagreement.
- With the first engine's settings it searched the same trees: node counts on five logged units agree within 0.02% (score ties), all with 0 solutions.
- The four 368-colourings are never discarded when the search is steered along them: 156,460 walks, 20 million steps, random settings, checked after every step.
- With 3 colours: 1,550 solutions at N = 92, 395 at N = 93, 0 at N = 94, also with forced splitting and with stop/resume.
  The 395 were earlier found to be the same set as a separate SAT-based enumeration.
