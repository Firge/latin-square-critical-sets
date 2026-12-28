#!/bin/sh
set -eu
d=$(mktemp -d)
trap 'rm -rf "$d"' EXIT
make build/lrat-check build/drat-trim
for k in "$@"; do
 python3 stage/check.py "stage/$k/witness.json"
 python3 stage/pilot.py "stage/$k.txt" "$d"
 python3 stage/sat.py "$d"
 for f in witness.json alternative.cnf unique.lrat unique.drat; do cmp "$d/$f" "stage/$k/$f"; done
 build/lrat-check "$d/alternative.cnf" "$d/unique.lrat" | grep '^c VERIFIED$'
 build/drat-trim "$d/alternative.cnf" "$d/unique.drat" | tr '\r' '\n' | grep '^s VERIFIED'
done
# A truncated derivation cannot establish UNSAT.
head -n 1 "$d/unique.lrat" >"$d/broken.lrat"
if build/lrat-check "$d/alternative.cnf" "$d/broken.lrat" | grep -q '^c VERIFIED$'; then exit 1; fi
head -n 1 "$d/unique.drat" >"$d/broken.drat"
if build/drat-trim "$d/alternative.cnf" "$d/broken.drat" | tr '\r' '\n' | grep -q '^s VERIFIED'; then exit 1; fi
echo 'PASS truncated proofs rejected'
