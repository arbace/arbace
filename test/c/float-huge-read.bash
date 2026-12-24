#!/bin/bash
# repr/c's reading of floating constants past every floating type's range (c-float-huge-1224, doc/c/SPEC.md §8.3): each of
# test/c/float-huge-read.c's constants read into the form test/c/float-huge-read.ae holds -- 1E+5100M or 1E-5100M in its type's
# (lit T ...), the same infinity or zero gcc 15.2 gives with its -Woverflow warning, a zero mantissa 0.0, one within the range
# exact and unchanged -- and its reprint (bin/repr-c reprint --reread) the source byte for byte in mode :full, the :lines print
# read again into the same forms. Before, 0x1p4294967297 and 0x0p99999999999L threw (their exponents read into an int),
# 0x1p-1000000000L ran out of memory and 1e3000000000 threw in BigDecimal's reading, as 1e3000000000DD did (a decimal type's
# constant past _Decimal128's range now 1E+6200M or 1E-6250M, a zero one 0E+6200M or 0E-6250M, its quantum by its exponent's
# sign); and test/c/float-huge-refused.c, a decimal suffix on a hexadecimal constant, refused by name. Run under ulimit -v 4 GiB.
set -uo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
w=$root/.tmp/float-huge-read; rm -rf "$w"; mkdir -p "$w"
src=$root/test/c/float-huge-read.c
bad=0
(ulimit -v 4194304; "$root/bin/repr-c" read "$src") > "$w/forms.ae" 2> "$w/read.err"; st=$?
if [ "$st" = 0 ] && cmp -s <(grep -v '^(in-ns ' "$w/forms.ae") "$root/test/c/float-huge-read.ae"; then echo "ok:  the forms"
else echo "BAD: the forms (read exits $st: $(grep -v 'warning\|Auto-box\|recur arg' "$w/read.err" | grep -m1 -i 'error\|exception'))"; bad=1; fi
(ulimit -v 4194304; "$root/bin/repr-c" reprint --reread -o "$w/out" "$src") > "$w/reprint.out" 2> "$w/reprint.err"
if grep -q $'^float-huge-read.c\tok\tequal\twritten\tequal\t' "$w/reprint.out"; then echo "ok:  the reprint (:full byte for byte, :lines reread equal)"
else echo "BAD: the reprint: $(head -1 "$w/reprint.out")"; bad=1; fi
(ulimit -v 4194304; "$root/bin/repr-c" read "$root/test/c/float-huge-refused.c") > "$w/refused.out" 2> "$w/refused.err"; st=$?
if [ "$st" != 0 ] && grep -q 'refused (literal): convert: a decimal floating suffix on a hexadecimal constant' "$w/refused.err" "$w/refused.out"
then echo "ok:  float-huge-refused.c refused by name"
else echo "BAD: float-huge-refused.c not refused by name (read exits $st: $(grep -v 'warning\|Auto-box\|recur arg' "$w/refused.err" | grep -m1 -i 'error\|exception\|refused'))"; bad=1; fi
[ "$bad" = 0 ] && echo "float-huge-read: ok" || { echo "float-huge-read: bad"; exit 1; }
