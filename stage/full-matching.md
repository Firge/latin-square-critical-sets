# Draft argument: a regular full matching cannot work for m ≥ 7

This argument applies only to the stated residual-graph family. External mathematical review is pending.

Assume one empty row, column and symbol, with two missing active pairs per vertex in each projection. Suppose the solution puts the three special vertices together. Its active triples on the holes form a perfect matching T of m triples. Independently relabel each part so that T consists of (i,i,i). Each remaining projection is a perfect matching disjoint from the diagonal.

An active triangle using none of the T edges would give a second solution. Add it to T and complete the resulting three matchings of size m−1 using the special vertices. A different triangle using a T edge has exactly one such edge, so it changes a single coordinate of some (i,i,i). Call this a mixed triangle based at i. There is at most one per i. For a fixed unchanged edge its other two matching edges determine the changed coordinate uniquely. Two different changes at i would thus change different coordinates. They are edge-disjoint and replacing (i,i,i) by both covers every vertex at least once with m+1 triangles, again giving a second solution. Write h for the number of mixed triangles.

An open path consists of two hole edges through a vertex whose endpoints form a clue pair. Count paths separately for each choice of middle part. Each of the 3m vertices is the middle of four paths. Each of the m+h triangles closes three paths. Thus the number of open paths is 9m−3h. Each belongs to exactly one clue through its endpoint pair.

Deleting an essential clue frees three pairs. A private completion omits the clue triple itself. Any newly available active triangle therefore uses exactly one freed pair and corresponds to an open path of that clue. The old triangles contribute at most m edge-disjoint choices since each uses a diagonal edge and all options with the same base conflict. The new lower bounds sum to m+1 in each part, so every clue needs at least one path.

Suppose a clue has just one path, with middle vertex t in part P. The private solution must use that triangle and exactly m old triangles, one per base. In P the new triangle supplies t, which differs from the clue's P coordinate. The lower bounds are attained exactly, so the old triangle based at t must change its P coordinate. This requires a mixed triangle based at t changing P. Each such mixed triangle accounts for at most three single-path clues, because at most three open paths go through t in P (the diagonal already closes one). Hence at most 3h clues have only one path.

Counting the paths required by all m(m−2) clues gives

    2m(m−2) − 3h ≤ 9m − 3h.

This forces m ≤ 6. The proof does not assume alignment. It only covers the case in which the three special vertices occur together in the solution. The successful examples use exterior matchings of size m−1.

As a check, full.cpp enumerates all triples of derangements at m=3,4,5 and samples 20,000 at each m=6 through 10. For unique packings it checks the mixed-triangle restriction, the path count and the implication for every usable single-path clue. See full.out for m, systems, unique, usable single-path triangles and successful reconstructions.
