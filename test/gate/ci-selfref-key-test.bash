#!/bin/bash
# ci's self-reference cache key (bin/lib/ci/selfref.bash's c_run_ref_key, after-tag item 125): the key of .tmp/ci-selfref/KEY.edn
# left out test/c/run's files, so a reused worktree whose run file changed was judged by the reference of its older tree.
# On a fabricated checkout (bin/lib, .git, the files the key names, a run corpus of two files); no build, no judge run:
#  1. the key is the same twice (a function of the files alone) and 16 hex digits
#  2. a run file's content edited: another key (a run file's .expect likewise); a run file added: another key
#  3. an edit outside what the reference reads (a file of test/c/ beyond the key's list) leaves it: the key is no wider than needed
#  3b. a synth .c removed while its .expect stays: another key (the reference lists the program, review L3)
#  4. a clone of the tree with the same files (another path): the same key
# Not here (needs gcc's test tree, a heavy ref build): the item's second control, a changed expected verdict in a run file reaching the
# reference; by hand, e.g. test/c/run/atomic-gcc.c's "ci-run verdict: exit 0." -> "exit 7.": the key moves and `bin/ci selfref ref` lists
# "ci-run/atomic-gcc.c" with :status 7 (review L2, run on the VM: key 48fc4e96... -> 3b286c8c..., ref-b.edn).
# SELFREF_LIB: another selfref.bash, to see the cases fail before the fix (a copy placed in bin/lib/ci/).
# Seconds. Usage: test/gate/ci-selfref-key-test.bash
set -u
here=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/ci-selfref-key-test.XXXXXX") || exit 2
[ -n "${KEEP:-}" ] || trap 'rm -rf "$t"' EXIT
n=0 bad=0
ok() { n=$((n + 1)); echo "ok   $*"; }
no() { n=$((n + 1)); bad=$((bad + 1)); echo "FAIL $*"; }
lib=${SELFREF_LIB:-$here/bin/lib/ci/selfref.bash}
mk() { # mk DIR: a fabricated checkout
  local r=$1 f
  mkdir -p "$r/.git" "$r/bin/lib" "$r/test/c/synth" "$r/test/c/run"
  for f in ref-gcc15.edn selfref.ae selfref-exceptions.edn selfref-derived.edn selfref-out.edn benchspec.edn corpora.edn; do echo "$f" > "$r/test/c/$f"; done
  echo 'int main(void){return 0;}' > "$r/test/c/synth/a.c"; echo 'int main(void){return 0;}' > "$r/test/c/synth/b.c"
  echo 1 > "$r/test/c/synth/a.expect"; echo 2 > "$r/test/c/synth/b.expect"
  echo 'int main(void){return 0;}' > "$r/test/c/run/p1.c"; echo out1 > "$r/test/c/run/p1.expect"; echo 'int main(void){return 1;}' > "$r/test/c/run/p2.c"
}
key() { ( root=$1; . "$lib" 2>/dev/null || exit 9; c_run_ref_key ) 2>&1; }
r=$t/co; mk "$r"
k0=$(key "$r"); k1=$(key "$r")
if [ "$k0" = "$k1" ] && [[ $k0 =~ ^[0-9a-f]{16}$ ]]; then ok "1. the key is a function of the files: $k0"; else no "1. twice: [$k0] [$k1]"; fi
echo 'int main(void){return 2;}' > "$r/test/c/run/p2.c"; k2=$(key "$r")
[ "$k2" != "$k0" ] && ok "2a. a run file's content edited: another key ($k0 -> $k2)" || no "2a. a run file edited: the key stayed $k0"
echo out2 > "$r/test/c/run/p1.expect"; k3=$(key "$r")
[ "$k3" != "$k2" ] && ok "2b. a run file's .expect edited: another key" || no "2b. a run .expect edited: the key stayed $k2"
echo 'int main(void){return 3;}' > "$r/test/c/run/p3.c"; k4=$(key "$r")
[ "$k4" != "$k3" ] && ok "2c. a run file added: another key" || no "2c. a run file added: the key stayed $k3"
echo x > "$r/test/c/unread.edn"; k5=$(key "$r")
[ "$k5" = "$k4" ] && ok "3. a file the reference does not read, edited or added: the key stays" || no "3. an unread file moved the key: $k4 -> $k5"
rm "$r/test/c/synth/b.c"; k5b=$(key "$r")
[ "$k5b" != "$k5" ] && ok "3b. a synth .c removed, its .expect kept: another key" || no "3b. a synth .c removed: the key stayed $k5"
cp -a "$r" "$t/co2"; k6=$(key "$t/co2")
[ "$k6" = "$k5b" ] && ok "4. a copy of the tree at another path: the same key" || no "4. the copy's key $k6, not $k5b"
echo "ci-selfref-key-test: $((n - bad)) of $n"
[ $bad = 0 ]
