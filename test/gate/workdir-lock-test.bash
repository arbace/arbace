#!/bin/bash
# One run at a time in a work directory (workdir-lock-1224; built as recommended, not ruled by the user): bin/lib/core/workdir-lock.bash's
# wl_hold, on scratch directories under $TMPDIR/workdir-lock-test, never a verb's, with sleep jobs:
#   1. two runs on one directory: while the first holds it a second fails at once by name (its PID, "or its children", the lock
#      file), and once the first has ended the next takes it;
#   2. a stale lock, as wasm-diff's since its round 2: a holder killed by SIGKILL leaves its file and its PID, and the next run takes
#      the lock; a holder killed while a child that inherited the descriptor lives is refused, naming the dead PID "or its
#      children", until the child ends;
#   3. a shell holds a directory once (a second wl_hold of it, from the shell or a subshell, is no refusal); a child of the holder
#      (WL_HELD inherited) passes, a stranger started from inside the holder with `env -u WL_HELD` fails by name, and the same
#      stranger left with WL_HELD (the mutant) passes: why wasm-diff's kept check starts its second run with env -u WL_HELD, which
#      its line must hold;
# and bin/lib/core/workdir-lock-check, the judge of the scripts:
#   4. the checkout: every removal of a fixed work directory held or on test/gate/workdir-lock-frozen.tsv, the list its ceiling's
#      length;
#   5. a fabricated tree (bin/core-kernel and bin/lib/core/ copied) with a new script removing $work/zz unheld: fails, naming the
#      script and the line; the same script holding it first passes;
#   6. the list grown by the new script's entry (the removal then listed): fails, "the frozen list grew"; an entry whose line
#      changed: fails, "no longer found"; a frozen removal held in the tree and its entry gone: fails until the ceiling is
#      lowered, "the frozen list shrank".
# Seconds, no build.
# Usage: test/gate/workdir-lock-test.bash
set -u
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
mkdir -p "$TMPDIR"
w=$(mktemp -d "$TMPDIR/workdir-lock-test.XXXXXX")
pids=()
trap 'kill "${pids[@]}" 2>/dev/null; rm -rf "$w"' EXIT
fail=0
ok() { echo "ok   $1"; }
bad() { echo "FAIL $1"; fail=1; }
lib=$root/bin/lib/core/workdir-lock.bash
check=$root/bin/lib/core/workdir-lock-check
unset WL_HELD
# hold DIR GO [CHILD]: a holder in the background (its PID in $p), holding DIR until the file GO exists (at most 60 s); with CHILD, it first
# starts `sleep 60` (which inherits the lock's descriptor) and writes its PID to GO.child
hold() {
  ( export root; . "$lib" || exit 9; wl_hold "$1" holder > "$1.held" || exit 1
    if [ -n "${3:-}" ]; then sleep 60 & echo $! > "$2.child"; fi
    for _ in $(seq 600); do [ -e "$2" ] && break; sleep 0.1; done ) > "$1.out" 2>&1 &
  p=$!; pids+=("$p")
}
waitfor() { local i; for i in $(seq 100); do [ -s "$1" ] && return 0; sleep 0.1; done; return 1; }
try() { (export root; . "$lib" || exit 9; wl_hold "$1" "${2:-try}") 2>&1; }   # a stranger: a process of its own, no WL_HELD

# ---- 1. two runs on one directory
d=$w/one
hold "$d" "$w/go1"; waitfor "$d.lock" && sleep 0.2
out=$(try "$d"); st=$?
if [ $st = 1 ] && [ "$out" = "   FAIL try: $d is in use by PID $p or its children (its lock $d.lock)" ]; then ok "a second run while the first holds the directory fails by name: $out"
else bad "a second run beside a holder: status $st, \"$out\""; fi
touch "$w/go1"; wait "$p" 2>/dev/null
out=$(try "$d"); st=$?
[ $st = 0 ] && [ -z "$out" ] && ok "once the first has ended the next takes it" || bad "after the holder ended: status $st, \"$out\""

