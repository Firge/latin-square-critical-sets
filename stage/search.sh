#!/bin/sh
# Optional longer reproductions. Each command runs one CPU worker.
set -eu
mkdir -p build
compile() {
 c++ -std=c++20 -O3 -DM="$m" "$@" -o build/research"$m"
}
case "$1" in
 aligned) m=$2; compile -DAUDIT stage/run.cpp; build/research"$m" 0 1;;
 twist|cycle3|double) m=$2; case "$1" in
 cycle3) compile -DMOVED=3 stage/twist.cpp;;
 double) compile -DMOVED=4 -DDOUBLES stage/twist.cpp;;
 *) compile stage/twist.cpp;; esac
 for overlap in '1 1 1' '1 1 0' '1 0 0' '0 0 0'; do
  build/research"$m" $overlap
 done;;
 extra) m=9; compile -DEXTRA stage/run.cpp; build/research9 "$2" 3;;
 walk) m=10; compile -DHALL stage/walk.cpp; build/research10 1 179 1200;;
 move) m=9; compile -DMOVE stage/run.cpp; build/research9 0 1;;
 reduce) m=$2; compile stage/reduce.cpp; build/research"$m";;
 full) for m in 3 4 5 6 7 8 9 10; do compile stage/full.cpp; build/research"$m"; done;;
 ablate) for m in 9 10; do compile stage/ablate.cpp
 if [ "$m" = 9 ]; then build/research9 <stage/bridge62.pack; else build/research10 <stage/79.pack; fi
 done;;
 *) exit 2;;
esac
