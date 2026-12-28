# Latin Square Critical Sets

**A 48-entry critical set of order 9**

This repository gives an explicit partial Latin square with 48 clues. It has exactly one completion, and deleting any single clue permits a second completion.

As of 28 December 2026, the latest lower bound listed in [OEIS A063437](https://oeis.org/A063437) and on [Richard Bean's website](https://richardbean.id.au/oeis.html) is 47. The construction improves that bound by one.

<p align="center">
  <img src="docs/witness.svg" alt="The critical set with 48 clues alongside its unique completion, on a nine by nine grid." width="780">
</p>

The result establishes

$$48 \leq \operatorname{lcs}(9) \leq 57.$$

Here, lcs(n) is the largest possible size of a critical set in an order-n Latin square. The upper bound follows from Bean and Mahmoodian's [general bound](https://arxiv.org/abs/math/0107159), n² − 3n + 3. The exact maximum remains open. Computational checks passed. Independent external review and priority confirmation are pending.

## Verify the result

Clone the repository and run the checks with Python 3.10 or later. No additional Python packages or network access are needed.

```sh
git clone https://github.com/Firge/latin-square-critical-sets.git
cd latin-square-critical-sets
python3 independent_check.py
python3 verify.py
python3 check48.py
python3 -m unittest discover -s tests -v
```

The independent checker prints:

```text
PASS: 48 clues, 1 full completion, 48 deletion witnesses, 142 search nodes
```

The [certificate](results/hit48/witness.json) contains the completed square and one alternative completion for each clue deletion. The independent Python checker enumerates all completions directly and verifies each alternative. A separate checker reconstructs a SAT instance with 729 variables and 9,040 clauses. It validates a 15-step refutation of an alternative completion.

Check the [LRAT](results/hit48/unique.lrat) and [DRAT](results/hit48/unique.drat) proofs with the included third-party tools:

```sh
make external
```

## The construction

A dot denotes an empty cell. The symbols are 0 through 8.

<table>
<tr><th>48 clues</th><th>Unique completion</th></tr>
<tr><td><pre>.354127..
2.67340..
5..10643.
620..154.
1675..32.
40362..7.
741.53.0.
.5.06721.
.........</pre></td><td><pre>835412760
286734051
578106432
620871543
167580324
403628175
741253806
354067218
012345687</pre></td></tr>
</table>

The [deletion witnesses](results/hit48/deletions.csv) use zero-based row and column indices. Every alternative preserves the other 47 clues.

## Search

The search works with triples (row, column, symbol) and their pair projections. The search fixes seven diagonal triples and adds nine further triples. Exact cover reconstructs compatible clue sets.

The initial successful interval can be reproduced with a C++20 compiler:

```sh
make build/aligned CXXFLAGS='-std=c++20 -O3'
build/aligned 129 130 | grep '^HIT '
```

See [search and reproduction notes](docs/search.md) for the full restricted-family search and certificate regeneration. The earlier attempts to find 49 clues did not produce a verified example. They do not rule out 49.

## Provenance

Artyom Sokolov initiated this investigation and directed the computational search. The initial result was found on 25 December 2026 UTC using GPT-6.3 Astra in Persistent mode. The verification code and certificates were generated and checked in a separate pass.

The preceding 47-entry example is Richard Bean's construction from the [October 2026 OEIS update](https://oeis.org/A063437/a063437_5.txt), with symbols relabelled from 1–9 to 0–8. The baseline, small-order controls and third-party proof checkers are included for comparison. The checkers retain their original [MIT license](third_party/drat-trim/LICENSE).

### References

- Richard Bean and E. S. Mahmoodian. [A new bound on the size of the largest critical set in a Latin square](https://arxiv.org/abs/math/0107159). *Discrete Mathematics*, 267 (2003), 13–21.
- [OEIS A063437](https://oeis.org/A063437), largest critical sets in Latin squares.
- [Richard Bean's computational results](https://richardbean.id.au/oeis.html).
- [DRAT-trim](https://github.com/marijnheule/drat-trim), SAT proof verification.

For citation metadata, see [CITATION.cff](CITATION.cff). For the Russian summary, see [README.ru.md](README.ru.md).
