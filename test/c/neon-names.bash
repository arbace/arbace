#!/bin/bash
# The type names gcc's compiler itself has on aarch64, read and printed (arbace.c.target's :type-names, doc/c/SPEC.md §11.3), and where a
# declaration hides a typedef's name on any machine (§5.2): the texts of
# test/c/neon-names make the round trip, each for its machine, and a planted fault for each is caught (test/c/neon-names.ae). No gcc runs.
#   --gcc   besides, by hand: gcc at its pin (bin/repr-c gcc which) is asked. On aarch64, for each name: a type, hidden by a block's variable; and
#           on its own machine each text and its print make the same object, to the byte.
set -uo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/tools.bash"
out=$root/.tmp/neon-names st=0; mkdir -p "$out"
run() { (ulimit -v 6291456; export GOMEMLIMIT=3GiB; arbace_tool "$root/test/c/neon-names.ae" "$root" "$out") 2>&1 | grep -v 'Reflection warning\|recur arg\|^Auto-boxing'; return "${PIPESTATUS[0]}"; }
ARBACE_C_READ_MUTANT=type-names run || st=1
run || st=1
if [ "${1:-}" = --gcc ] && [ "$st" = 0 ]; then # (after a fault the prints there may be an earlier run's)
  gcc=$("$root/bin/repr-c" gcc which | sed -n 's/^gcc //p'); [ -n "$gcc" ] || { echo "BAD: no gcc at its pin"; exit 1; }
  case $("$gcc" -dumpmachine) in aarch64*) files="hidden:gnu11 uses:gnu11 hides:gnu17 again:gnu17 apart:gnu17 bracketed:gnu23" ;; x86_64*) files="ordinary:gnu89 hides:gnu17 again:gnu17 apart:gnu17 bracketed:gnu23" ;; *) files= ;; esac
  for f in $files; do
    s=${f#*:} f=${f%:*}
    for d in "$root/test/c/neon-names" "$out"; do (cd "$d" && "$gcc" -std="$s" -O2 -w -frandom-seed=1 -c "$f.c" -o "$out/$f.$([ "$d" = "$out" ] && echo print || echo text).o") || st=1; done
    if cmp "$out/$f.text.o" "$out/$f.print.o"; then echo "ok:  gcc: $f.c and its print: one object, $(stat -c %s "$out/$f.text.o") bytes"; else echo "BAD: gcc: $f.c and its print"; st=1; fi
  done
  case $files in *uses*)
    n=0; while read -r t; do
      printf '#pragma GCC aarch64 "arm_neon.h"\n#pragma GCC aarch64 "arm_sve.h"\n#pragma GCC aarch64 "arm_acle.h"\ntypedef %s ask; int f (void) { int %s = 1; return %s; }\n' "$t" "$t" "$t" | "$gcc" -std=gnu11 -fsyntax-only -x c - 2> "$out/gcc.err" && n=$((n + 1)) || { echo "BAD: gcc: $t: $(head -1 "$out/gcc.err")"; st=1; }
    done < "$out/names"; echo "ok:  gcc: $n names are types there, and a block hides each" ;; esac
fi
[ "$st" = 0 ] && echo "neon-names: ok" || echo "neon-names: bad"
exit "$st"
