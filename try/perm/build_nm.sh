#!/bin/sh
# usage: try/perm/build_nm.sh LO HI > list   (game diff LO..HI rows of try/am/results.txt still INCLUDE_ASM: "fn diff instrs")
python3 tools/candidates.py --game 2>/dev/null | awk '{print $3}' | sort -u > /tmp/.nm_game.$$
awk -v lo="$1" -v hi="$2" '$3 ~ /^diff=/ {d=substr($3,6)+0; if (d>=lo && d<=hi) print $1, d, $4}' try/am/results.txt | sort -k1,1 | join - /tmp/.nm_game.$$ | sort -k2,2n -k3,3n
rm -f /tmp/.nm_game.$$
