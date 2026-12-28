# Reproduce the computation

## Search a restricted family

The residual graph represents the three pair projections of a partial Latin square. The aligned search fixes seven diagonal triples and enumerates nine additional triples. It checks unique completion and clue necessity in the residual graph before reconstructing compatible clue grids.

```sh
make build/aligned CXXFLAGS='-std=c++20 -O3'
build/aligned 129 130 > reproduced.log
grep '^HIT ' reproduced.log
```

The first successful case in this interval reproduces the grid in `data/hit48.txt`. A full run of this restricted family uses 5,040 permutation indices:

```sh
mkdir -p logs results
build/aligned 0 5040 > logs/aligned.log
make build/classes build/core CXXFLAGS='-std=c++20 -O3'
build/classes count < logs/aligned.log > results/classes.csv
python3 src/catalog.py build
python3 tests/crosscheck.py
```

The catalog and class counts are exploratory artifacts. This family does not cover every Latin square of order 9. The incomplete searches in `src/thin.cpp` and `src/regular.cpp` are starting points for the next search, not exclusion proofs.

## Generate a fresh certificate

```sh
python3 src/pilot.py data/hit48.txt regenerated
python3 src/sat.py regenerated
python3 verify.py regenerated
```

The reference solver enumerates completions without the residual-graph algorithm. The SAT generator encodes the Latin square constraints, fixes the clues and rules out the original completion. An unsatisfiability proof excludes any other completion.

The `independent_check.py` verifier uses only row and column sets. For each clue it checks a concrete alternative completion that differs at that cell while satisfying the other clues. Together with uniqueness, those witnesses establish minimality under inclusion.

The 47-entry reference is extracted from [Bean's original file](https://oeis.org/A063437/a063437_5.txt); the original downloaded file is not redistributed. The source extractor expects `external/a063437_5.txt` with SHA-256 `f116702018c36ca77446c663ab4e41d079e59966d16a4cee0d31e5e94e5cfa45`.
