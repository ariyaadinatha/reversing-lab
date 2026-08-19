#!/usr/bin/env bash
# Rebuild the whole ladder. Run from anywhere.
set -euo pipefail

SRC="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(dirname "$SRC")"
cd "$SRC"

# level 9's source is generated: the payload is compiled, extracted and encrypted
python3 gen_level09.py

# stripped levels hide their symbols; the rest keep them
strip_levels=" 05 07 10 "

for n in 01 02 03 04 05 06 07 08 09 10; do
    mkdir -p "$ROOT/level$n"
    opts=(-O1 -no-pie)
    [[ "$n" == "01" || "$n" == "02" || "$n" == "03" || "$n" == "04" || "$n" == "06" ]] && opts=(-O0 -no-pie)
    [[ "$strip_levels" == *" $n "* ]] && opts+=(-s)
    gcc "${opts[@]}" -o "$ROOT/level$n/level$n" "level$n.c"
    printf 'built level%s  %s\n' "$n" "${opts[*]}"
done

echo
echo "--- flag leak check (each must print 0) ---"
for n in 02 03 04 05 06 07 08 09 10; do
    c=$(strings "$ROOT/level$n/level$n" | grep -c 'flag{' || true)
    printf 'level%s plaintext flags in binary: %s\n' "$n" "$c"
done
