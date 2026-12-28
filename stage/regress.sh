#!/bin/sh
set -eu
mkdir -p build
for m in 8 9 10; do
 case "$m" in
  8) k=48; grid=data/hit48.txt;;
  9) k=62; grid=stage/62.txt;;
  10) k=78; grid=stage/78.txt;;
 esac
 for src in replay run; do
  c++ -std=c++20 -O3 -DM="$m" stage/$src.cpp -o build/$src$m
 done
 build/replay$m <stage/$k.pack >build/grid$k
 diff -b "$grid" build/grid$k
done
python3 stage/tests.py
python3 stage/construction.py
build/replay10 <stage/79.pack >build/grid79
diff stage/79.txt build/grid79
sh stage/verify.sh 62 78 79 lift62 bridge62
c++ -std=c++20 -O3 -DM=9 stage/lift.cpp -o build/lift9
build/lift9 plus <data/hit48.txt >build/lift9.log
python3 stage/align.py 10 <build/lift9.log | fold -w10 >build/lift62.txt
diff stage/lift62.txt build/lift62.txt
for m in 5 6 7; do
 c++ -std=c++20 -O3 -DM=$m stage/run.cpp -o build/run$m
 build/run$m 0 1 >build/small$m.log
 tail -2 build/small$m.log
done
awk '/^HIT/{print $NF;exit}' build/small7.log >build/35.txt
python3 stage/pilot.py build/35.txt build/test35
python3 stage/check.py build/test35/witness.json
build/lrat-check results/hit48/alternative.cnf results/hit48/unique.lrat | grep '^c VERIFIED$'
build/drat-trim results/hit48/alternative.cnf results/hit48/unique.drat | tr '\r' '\n' | grep '^s VERIFIED'
