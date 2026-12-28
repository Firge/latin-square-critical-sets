# Search domains

Run from the root. The saved 89 cases can also be audited directly with `python3 stage/audit.py <stage/survivors.out`. See runs.out for cumulative counters. The short deterministic reproduction is `sh stage/regress.sh`. Optional searches run one worker per command. Use separate output paths. The randomized trajectory depends on the C++ standard library. The saved packings avoid that dependency.

```sh
sh stage/search.sh aligned 9 >build/order10.log
python3 stage/audit.py <build/order10.log
sh stage/search.sh aligned 10 >build/order11.log
sh stage/search.sh twist 9
sh stage/search.sh twist 10
sh stage/search.sh full
sh stage/search.sh ablate
sh stage/search.sh walk
```

Counts are labelled search cases after the stated reductions. No count is a count of nonisomorphic Latin squares. A coverage pass means all complement pairs have some private-trade option. Hall checks whether the options induce a perfect matching between the two neighbor sets at each vertex. Global reconstruction still requires a simultaneous exact cover. All final reconstructions run without a node cap.

## Regular residual graphs

The full matching case is excluded at m ≥ 7 by [a path count](full-matching.md). Otherwise each projection leaves a matching of size m−1. Name the unmatched vertices U=m−1. Two matchings can be made identity by relabelling. The third gives a permutation on the m−1 matched labels, considered up to conjugation and reversal. Alignment means identity.

In the regular aligned case the m+1 active triangles use each matched label once per part and U twice per part. A triangle containing two U's can be replaced by the diagonal at its third vertex to obtain a second packing. If it contains three U's, simply remove it. Thus the six U occurrences occupy distinct positions. Fix them at (0,1), (2,3), (4,5) and assign the other row labels in order. Sort the two columns at the unmatched row. Keep the lexicographically least column word under simultaneous label permutations preserving the two pairs of rows carrying unmatched columns and symbols. Enumerate all remaining symbol permutations and reject pair collisions. This explains the reduction in run.cpp. For m < 5 there are too few slots.

| m | cases | unique residual | coverage | reconstructions |
|---|---:|---:|---:|---:|
| 5 | 25 | 0 | 0 | 0 |
| 6 | 291 | 0 | 0 | 0 |
| 7 | 4,916 | 22 | 22 | 22 |
| 8 | 67,235 | 2,760 | 547 | 211 |
| 9 | 1,090,745 | 123,213 | 89 | 0 |
| 10 | 17,246,120 | 3,417,150 | 0 | 0 |

At m=9 only 16 passed Hall. The independent Python audit reconstructed all 89 residual problems using unrestricted row and column masks, agreed on all usable triangle counts and rejected every exact cover. Elapsed times for m=8,9,10 were 0.23, 19.5 and 957 seconds on this machine with varying concurrent load. Small cyclic-square greedy deletion tests gave sizes 3, 6, 10, 15, 21, 28 at orders 3–8. The aligned order-8 example of size 35 was independently checked. These are regression examples only.

For a single transposition, twist.cpp allows unmatched occurrences to overlap. Pair uniqueness permits at most one overlap per pair of parts. Permuting parts sorts the three overlap indicators. A common triple of three U's would again be removable. For a double U, the third label must move under the transposition, or its diagonal gives the second packing. Fix the overlap positions, canonicalize columns under row relabellings preserving those positions, and try all compatible symbol words and transpositions. The program also permits equal row and symbol labels if the transposition frees the pair. This strictly extends the preliminary SWAP test.

The same enumeration can use a three-cycle or two disjoint transpositions at order 10 by changing the allowed permutation list. Use `sh stage/search.sh cycle3 9` and `sh stage/search.sh double 9`. A sorted overlap profile 000, 100, 110 or 111 specifies which pairs of unmatched vertices share a triple.

| Order | Third matching | Cases | Unique | Coverage | Hall | Hits |
|---|---|---:|---:|---:|---:|---:|
| 10 | Transposition | 37,935,665 | 15,774,985 | 81 | 15 | 0 |
| 10 | Three-cycle | 169,369,361 | 78,237,681 | 0 | 0 | 0 |
| 10 | Two transpositions | 354,846,813 | 166,746,149 | 106 | 35 | 0 |
| 11 | Transposition | 743,000,595 | 367,925,544 | 0 | 0 | 0 |

## Perturbations and insertion

- At m=9 moving one row coordinate of one active packing triple to any different compatible row yielded 66,170,411 trials, 8,304,241 unique residuals and no coverage pass.
- For each unique regular aligned m=9 residual, add any pair-disjoint triangle. Across three shards this gave 15,744,399 unique residuals, 104,614 coverage passes and 6,881 distinct output grids of size 62 before symmetry reduction. The simple insertion test across all 6,881 gave 4,901,977 legal splits at m=10, 1,216,805 unique residuals, 96 coverage passes and zero reconstructions. The extra exchange in the finite chain matters.
- From the same 6,881 grids remove any two active packing triangles and insert any one compatible triangle. The 134,030,224 trials gave 81,712,255 unique residuals, 2,120 coverage passes, 200 Hall passes and zero reconstructions. The analogous 34,528 trials from 79 gave 22,994 unique residuals and no coverage pass.
- For 79, walk.cpp starts from a regular packing plus one extra triangle, then swaps or changes coordinates, retaining unique proposals with simulated annealing. Its score rewards usable clues and penalizes uncovered pairs, single choices and the sum of local matching deficits. Seed 179 gave the saved packing at proposal 1,459,628. In 3,000,000 trials including possible revisits, 683,142 were unique, 239 passed coverage and one reconstructed. A separate 1,000,000-proposal walk targeting 80 had 283,531 unique residuals and no coverage pass.
- Other exploratory order-10 walks tested full exterior matchings (750,000 proposals), a central clue (750,000), a fixed matching edge (1,250,000), and a fixed unmatched row (1,250,000). None passed coverage. These are sample counts, not exclusions.

```sh
for i in 0 1 2; do sh stage/search.sh extra "$i" >"build/plus$i.log"; done
awk '/^HIT/{print $NF}' build/plus*.log | sort -u >build/seeds
sh stage/search.sh reduce 9 <build/seeds
tr -d '\n' <stage/79.txt | sh stage/search.sh reduce 10
c++ -O3 -std=c++20 -DM=10 stage/lift.cpp -o build/lift10
build/lift10 <build/seeds >build/insert.log
```

The fixed-target program in the indexed worktree uses a 128-bit cell mask but still has 81-cell and 9-line arrays. Its Python checker accepts n ≤ 10. Neither limitation is inherited by the certificate path here. wide.hpp uses 128-bit projection and triangle masks, 16-bit option sets and 30 or fewer vertex bits. It rejects over 128 candidate triangles and degrees beyond the sparse counter range. The supplied searches use only sparse projections. Search cutoffs were disabled in exact reconstruction. The order-11 symbol A occurs in the full square and alternatives, with the largest active label 9.
