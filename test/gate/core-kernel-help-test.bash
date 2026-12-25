#!/bin/bash
# bin/core-kernel's help against its dispatch (queue 727): `-h` prints the header whole and nothing past it (line 2 to the
# line before the first line that is not a comment, as bin/'s scripts print theirs: sed -n '2,/^set -/p'), every verb the
# dispatch case knows is named by the help (as `bin/core-kernel VERB`, or `| VERB` on such a line: read's `| print FILE`),
# every verb the help leads a usage line with has a case, and the no-verb message lists the case's verbs. Then the
# controls, each a changed copy in a scratch tree that must fail: a verb's usage line dropped from the header, a case the
# header does not name, a header verb without a case, and the help printed by a fixed line range short of the header (the
# fragility this replaced: every merge of 2026-12-17's night fixed `sed -n '2,NNNp'` by hand). And no verb, an empty one or an
# unknown one names the verbs with status 2 and starts no tool (leftovers-1222 row 52: no verb ran the whole check, `all` now):
# the tools' host is a stub that says it ran. And java-klass, java-emit, bound-sample and managed-sample --controls-list-only
# (core-lists-1223) each its list against its source and its planted control, status 0, no tool run. Seconds, no executable.
# Usage: test/gate/core-kernel-help-test.bash [SCRIPT]   (default the checkout's bin/core-kernel)
# gate-tests: light (the essential step gate-tests-light, not gate-tests)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}
mkdir -p "$TMPDIR"
T=$TMPDIR/core-kernel-help-test
rm -rf "$T"; mkdir -p "$T"
fail=0
ok() { echo "ok   $*"; }
bad() { echo "FAIL $*"; fail=1; }

# judge SCRIPT: the problems of SCRIPT's help against its header and its dispatch, one line each; status 1 when any
judge() {
  local s=$1 d=$T/judge rc=0
  rm -rf "$d"; mkdir -p "$d"
  bash "$s" -h 2> "$d/help" > /dev/null
  awk 'NR == 1 { next } !/^#/ { exit } { sub(/^# ?/, ""); print }' "$s" > "$d/header"
  cmp -s "$d/help" "$d/header" ||
    { echo "-h prints $(wc -l < "$d/help") lines, the header is $(wc -l < "$d/header") (line 2 to its first non-comment line)"; rc=1; }
  # the dispatch: the labels two spaces in, within the top-level `case ${1:-} in` that holds -h
  awk '/^case \$\{1:-\} in/ { c = 1; next } c && /^esac/ { c = 0 } c && /^  [^ ]/ && /\)/ {
         l = $0; sub(/^  /, "", l); sub(/\).*/, "", l); n = split(l, a, "|"); for (i = 1; i <= n; i++) print a[i] }' "$s" |
    grep -vxE -e '-h' -e '--help' -e "''" -e '\*' | sort -u > "$d/cases"
  [ -s "$d/cases" ] || { echo "no dispatch case found"; return 1; }
  sed -nE 's/^ *(Usage: *)?bin\/core-kernel +([a-z][a-z0-9-]*).*/\2/p' "$d/help" | sort -u > "$d/lead"
  grep -E '^ *(Usage: *)?bin/core-kernel ' "$d/help" | grep -oE '\| *[a-z][a-z0-9-]*' | sed 's/^| *//' |
    cat - "$d/lead" | sort -u > "$d/named"
  local v
  for v in $(comm -23 "$d/lead" "$d/cases"); do echo "the help's verb $v has no case"; rc=1; done
  for v in $(comm -23 "$d/cases" "$d/named"); do echo "the case $v is not in the help"; rc=1; done
  sed -n 's/.*core-kernel: no verb \$1 (\([^)]*\)).*/\1/p' "$s" | tr -d ' ' | tr , '\n' | sort -u > "$d/noverb"
  for v in $(comm -23 "$d/cases" "$d/noverb"); do echo "the case $v is not in the no-verb message"; rc=1; done
  for v in $(comm -13 "$d/cases" "$d/noverb"); do echo "the no-verb message's $v has no case"; rc=1; done
  return $rc
}

real=${1:-$here/bin/core-kernel}
if out=$(judge "$real"); then ok "$(basename "$real"): -h is the header whole; $(wc -l < "$T/judge/cases") verbs, each in the help, the case and the no-verb message"
else bad "$(basename "$real"):"; sed 's/^/       /' <<< "$out"; fi

