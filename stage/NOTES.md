# Local research checkpoint · orders 10 and 11

The finite chain in construction.py starts at data/hit48.txt and produces bridge62.txt and 79.txt. The last two have 62 and 79 clues. These are lower-bound witnesses. [OEIS A063437](https://oeis.org/A063437) lists 61 and 75 in Richard Bean's 2026 update. Independent priority and external review are open. No universal bound follows.

Run from the worktree root with Python 3.10+, C++20 with unsigned 128-bit integers, make and a C compiler.

```sh
sh stage/regress.sh
python3 stage/structure.py
(cd stage && shasum -a 256 -c SHA256SUMS)
```

All grids are row-major, zero-based, with a dot for a blank and A for ten. Each certificate directory has witness.json (grid, latin, clues, alternatives in clue order), alternative.cnf and two refutations. The CNF enforces exactly one choice for each pair, the clues and a clause blocking the entire solution. The script regenerates the files, compares bytes and calls the repository's external LRAT and DRAT checkers. A separate set-based full-grid DFS checks uniqueness and validates every alternative. It takes 202 nodes for bridge62 and 241 for 79. The CNFs have 13,863 and 20,408 clauses, with 15 and 19 RUP additions. A one-line proof prefix and corrupt grids, solutions, clues and alternatives are negative controls. The other certified examples are 62 (first search hit), lift62 (simpler insertion) and 78 (earlier order-11 result).

See [search domains and counts](SEARCH.md) and [the exclusion for full matchings](full-matching.md). The regular aligned constructions failed at both orders. The other tested matching permutations also failed. Neither result excludes 63 or 80 globally. The next controlled comparison is an order-10 four-cycle against two disjoint transpositions, which move the same number of labels. The latter left 35 cases through the local matching test.

## Why the construction works

Use three parts for rows, columns and symbols. In each, label the special vertex m=n−1. Leave every pair incident to a special vertex free. Inside, take the three pair projections G of the triples in a .pack file and of (i,i,i) for 0 ≤ i < m−1. The packing and diagonal projections are disjoint. The diagonals specify matching edges, not solution triples.

A residual completion selects edge-disjoint active triangles in G. At each active vertex v, the two incident projections have the same degree d. At most one edge on either side can remain for a special vertex. Thus at least d−1 triangles must use v. The remaining edges are matchings of equal size. Their size is m if the special vertices occur together and m−1 otherwise, since the special-special pairs then require three triples each containing two special vertices. Conversely such matchings force the exterior uniquely. Each remaining edge takes the opposite special vertex. For size m−1 the unmatched vertex of each part takes the two other specials. This proves the search rule allowing at most one vertex per part to exceed its lower bound by one.

For each possible clue triple in the complement, restore its three edges and prohibit that triple. A feasible packing now gives a private alternative. This test is independent of the other clues because the residual pair sets are fixed. To reconstruct, cover every complement pair exactly once with triples passing the test. The result is a partial Latin square. Its original residual packing proves uniqueness when it is the only one, and the private alternatives prove inclusion minimality. The independent certificates check both properties without these reductions.

| Packing | m | Edges per projection | Active triangles | Usable / possible clues | Reconstruction nodes |
|---|---:|---:|---:|---:|---:|
| 48 | 8 | 16 | 16 | 174 / 208 | 48 |
| bridge62 | 9 | 19 | 22 | 264 / 317 | 62 |
| 79 | 10 | 21 | 25 | 366 / 480 | 1,016 |

The inserted label replaces the row, column and symbol in three different triples. Their displaced coordinates form one new triple. A swap exchanges row coordinates. Read each rewrite as a whole. Intermediate lists need not themselves define a valid residual graph.

1. In 48 swap the column and symbol parts and map labels 01234567 to 35204617. Exchange rows of 074 and 651. Insert a gap at label 1 by incrementing all labels ≥1. Split 804, 428, 853 with label 1. Exchange rows of 547 and 230, then add 748.
2. Increment labels ≥2. Split 896, 519, 105 with label 2. Exchange rows of 358 and 789.

This sequence was recovered backward from 79 and checked forward. Both new graphs have one degree-three vertex per part, all others degree two. Each projection is connected. The exceptional triples are 748 and 859. Removing them keeps a unique residual packing but leaves 3 and 29 complement pairs without usable clues. Of 333 and 500 possible single-triple insertions, respectively, only {143,748} and {859} allow reconstruction. In 48 the projection cycle lengths are (8,8), (16), (4,12). All three tripartite graphs are connected. Enumerating all deletion completions gives minimum private volumes 4–31, 4–34 and 6–40, respectively. Only 2, 2 and 0 clues admit private intercalates. See structure.out.

For a simpler 48 to lift62 step, change 7 to 8, split 086, 561, 803 with 7 and add 312. The regression uses insertion before exchanging labels 7 and 8, which preserves the exact-cover tie order for the saved grid.