# ---- 2. a stale lock
d=$w/stale
hold "$d" "$w/go2"; waitfor "$d.lock" && sleep 0.2
kill -9 "$p"; wait "$p" 2>/dev/null; sleep 0.5   # (its own sleep 0.1, a child, holds the descriptor until it ends)
out=$(try "$d"); st=$?
if [ $st = 0 ] && [ "$(cat "$d.lock")" != "$p" ]; then ok "a holder killed by SIGKILL (its file left naming PID $p): the next run takes the lock"
else bad "after a SIGKILLed holder: status $st, \"$out\", the file $(cat "$d.lock")"; fi
d=$w/stale-child
hold "$d" "$w/go3" child; waitfor "$w/go3.child" && sleep 0.2; c=$(cat "$w/go3.child"); pids+=("$c")
kill -9 "$p"; wait "$p" 2>/dev/null
out=$(try "$d"); st=$?
if [ $st = 1 ] && [[ $out == *"$d is in use by PID $p or its children"* ]]; then ok "a SIGKILLed holder whose child lives: refused by its dead PID, \"or its children\""
else bad "a SIGKILLed holder whose child lives: status $st, \"$out\""; fi
kill "$c"; wait "$c" 2>/dev/null; sleep 0.2
out=$(try "$d"); st=$?
[ $st = 0 ] && ok "the child ended: the next run takes the lock" || bad "after the child ended: status $st, \"$out\""

# ---- 3. a shell, its children, a stranger
d=$w/kin
out=$( export root; . "$lib" || exit 9; wl_hold "$d" kin || exit 1; wl_hold "$d" kin || { echo "the shell refused"; exit 1; }
  ( wl_hold "$d" kin ) || { echo "a subshell refused"; exit 1; }
  bash -c '. "$1"; wl_hold "$2" child' _ "$lib" "$d" || { echo "a child refused"; exit 1; }
  s=$(env -u WL_HELD bash -c '. "$1"; wl_hold "$2" stranger' _ "$lib" "$d"); x=$?
  [ $x = 1 ] && [[ $s == *"$d is in use by PID $BASHPID or its children"* ]] || { echo "the stranger with env -u WL_HELD: status $x, $s"; exit 1; }
  s=$(bash -c '. "$1"; wl_hold "$2" stranger' _ "$lib" "$d"); x=$?
  [ $x = 0 ] || { echo "the mutant, WL_HELD left set: status $x, $s"; exit 1; }
  echo held ) 2>&1
[ "$out" = held ] && ok "held once by its shell and subshells, a child passes, a stranger started with env -u WL_HELD fails by name, the same left with WL_HELD (the mutant) passes" ||
  bad "the shell, a child, a stranger: $out"
grep -q '^  local unset=(env -u WL_HELD); ' "$root/bin/lib/core/wasm-diff" && grep -q '"${unset\[@\]}" env CORE_KERNEL_WORK=' "$root/bin/lib/core/wasm-diff" &&
  ok "wasm-diff's kept check starts its second run with env -u WL_HELD" || bad "wasm-diff's kept check does not start its second run with env -u WL_HELD"

# ---- 4. the checkout
out=$("$check" 2>&1); st=$?
[ $st = 0 ] && ok "the checkout:${out#   ok   workdir-lock:}" || { bad "the checkout's scripts (status $st):"; sed 's/^/     /' <<< "$out"; }

# ---- 5. a new script that removes unheld
t=$w/tree; mkdir -p "$t/bin/lib"; cp -p "$root/bin/core-kernel" "$t/bin/"; cp -rp "$root/bin/lib/core" "$t/bin/lib/"
printf '#!/bin/bash\nw=${CORE_KERNEL_WORK:-$root/.tmp/core-kernel}/zz\nrm -rf "${w:?}"; mkdir -p "$w"\n' > "$t/bin/lib/core/zz-new"
out=$("$check" --tree "$t" 2>&1); st=$?
if [ $st = 1 ] && grep -qx '   FAIL workdir-lock: bin/lib/core/zz-new:3: rm -rf of $w, a fixed work directory, not held by wl_hold before it (nor on test/gate/workdir-lock-frozen.tsv)' <<< "$out" &&
   [ "$(grep -c FAIL <<< "$out")" = 1 ]; then ok "a new script removing a fixed work directory unheld fails by its name and line"
else bad "a new unheld removal (status $st):"; sed 's/^/     /' <<< "$out"; fi
sed '3i . "$root/bin/lib/core/workdir-lock.bash" \&\& wl_hold "$w" zz || exit 1' "$t/bin/lib/core/zz-new" > "$t/zz-held"
cp "$t/zz-held" "$t/bin/lib/core/zz-new"
out=$("$check" --tree "$t" 2>&1); st=$?
[ $st = 0 ] && ok "the same script holding it first passes" || { bad "the new script held (status $st):"; sed 's/^/     /' <<< "$out"; }