# the controls: a scratch checkout (bin/core-kernel sources bin/lib/ and asks git for the main checkout before its case)
F=$T/tree
mkdir -p "$F/bin"; ln -s "$here/bin/lib" "$F/bin/lib"; git init -q "$F"
control() { # NAME EDIT...: the copy edited by sed must be refused
  local name=$1; shift
  sed "$@" "$real" > "$F/bin/core-kernel"
  if cmp -s "$real" "$F/bin/core-kernel"; then bad "control $name: the edit changed nothing"
  elif out=$(judge "$F/bin/core-kernel"); then bad "control $name: passed"
  else ok "control $name: refused ($(head -1 <<< "$out"))"; fi
}
control header-verb-dropped -e '/^# *bin\/core-kernel cgo-controls /d'
control case-not-in-header -e 's/^  -h|--help)/  zz-new) exit 0 ;;\n&/'
control header-verb-no-case -e '0,/^# *bin\/core-kernel check /s//#        bin\/core-kernel zz-gone          a verb of no case\n&/'
control fixed-range -e "s/^  -h|--help) sed -n '[^']*' \"\$0\" | sed '[^']*'/  -h|--help) sed -n '2,200p' \"\$0\" | sed 's\/^# \\\\{0,1\\\\}\/\/'/"

cp "$real" "$F/bin/core-kernel"
printf '#!/bin/bash\necho ran >> "%s"\n' "$T/ran" > "$T/host"; chmod +x "$T/host"
noverb() { # WHAT ARG...
  local what=$1 st; shift; rm -f "$T/ran"
  ARBACE_HOST_EXE=$T/host REPR_MLIR_SRC=$T/none bash "$F/bin/core-kernel" "$@" > "$T/out" 2>&1
  st=$?
  if [ $st = 2 ] && [ ! -e "$T/ran" ] && grep -q '^core-kernel: no verb .*(all, check, ' "$T/out"; then ok "$what: the verbs, status 2, no tool run"
  else bad "$what: status $st, $([ -e "$T/ran" ] && echo "$(wc -l < "$T/ran") tools run" || echo "no tool run"): $(head -c 200 "$T/out")"; fi
}
noverb "no verb"; noverb "an empty verb" ""; noverb "an unknown verb" zz-none
# c2r-idiom's options without their value (rv-k2-idiom-2's L2): its usage line, status 2, no tool run (not `$2: unbound`)
usage() { # ARG...
  local st; rm -f "$T/ran"
  ARBACE_HOST_EXE=$T/host REPR_MLIR_SRC=$T/none bash "$F/bin/core-kernel" c2r-idiom "$@" > "$T/out" 2>&1
  st=$?
  if [ $st = 2 ] && [ ! -e "$T/ran" ] && grep -q '^core-kernel c2r-idiom: \[--record' "$T/out"; then ok "c2r-idiom $*: the usage line, status 2"
  else bad "c2r-idiom $*: status $st: $(head -c 200 "$T/out")"; fi
}
usage --jobs; usage --only; usage --accept; usage --record --accept; usage --jobs 2 --only
usage --jobs --record; usage --jobs 0; usage --jobs x2
# each verb's control list alone (core-lists-1223, SPEC §37.6): bin/core-kernel VERB --controls-list-only on the checkout (its
# sources), status 0, its comparison and its planted control, no tool run
for v in java-klass java-emit bound-sample managed-sample; do
  rm -f "$T/ran"; ARBACE_HOST_EXE=$T/host REPR_MLIR_SRC=$T/none bash "$real" $v --controls-list-only > "$T/out" 2>&1; st=$?
  if [ $st = 0 ] && [ ! -e "$T/ran" ] && grep -q "^ok   $v's control list: " "$T/out" && grep -q "^ok   control $v-list: fails by name" "$T/out"
  then ok "$v --controls-list-only: its list and its planted control, status 0, no tool run"
  else bad "$v --controls-list-only: status $st: $(head -c 200 "$T/out")"; fi
done
# (ARBACE_C_SYSROOT: `all` gives C's own headers to units' sample, c_own_headers, and the scratch tree has no bin/ci to make them; the stub reads none)
rm -f "$T/ran"; ARBACE_HOST_EXE=$T/host REPR_MLIR_SRC=$T/none ARBACE_C_SYSROOT=$T/none bash "$F/bin/core-kernel" all > "$T/out" 2>&1
[ "$(wc -l 2>&1 < "$T/ran")" = 4 ] && ok "all runs the whole check's tools (4 on the stub, MLIR's sources absent)" || bad "all: $(cat "$T/ran" "$T/out" 2>&1 | head -5)"

rm -rf "$T"
[ $fail = 0 ] && echo "core-kernel-help-test: ok" || echo "core-kernel-help-test: FAIL"
exit $fail
