# Latin Square Critical Sets

Large critical sets of orders 9, 10 and 11, with independently checkable certificates.

A critical set is a partially filled Latin square with exactly one completion. Removing any one of its clues must admit another completion. Write lcs(n) for the largest size of a critical set of order n.

| Order | Previous lower bound | Verified size | Known upper bound | Certificate |
|:-----:|:--------------------:|:-------------:|:-----------------:|:------------|
| 9 | 47 | **48** | 57 | [48](results/hit48/witness.json) |
| 10 | 61 | **62** | 73 | [62](stage/bridge62/witness.json) |
| 11 | 75 | **79** | 91 | [79](stage/79/witness.json) |

The comparison is against [OEIS A063437](https://oeis.org/A063437) as of 29 December 2026 (China time). The upper bounds are from Bean and Mahmoodian's [general bound](https://arxiv.org/abs/math/0107159), n² − 3n + 3. These examples improve lower bounds; they do not establish the exact maxima. External review and priority confirmation are pending.

<p align="center">
  <img src="docs/chain.svg" alt="Critical sets of orders 9, 10 and 11 with respectively 48, 62 and 79 clues." width="850">
</p>

The three examples are connected by a finite sequence of operations on tripartite residual graphs. The order-9 packing can be transformed into an order-10 packing, and then into an order-11 packing, using relabelling, coordinate exchanges, triple splitting and one additional triple. The [construction and proof certificates](stage/NOTES.md) explain the sequence and its current limitations. A general extension theorem remains open.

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

The independent checker for order 9 prints:

```text
PASS: 48 clues, 1 full completion, 48 deletion witnesses, 142 search nodes
```

The [certificate](results/hit48/witness.json) contains the completed square and one alternative completion for each clue deletion. The independent Python checker enumerates all completions directly and verifies each alternative. A separate checker reconstructs a SAT instance with 729 variables and 9,040 clauses. It validates a 15-step refutation of an alternative completion.

For the new examples, run the independent full-grid checker and regenerate and check their complete SAT certificates:

```sh
python3 stage/check.py stage/bridge62/witness.json
python3 stage/check.py stage/79/witness.json
sh stage/verify.sh bridge62 79
```

The last command needs a C compiler and Make. To reproduce the finite chain, check the other saved examples, and run negative controls, use `sh stage/regress.sh` (also requires a C++20 compiler supporting unsigned 128-bit integers). All verification runs offline.

Check the [LRAT](results/hit48/unique.lrat) and [DRAT](results/hit48/unique.drat) proofs with the included third-party tools:

```sh
make external
```

## The order-9 construction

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

See [order-9 search notes](docs/search.md) and [the extension study](stage/SEARCH.md) for the restricted search domains, code and benchmarks. Attempts to find 49, 63 and 80 clues in orders 9, 10 and 11 respectively did not produce verified examples. The explored domains do not exclude those sizes globally. The extension study also contains a [draft counting argument](stage/full-matching.md) excluding one regular residual-graph family, subject to external review.

## Provenance

Artyom Sokolov initiated this investigation and directed the computational search. The initial result was found on 25 December 2026 UTC using GPT-6.3 Astra in Persistent mode. The finite extension was found on 28 December 2026 UTC with the same model. Search and verification code were generated with AI assistance; the examples were rechecked with independent algorithms and external SAT proof checkers.

The preceding 47-entry example is Richard Bean's construction from the [October 2026 OEIS update](https://oeis.org/A063437/a063437_5.txt), with symbols relabelled from 1–9 to 0–8. The baseline, small-order controls and third-party proof checkers are included for comparison. The checkers retain their original [MIT license](third_party/drat-trim/LICENSE).

### References

- Richard Bean and E. S. Mahmoodian. [A new bound on the size of the largest critical set in a Latin square](https://arxiv.org/abs/math/0107159). *Discrete Mathematics*, 267 (2003), 13–21.
- [OEIS A063437](https://oeis.org/A063437), largest critical sets in Latin squares.
- [Richard Bean's computational results](https://richardbean.id.au/oeis.html).
- [DRAT-trim](https://github.com/marijnheule/drat-trim), SAT proof verification.

For citation metadata, see [CITATION.cff](CITATION.cff). For the Russian summary, see [README.ru.md](README.ru.md).
