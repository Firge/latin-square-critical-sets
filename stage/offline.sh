#!/bin/sh
set -eu
d=$(mktemp -d)
trap 'rm -rf "$d"' EXIT
unzip -q critical-sets-local.zip -d "$d"
cd "$d"
(cd stage && shasum -c SHA256SUMS -a 256)
sh stage/regress.sh
python3 stage/structure.py >computed.out
cmp stage/structure.out computed.out
