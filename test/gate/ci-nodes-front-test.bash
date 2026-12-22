#!/bin/bash
# Which arbace/c `bin/ci nodes` runs (after-tag item 137, closed as not reproducing; the review of gate-tooling-1220, M1/M2): since
# W2's re-seed the tools' host reloads a ci namespace of ARBACE_PATH (RT.toolSource lists arbace/c and arbace/c/; the loader,
# RT.ae's `ins` block, takes the path's copy wherever it differs from the embedded one), so a plain `bin/ci nodes` runs the
# checkout's arbace/c with no word said. This keeps the review's planted-change control, at the loader path alone: bin/ci nodes
# itself first prepares musl's sysroot (c_sysroot: a build), so the same check runs here without it, on the host's own entry the
# check's diagnostics come from (arbace.repr.c.annot check, arbace.c.check's own message), arbace_tool's path order.
#  1. a copy of arbace/c/check.ae with refusal words planted on ARBACE_PATH: the host's output carries them (the path's copy ran,
#     not the host's embedded one), the program's check error at its line
#  2. the same run without the planted tree on the path: no such words, the embedded or checkout's message as it is (the control:
#     the words come from the planted copy and nothing else)
#  3. bin/ci's nodes branch runs arbace_tool, whose ARBACE_PATH starts with the checkout ($root), not the host's embedded copy
#     (a static check; negative control: the same check on bin/ci with the branch's arbace_tool call removed fails)
# ARBACE_PATH_FIRST=1 (the loader keeps the embedded copy: what the item feared) makes case 1 fail. Seconds, no build.
# Usage: test/gate/ci-nodes-front-test.bash
# needs: exe (stage 0)
set -u
here=$(cd "$(dirname "$0")/../.." && pwd)
: "${ARBACE_HOST_EXE:?set ARBACE_HOST_EXE to stage 0 (a tool must not build one here)}"
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/ci-nodes-front-test.XXXXXX") || exit 2
[ -n "${KEEP:-}" ] || trap 'rm -rf "$t"' EXIT
n=0 bad=0
ok() { n=$((n + 1)); echo "ok   $*"; }
no() { n=$((n + 1)); bad=$((bad + 1)); echo "FAIL $*"; }
src=$here/arbace/c/check.ae
word=PLANTED-137
msg="called object is not a function or function pointer"
/bin/grep -qF "\"$msg\"" "$src" || { echo "ci-nodes-front-test: $src lacks the message \"$msg\" to plant in"; exit 2; }
mkdir -p "$t/planted/arbace/c"
sed "s/\"$msg\"/\"$word $msg\"/" "$src" > "$t/planted/arbace/c/check.ae"
printf 'int main(void){int x=0; return x();}\n' > "$t/t.c"
# diag PATH OUT: the host's check of t.c with ARBACE_PATH=PATH
diag() { ( ulimit -v $((8 << 20)); GOMEMLIMIT=6GiB; export GOMEMLIMIT; ARBACE_PATH=$1 "$ARBACE_HOST_EXE" -m arbace.repr.c.annot check "$here/test/c/host" "$t/t.c" 2>&1 \
           | { /bin/grep -v '^Reflection warning\|recur arg\|^Auto-boxing' || true; } > "$2" ); }
diag "$t/planted:$here" "$t/planted.out"
if /bin/grep -q "t.c:1: $word $msg" "$t/planted.out"; then ok "1. a planted change in arbace/c/check.ae on ARBACE_PATH runs: the check says '$word $msg'"
else no "1. the planted words did not run: $(head -3 "$t/planted.out")"; fi
diag "$here" "$t/plain.out"
if /bin/grep -q "t.c:1: $msg" "$t/plain.out" && ! /bin/grep -q "$word" "$t/plain.out"; then ok "2. without the planted tree: the plain message, no planted words (they come from the path's copy)"
else no "2. the plain run: $(head -3 "$t/plain.out")"; fi
wired() { awk '/^  nodes\)/ {f=1} f && /arbace_tool/ {s=1} f && /ci_musl_hold/ {m=1} f && /^  check\)/ {exit} END {exit !(s && m)}' "$1"; }
tools_path=$(sed -n '/^arbace_tool()/,/^}/p' "$here/bin/lib/tools.bash" | /bin/grep -c 'path=\$root')
sed '/^  nodes)/s/arbace_tool/true/' "$here/bin/ci" > "$t/ci-without"
if wired "$here/bin/ci" && [ "$tools_path" -ge 1 ] && ! wired "$t/ci-without"; then ok "3. bin/ci nodes runs arbace_tool, whose path starts with \$root (control: without the call, the check fails)"
else no "3. wiring: with $(wired "$here/bin/ci" && echo ok || echo missing), tools.bash path=\$root lines $tools_path, without $(wired "$t/ci-without" && echo found || echo missing)"; fi
echo "ci-nodes-front-test: $((n - bad)) of $n"
[ $bad = 0 ]