# ---- 6. the list: grown, stale, shrunk
printf '#!/bin/bash\nw=${CORE_KERNEL_WORK:-$root/.tmp/core-kernel}/zz\nrm -rf "${w:?}"; mkdir -p "$w"\n' > "$t/bin/lib/core/zz-new"
{ cat "$root/test/gate/workdir-lock-frozen.tsv"; printf 'bin/lib/core/zz-new\trm -rf "${w:?}"; mkdir -p "$w"\n'; } > "$w/grown.tsv"
out=$("$check" --tree "$t" --list "$w/grown.tsv" 2>&1); st=$?
if [ $st = 1 ] && grep -q '^   FAIL workdir-lock: the frozen list grew: [0-9]* entries, its ceiling [0-9]* (the list only shrinks)$' <<< "$out" &&
   [ "$(grep -c FAIL <<< "$out")" = 1 ]; then ok "the list grown by the new removal's entry fails: $(grep FAIL <<< "$out" | sed 's/^   FAIL workdir-lock: //')"
else bad "a grown list (status $st):"; sed 's/^/     /' <<< "$out"; fi
rm -f "$t/bin/lib/core/zz-new"
e=$(grep -v '^#' "$root/test/gate/workdir-lock-frozen.tsv" | grep . | head -1); s=${e%%$'\t'*}
awk -v e="$e" '$0 == e && !d { print $0 " # changed"; d = 1; next } { print }' "$root/test/gate/workdir-lock-frozen.tsv" > "$w/stale.tsv"
out=$("$check" --list "$w/stale.tsv" 2>&1); st=$?
if [ $st = 1 ] && grep -q "^   FAIL workdir-lock: $s: a frozen entry no longer found" <<< "$out" && grep -q "^   FAIL workdir-lock: $s:[0-9]*: rm -rf of" <<< "$out"
then ok "an entry whose line changed fails, no longer found, and its removal unlisted beside it ($s)"
else bad "a stale entry (status $st):"; sed 's/^/     /' <<< "$out"; fi
# the first entry's removal held in the tree (a wl_hold of its variable just before it) and its entry gone
v=$(sed -n 's/.*rm -rf "\${\{0,1\}\([a-z_][a-z0-9_]*\).*/\1/p' <<< "${e#*$'\t'}" | head -1)
n=$(grep -nF -- "${e#*$'\t'}" "$t/$s" | head -1 | cut -d: -f1)
awk -v n="$n" -v v="$v" 'NR == n { print "wl_hold \"$" v "\"" } { print }' "$t/$s" > "$t/s.new" && cat "$t/s.new" > "$t/$s"
"$check" --tree "$t" > "$w/after" 2>&1
grep -o '^   FAIL workdir-lock: [^:]*: a frozen entry no longer found.*' "$w/after" | sed 's/^   FAIL workdir-lock: [^:]*: a frozen entry no longer found (held now, or its line changed: remove it, lower frozen_ceiling): //' > "$w/gone"
awk -v s="$s" 'NR == FNR { g[$0] = 1; next } !(/^#/ || $0 == "") { i = index($0, "\t"); if (substr($0, 1, i - 1) == s && (substr($0, i + 1) in g)) next } { print }' "$w/gone" "$root/test/gate/workdir-lock-frozen.tsv" > "$w/shrunk.tsv"
out=$("$check" --tree "$t" --list "$w/shrunk.tsv" 2>&1); st=$?
if [ $st = 1 ] && grep -q '^   FAIL workdir-lock: the frozen list shrank to [0-9]* entries: lower frozen_ceiling ([0-9]*) to [0-9]*$' <<< "$out" &&
   [ "$(grep -c FAIL <<< "$out")" = 1 ]; then ok "a frozen removal held ($s, $v) and its $(grep -c . "$w/gone") entries gone: fails until the ceiling is lowered"
else bad "a shrunk list (status $st):"; sed 's/^/     /' <<< "$out"; fi

[ $fail = 0 ] && echo "workdir-lock-test: passed" || echo "workdir-lock-test: FAILED"
exit $fail
