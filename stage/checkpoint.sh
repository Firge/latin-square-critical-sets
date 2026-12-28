#!/bin/sh
set -eu
cd stage
shasum -a 256 *.md *.out *.cpp *.hpp *.py *.sh *.txt *.pack [0-9][0-9]/* lift62/* bridge62/* >SHA256SUMS
shasum -a 256 -c SHA256SUMS
