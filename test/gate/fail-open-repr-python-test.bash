#!/bin/bash
# repr-python's --only-list and records verify (fail-open-3-1222, the sweep's item 4; main's rule: every step of the final proof must
# be able to fail). only_filter (roundtrip, lex-check, parse-check) dropped a listed name its corpus's list lacks (the run judged
# fewer and passed); `records verify` (python-records-verify, the oracle tier) counted a verb's non-zero exit only when its log held
# one of its markers. only_filter and records' run(), as written, on planted lists and stub verbs; the callers' wiring.
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/fail-open-repr-python-test.XXXXXX"); trap 'rm -rf "$t"' EXIT
n=0 fail=0
ok() { n=$((n + 1)); echo "ok   $1"; }
no() { n=$((n + 1)); fail=1; echo "FAIL $1"; }
f=$here/bin/repr-python
eval "$(sed -n '/^only_filter() {/,/^}/p' "$f")"
of() { printf 'a.py\nb.py\n' > "$t/list"; ONLY=$1; only_filter "$t/list" c > "$t/o" 2>&1; echo "$? $(tr '\n' ' ' < "$t/list")"; }
printf 'c/a.py\nd/x.py\n' > "$t/l1"; printf 'c/a.py\nc/gone.py\n' > "$t/l2"; printf 'd/x.py\n' > "$t/l3"
[ "$(of "$t/l1")" = "0 a.py " ] && ok "only_filter: the corpus's listed files, another corpus's ids left" || no "only_filter l1: $(of "$t/l1")"
[ "$(of "$t/l2" | cut -c1)" = 2 ] && grep -qx 'FAILED c/gone.py' "$t/o" && ok "only_filter: a listed name its list lacks: status 2, named" || no "only_filter l2: $(cat "$t/o")"
[ "$(of "$t/l3" | cut -c1)" = 1 ] && ok "only_filter: none of the corpus listed: status 1 (not run), as before" || no "only_filter l3"
[ "$(grep -c '{ \[ $? = 2 \] && return 1; echo "\(roundtrip\|lex-check\|parse-check\) $id: no file of --only-list"' "$f")" = 3 ] \
  && ok "roundtrip, lex-check and parse-check fail on status 2" || no "a caller of only_filter takes status 2 for none"
R=$(awk 'index($0, "  run() { echo \"== records $mode: $*\"") { on = 1 } on { print } on && index($0, "grep '"'"'^verify") { exit }' "$f")
WORK=$t; mode=verify
( rc=0; eval "$R"; run false > "$t/r" 2>&1; echo "rc=$rc" >> "$t/r"; cat "$t/r" ) > "$t/rr"
grep -qx 'rc=1' "$t/rr" && grep -q '^FAIL records verify: false exited non-zero' "$t/rr" && ok "records' run: a verb's bare non-zero exit fails, said" || no "records run: $(cat "$t/rr")"
( rc=0; eval "$R"; run true > /dev/null 2>&1; echo "rc=$rc" ) | grep -qx 'rc=0' && ok "records' run: a verb that passes leaves rc 0" || no "records run: a pass failed"
# ---- a program's run fetches nothing (small-cures-1222): bin/pyi run of a checkout without the tree ran pins --fetch (the
# tarball, pyperformance, the apks: curl). fetch and pytop as written, a curl that records its call
eval "$(sed -n '/^fetch() {/,/^}/p' "$f")"
mkdir -p "$t/bin" "$t/src"; printf '#!/bin/sh\necho "$*" >> "%s"\nexit 22\n' "$t/curl.log" > "$t/bin/curl"; chmod +x "$t/bin/curl"
ft() { (PATH=$t/bin:$PATH; root=$t; REPR_PYTHON_SRC=$2; main_root() { echo "$t"; }; die() { echo "$*"; exit 1; }
  export REPR_PYTHON_OFFLINE=$1; fetch https://pins.example/x.tar.xz "$t/out/x.tar.xz" x.tar.xz) > "$t/o" 2>&1; echo $?; }
[ "$(ft 1 '')" = 1 ] && [ ! -e "$t/curl.log" ] && [ ! -e "$t/out/x.tar.xz" ] && grep -q 'x.tar.xz (pinned) is not on this host.*pins --fetch downloads it from https://pins.example/x.tar.xz' "$t/o" \
  && ok "fetch, offline: an absent pin is refused, naming it and where it is fetched, curl not run" || no "offline: $(cat "$t/o" "$t/curl.log" 2>/dev/null)"
echo pinned > "$t/src/x.tar.xz"
[ "$(ft 1 "$t/src")" = 0 ] && [ ! -e "$t/curl.log" ] && [ -f "$t/out/x.tar.xz" ] && ok "fetch, offline: the host's copy is taken" || no "offline copy: $(cat "$t/o")"
rm -f "$t/out/x.tar.xz"; ft '' '' > /dev/null; [ -s "$t/curl.log" ] && ok "fetch: without it, curl (pins --fetch is the fetch tool)" || no "online: $(cat "$t/o")"
grep -q -- '--tree) REPR_PYTHON_OFFLINE=1 fetch_tarball ;;' "$f" && ok "pins --tree is fetch_tarball offline" || no "no pins --tree"
p=$here/bin/pyi
eval "$(sed -n '/^pytop() {/,/^}/p' "$p")"; eval "$(grep '^stdlib_lib() ' "$p")"
printf '#!/bin/sh\necho "$*" >> "%s"\nexit 1\n' "$t/repr.log" > "$t/bin/repr-python"; chmod +x "$t/bin/repr-python"
st=0; (set -e; root=$t; pyi_tree=--tree; lib=$(stdlib_lib) || exit 1; echo "went on with $lib") > "$t/o" 2>&1 || st=$?
[ $st != 0 ] && [ "$(cat "$t/repr.log")" = 'pins --tree' ] && ! grep -q 'went on' "$t/o" \
  && ok "pyi's run: the tree by pins --tree, a refusal ends the run" || no "pytop run: status $st, $(cat "$t/repr.log" "$t/o")"
: > "$t/repr.log"; (root=$t; stdlib_lib) > /dev/null 2>&1
[ "$(cat "$t/repr.log")" = 'pins --fetch' ] && ok "pyi's checks: by pins --fetch" || no "pytop check: $(cat "$t/repr.log")"
for c in cmd_run cmd_repl cmd_python; do
  # the function's text: from its line to the next function's
  body=$(awk -v f="$c() {" 'index($0, f) == 1 { on = 1; print; next } on && /^[a-z_0-9]+\(\) / { exit } on' "$p")
  grep -qF 'local lib pyi_tree=--tree; lib=$(stdlib_lib) || return 1' <<< "$body" && ! grep -qF -e '--lib "$(stdlib_lib)"' <<< "$body" \
    && ok "$c takes the tree offline" || no "$c: not offline"
done
echo "fail-open-repr-python-test: $n checks, $([ $fail = 0 ] && echo "all ok" || echo "FAILED")"
exit $fail
