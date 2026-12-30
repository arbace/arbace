#!/bin/bash
# repr-python's --only-list and records verify (fail-open-3-1222, the sweep's item 4; main's rule: every step of the final proof must
# be able to fail). only_filter (roundtrip, lex-check, parse-check) dropped a listed name its corpus's list lacks (the run judged
# fewer and passed); `records verify` (python-records-verify, the oracle tier) counted a verb's non-zero exit only when its log held
# one of its markers. only_filter and records' run(), as written, on planted lists and stub verbs; the callers' wiring.
# gate-tests: light (the essential step gate-tests-light, not gate-tests)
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
grep -qx 'rc=0' <<< "$(rc=0; eval "$R"; run true > /dev/null 2>&1; echo "rc=$rc")" && ok "records' run: a verb that passes leaves rc 0" || no "records run: a pass failed"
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
[ "$(cat "$t/repr.log")" = 'pins --fetch tarball' ] && ok "pyi's checks: by pins --fetch tarball, the tarball alone (leftovers-1222 row 44)" || no "pytop check: $(cat "$t/repr.log")"
# every other caller of bin/pyi names the one pin it wants; pins --fetch maps each to its fetch alone
! grep -qE 'repr-python" pins --fetch( >| *$)' "$p" && [ "$(grep -cE 'repr-python" pins --fetch (tarball|pyperformance|site-packages) ' "$p")" = 9 ] \
  && ok "bin/pyi's callers fetch one pin each" || no "bin/pyi: a caller fetches every pin: $(grep -nE 'repr-python" pins --fetch( >| *$)' "$p" | cut -c1-80)"
grep -qF -- "--fetch) case \${3:-} in '') cmd_fetch ;; tarball) fetch_tarball ;; pyperformance) fetch_pyperformance ;; site-packages) fetch_apks ;;" "$f" \
  && ok "pins --fetch PIN fetches that pin alone" || no "pins --fetch takes no pin"
for c in cmd_run cmd_repl cmd_python; do
  # the function's text: from its line to the next function's
  body=$(awk -v f="$c() {" 'index($0, f) == 1 { on = 1; print; next } on && /^[a-z_0-9]+\(\) / { exit } on' "$p")
  grep -qF 'local lib pyi_tree=--tree; lib=$(stdlib_lib) || return 1' <<< "$body" && ! grep -qF -e '--lib "$(stdlib_lib)"' <<< "$body" \
    && ok "$c takes the tree offline" || no "$c: not offline"
done
# ---- the committed compiled worlds (small-cures-1222): their translator's digest, bin/pyi-clib forms-stamp and forms-check
# on a planted checkout (kept by the node program's digest alone, a changed translator left them stale without a word)
r=$t/root; w=$r/go/arbace/clib/w; mkdir -p "$r/.git" "$r/bin/lib" "$r/arbace/c" "$r/tools" "$w"
cp "$here/bin/pyi-clib" "$r/bin/"; cp "$here"/bin/lib/{tmpdir,tools,root-guard,renamed-env}.bash "$r/bin/lib/"
# (the kernel's files cf2g is made by, which the translator's digest reads by the one list since the C tree route's retirement)
mkdir -p "$r/bin/lib/crops"; cp "$here/bin/lib/crops/cf2g-kernel.txt" "$r/bin/lib/crops/"
while read -r k; do mkdir -p "$r/$(dirname "$k")"; echo kernel > "$r/$k"; done < "$here/bin/lib/crops/cf2g-kernel.txt"
echo translator > "$r/arbace/c/cf2g.ae"; echo script > "$r/tools/gen.ae"; printf ';; first\n(body)\n' > "$w/aot.ae"
fc() { "$r/bin/pyi-clib" forms-check > "$t/o" 2>&1; echo $?; }
[ "$(fc)" = 1 ] && grep -q 'STALE go/arbace/clib/w/aot: no translator digest' "$t/o" && ok "forms-check: a world without the line is stale by name" || no "forms-check, no line: $(cat "$t/o")"
echo 'loaded: arbace.string arbace.c.cf2g' > "$t/log"; "$r/bin/pyi-clib" forms-stamp "$w/aot.ae" "$t/log" tools/gen.ae > "$t/o" 2>&1
grep -q '^;; translator SHA-256 [0-9a-f]\{64\} of: arbace/c/cf2g.ae tools/gen.ae$' <<< "$(sed -n 2p "$w/aot.ae")" && [ "$(sed -n '1p;3p' "$w/aot.ae" | tr '\n' ' ')" = ';; first (body) ' ] \
  && ok "forms-stamp: the second line names the translator's files and digest" || no "forms-stamp: $(cat "$t/o" "$w/aot.ae")"
[ "$(fc)" = 0 ] && ok "forms-check: a stamped world is current" || no "forms-check, current: $(cat "$t/o")"
echo changed >> "$r/arbace/c/cf2g.ae"
[ "$(fc)" = 1 ] && grep -q 'STALE go/arbace/clib/w/aot: the translator changed' "$t/o" && ok "forms-check: a changed translator, stale by name" || no "forms-check, changed: $(cat "$t/o")"
rm "$r/tools/gen.ae"; [ "$(fc)" = 1 ] && grep -q "its translator's tools/gen.ae is gone" "$t/o" && ok "forms-check: a translator file gone, stale" || no "forms-check, gone: $(cat "$t/o")"
rm "$w/aot.ae"; [ "$(fc)" != 0 ] && grep -q 'no committed compiled world' "$t/o" && ok "forms-check: nothing to check fails" || no "forms-check, none: $(cat "$t/o")"
echo 'loaded: arbace.string' > "$t/log"; : > "$w/aot.ae"; ! "$r/bin/pyi-clib" forms-stamp "$w/aot.ae" "$t/log" > "$t/o" 2>&1 \
  && ok "forms-stamp: a log without the translator is refused" || no "forms-stamp without cf2g passed"
# (the function's text captured first: sed writes it in pieces, and grep -q's early exit under pipefail failed the pipe; the
# review of gate-rows-1222, finding 3)
rt=$(sed -n '/^cmd_runtime() {/,/^    programs)/p' "$p")
grep -qF '"$root/bin/pyi-clib" forms-check || rc=1' <<< "$rt" && ok "bin/pyi runtime check reports the stale worlds" || no "runtime check: no forms-check"
# leftovers-1222 row 44: bin/pyi-clib aot's shortcut to a compiled world's committed forms (lib.conf's compiled=1) is taken when
# they are of this node program (nodes.ae's SHA-256 on aot.ae's first line, as aot-forms writes it) and of this translator; it
# looked for the digest of nodes.ae with the translator's sources, which no aot.ae carries, so it never matched. A stub repr-go
# says which forms were printed: the committed ones, or the node program's (the long route, which the stub cannot finish)
cw=$r/go/arbace/clib/cw; mkdir -p "$cw" "$r/tools/pyi/clib/cw"; echo compiled=1 > "$r/tools/pyi/clib/cw/lib.conf"
echo aot-text > "$r/tools/pyi/clib/aot_text.ae"; echo c > "$r/arbace/c.ae"; echo '(nodes)' > "$cw/nodes.ae"
printf '#!/bin/bash
echo "$*" >> "%s"
mkdir -p "$3"; : > "$3/prog.go"
' "$t/repr-go.calls" > "$r/bin/repr-go"; chmod +x "$r/bin/repr-go"
echo 'repr_go_printer_key() { echo printer; }' > "$r/bin/lib/repr-go-host.bash" # the stub printer's key (4de89170b6 put it in OUT's)
cws=$(sha256sum < "$cw/nodes.ae" | cut -c1-64)
printf ';; Code generated (from go/arbace/clib/cw/nodes.ae, SHA-256 %s);
(forms)
' "$cws" > "$cw/aot.ae"
echo 'loaded: arbace.c.cf2g' > "$t/log"; "$r/bin/pyi-clib" forms-stamp "$cw/aot.ae" "$t/log" tools/pyi/clib/aot_text.ae > "$t/o" 2>&1
aot() { rm -rf "$t/aot-out" "$t/repr-go.calls"; "$r/bin/pyi-clib" aot cw "$t/aot-out" > "$t/o" 2>&1; echo "$? $(head -1 "$t/repr-go.calls" 2>/dev/null)"; }
[ "$(aot)" = "0 print $cw/aot.ae $t/aot-out" ] && ok "pyi-clib aot: a compiled world's current committed forms printed, no translation" \
  || no "pyi-clib aot: the committed forms not taken: $(aot) $(tail -2 "$t/o")"
# (the review of gate-rows-1222, finding 4 (a)) a node program that moved under a committed aot.ae: the forms not taken
cp "$cw/nodes.ae" "$t/nodes.keep"; echo '(more)' >> "$cw/nodes.ae"
[ "$(aot | cut -d' ' -f3)" != "$cw/aot.ae" ] && ok "pyi-clib aot: nodes.ae changed under the committed forms, the forms not taken" \
  || no "pyi-clib aot: forms of another node program taken"
cp "$t/nodes.keep" "$cw/nodes.ae"
# (finding 4 (c)) an OUT printed from the committed forms and kept by its key: printed again once aot.ae is regenerated (nodes.ae
# unchanged) or a source its stamp names changes, never kept
keep() { rm -f "$t/repr-go.calls"; "$r/bin/pyi-clib" aot cw "$t/aot-out" > "$t/o" 2>&1; echo "$? $(head -1 "$t/repr-go.calls" 2>/dev/null)"; }
echo '(forms of the stamp)' > "$r/tools/pyi/clib/aot_forms.ae"
"$r/bin/pyi-clib" forms-stamp "$cw/aot.ae" "$t/log" tools/pyi/clib/aot_text.ae tools/pyi/clib/aot_forms.ae > "$t/o" 2>&1
aot > /dev/null; [ "$(keep)" = "0 " ] && ok "pyi-clib aot: an OUT of the current forms kept by its key" || no "pyi-clib aot: not kept: $(keep)"
echo '(forms, again)' >> "$cw/aot.ae"
[ "$(keep)" = "0 print $cw/aot.ae $t/aot-out" ] && ok "pyi-clib aot: aot.ae regenerated over the same nodes.ae, the OUT printed again" \
  || no "pyi-clib aot: an OUT of the old aot.ae kept"
echo changed >> "$r/tools/pyi/clib/aot_forms.ae"
[ "$(keep | cut -d' ' -f2,3)" = "print $r/go/arbace/clib/cw.ae" ] && ok "pyi-clib aot: a source of the stamp changed, the OUT of the stale forms not kept (the long route)" \
  || no "pyi-clib aot: an OUT of stale forms kept"
echo changed >> "$r/tools/pyi/clib/aot_text.ae"
[ "$(aot | cut -d' ' -f3)" != "$cw/aot.ae" ] && ok "pyi-clib aot: a changed translator, the committed forms not taken" || no "pyi-clib aot: stale forms taken"
for s in bin/pyi-clib bin/lib/jsi/ccomp.bash; do
  grep -q 'grep -q "SHA-256 $sha)" "[^"]*" && ! .*forms.stale' "$here/$s" && grep -q 'forms.stamp "' "$here/$s" \
    && ok "$s keeps a world only with a current translator, and stamps it" || no "$s: kept or stamp"
done

echo "fail-open-repr-python-test: $n checks, $([ $fail = 0 ] && echo "all ok" || echo "FAILED")"
exit $fail
