#!/bin/bash
# repr/c's reading of floating constants past every floating type's range (c-float-huge-1224, doc/c/SPEC.md §8.3): each of
# test/c/float-huge-read.c's constants read into the form test/c/float-huge-read.ae holds -- 1E+5100M or 1E-5100M in its type's
# (lit T ...), the same infinity or zero gcc 15.2 gives with its -Woverflow warning, a zero mantissa 0.0, one within the range
# exact and unchanged -- and its reprint (bin/repr-c reprint --reread) the source byte for byte in mode :full, the :lines print
# read again into the same forms. Before, 0x1p4294967297 and 0x0p99999999999L threw (their exponents read into an int),
# 0x1p-1000000000L ran out of memory and 1e3000000000 threw in BigDecimal's reading, as 1e3000000000DD did (a decimal type's
# constant past _Decimal128's range now 1E+6200M or 1E-6250M, a zero one 0E+6200M or 0E-6250M, its quantum by its exponent's
# sign). And test/c/macro-lines-read.c (c-pp-dg-1224): a macro's call kept as text over a line's end, whose words the :lines print had
# joined (`va_arg(ap, unsigned` NEWLINE `int)` was "unsignedint"), and macros' names of other characters. And test/c/c90-read.c with its system
# header c90-read.h, in strict C90; test/c/atomic-read.c, the qualifier _Atomic and the specifier _Atomic(T). Last, a file rewritten between two reads of one process (test/repr/c/pp_file_cache_test.ae). Run under ulimit -v 4 GiB.
set -uo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/tools.bash"
w=$root/.tmp/float-huge-read; rm -rf "$w"; mkdir -p "$w"
bad=0
# row NAME [OPTION...]: test/c/NAME.c's forms are test/c/NAME.ae's, its reprint the source in mode :full, its :lines print read again the same forms
row() {
  local n=$1 st src=$root/test/c/$1.c; shift
  (ulimit -v 4194304; "$root/bin/repr-c" read "$@" "$src") > "$w/forms.ae" 2> "$w/read.err"; st=$?
  if [ "$st" = 0 ] && cmp -s <(grep -v '^(in-ns ' "$w/forms.ae") "$root/test/c/$n.ae"; then echo "ok:  $n: the forms"
  else echo "BAD: $n: the forms (read exits $st: $(grep -v 'warning\|Auto-box\|recur arg' "$w/read.err" | grep -m1 -i 'error\|exception'))"; bad=1; fi
  (ulimit -v 4194304; "$root/bin/repr-c" reprint --reread "$@" -o "$w/out" "$src") > "$w/reprint.out" 2> "$w/reprint.err"
  if grep -q "^$n.c"$'\tok\tequal\twritten\tequal\t' "$w/reprint.out"; then echo "ok:  $n: the reprint (:full byte for byte, :lines reread equal)"
  else echo "BAD: $n: the reprint: $(head -1 "$w/reprint.out")"; bad=1; fi
}
mkdir -p "$w/out"; cp "$root/test/c/c90-read.h" "$w/out/" # (a reprint is read again there)
row float-huge-read
row macro-lines-read
row c90-read --std c90
row atomic-read
# without -o the prints went into the working directory with no word (c-names-1224)
if "$root/bin/repr-c" reprint "$root/test/c/c90-read.c" > "$w/noout" 2>&1; then echo "BAD: reprint without -o: taken"; bad=1
elif grep -q 'reprint: -o DIR is missing' "$w/noout"; then echo "ok:  reprint without -o: refused"; else echo "BAD: reprint without -o: $(tail -1 "$w/noout")"; bad=1; fi
# an option `read` refuses is refused by `pp` too (-traditional-cpp was preprocessed as ISO C with no word)
if (ulimit -v 4194304; "$root/bin/repr-c" pp --text -traditional-cpp "$root/test/c/c90-read.c") > "$w/pp.out" 2> "$w/pp.err"; then echo "BAD: pp -traditional-cpp: taken"; bad=1
elif grep -q 'refused: option -traditional-cpp: not modelled' "$w/pp.err" && [ ! -s "$w/pp.out" ]; then echo "ok:  pp -traditional-cpp: refused by name"
else echo "BAD: pp -traditional-cpp: $(tail -1 "$w/pp.err")"; bad=1; fi
if (ulimit -v 4194304; arbace_tool -p "$root/test" -m repr.c.pp-file-cache-test "$w/cache") > "$w/cache.out" 2>&1; then echo "ok:  $(tail -1 "$w/cache.out")"
else echo "BAD: pp-file-cache-test: $(tail -1 "$w/cache.out")"; bad=1; fi
[ "$bad" = 0 ] && echo "float-huge-read: ok" || { echo "float-huge-read: bad"; exit 1; }
