#!/bin/bash
# The quiet grep under pipefail (queues 734, 746) in CR5's bin/lib/core/llvm-rust: `grep -v '^#' LIST | grep -qxF ID`
# under `set -o pipefail` is the first grep's 141 once grep -q quits at the match and the list is still being written, and
# `!` turned that into "not listed": a listed program skipped. The control takes the --only guard's own line from the slice
# and runs it under pipefail on a list whose id comes first and is followed by more than a pipe's buffer (5000 ids); a
# list without the id checks the other branch. Against the slice before 746's fix the overrun case fails. Seconds, no build.
# Usage: test/bin/pipefail-grep-llvm-rust-test.bash
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
root=$here; . "$here/bin/lib/tmpdir.bash"; . "$here/bin/lib/core/named.bash" || exit 2  # the guard reads its list by named_list (judges-named-1223)
T=$(mktemp -d "$TMPDIR/pipefail-grep-llvm-rust-test.XXXXXX") || exit 2
[ -n "${KEEP:-}" ] || trap 'rm -rf "$T"' EXIT
n=0 bad=0
ok() { n=$((n + 1)); echo "ok   $*"; }
no() { n=$((n + 1)); bad=$((bad + 1)); echo "FAIL $*"; }
# line FILE ERE: the one line of FILE matching ERE
line() {
  local l; l=$(grep -E -- "$2" "$here/$1")
  [ "$(grep -c . <<< "$l")" = 1 ] || { echo "pipefail-grep-llvm-rust-test: $1: not one line matches '$2'" >&2; exit 2; }
  printf '%s\n' "$l"
}

# 1. llvm-rust --only: the program listed first of 5000 ids is taken, one not listed skipped
eval "lr_only() { local only=\$1 id=\$2 x
for x in 1; do
$(line bin/lib/core/llvm-rust '^ *\[ -n "\$only" \] && ! .*&& continue$')
echo take; done; }"
{ echo '# programs'; echo test/rust/eval/first.rs; echo 'test/rust/eval/noted.rs  # a note'
  for ((i = 0; i < 5000; i++)); do echo "test/rust/synthetic/a-program-with-a-rather-long-name-$i.rs"; done; } > "$T/only"
[ "$(lr_only "$T/only" test/rust/eval/first.rs)" = take ] && ok "llvm-rust --only: the program first of 5000 ids taken" \
  || no "llvm-rust --only: the program first of 5000 ids skipped"
[ -z "$(lr_only "$T/only" test/rust/eval/other.rs)" ] && ok "llvm-rust --only: a program not listed skipped" \
  || no "llvm-rust --only: a program not listed taken"
[ -z "$(lr_only "$T/only" '# programs')" ] && ok "llvm-rust --only: a comment line is no id" || no "llvm-rust --only: a comment line taken as an id"
[ "$(lr_only "$T/only" test/rust/eval/noted.rs)" = take ] && ok "llvm-rust --only: a line with a note after # is its id (F11)" || no "llvm-rust --only: a line with a note after # skipped"

echo "pipefail-grep-llvm-rust-test: $((n - bad)) of $n passed"
[ $bad = 0 ]
