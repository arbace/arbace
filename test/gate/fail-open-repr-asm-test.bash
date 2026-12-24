#!/bin/bash
# repr-asm's encode and decode controls and rv64i's synthetic programs (fail-open-3-1222, the sweep's item 6; main's rule: every
# step of the final proof must be able to fail). bin/repr-asm's encode-check (amd64: encode, print, cross) and decode-check's
# (amd64, riscv64) controls were left, "not in this run", when a file of theirs was missing though its corpus or level ran whole;
# test/asm/rv64i/synth.bash took any non-zero exit of the generator for the wrong digest's control, skipped a program with no forms
# or executable, and took forms-check's crash for the relax-blind control's difference. The blocks as written, on stubs.
# gate-tests: light (the essential step gate-tests-light, not gate-tests)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/fail-open-repr-asm-test.XXXXXX"); trap 'rm -rf "$t"' EXIT
n=0 fail=0
ok() { n=$((n + 1)); echo "ok   $1"; }
no() { n=$((n + 1)); fail=1; echo "FAIL $1"; }
a=$here/bin/repr-asm s=$here/test/asm/rv64i/synth.bash
eval "$(sed -n '/^    ran_whole() {/p' "$a")"; eval "$(sed -n '/^    ctl_missing() {/,/^    }/p' "$a")"
cm() { ( ids=("${@:6}"); only=$5; ctl_missing c1 "$1" "$2" "$3" "$4"; echo "st=$?" ); }
o=$(cm mc-x86/a "" mc-x86/b /p/b "" mc-x86); grep -q '^FAIL: control c1: left, a file of a corpus run whole not in its list' <<< "$o" && grep -qx 'st=1' <<< "$o" \
  && ok "encode-check: a control's file missing from a corpus run whole fails" || no "encode whole: $o"
o=$(cm mc-x86/a "" mc-x86/b /p/b "$t/only" mc-x86); grep -qx 'control c1: left (not in this run)' <<< "$o" && grep -qx 'st=0' <<< "$o" && ok "encode-check: a partial run (--only) leaves it" || no "encode only: $o"
o=$(cm musl/a "" mc-x86/b /p/b "" mc-x86); grep -qx 'st=0' <<< "$o" && ok "encode-check: a file of a corpus not run leaves it" || no "encode not run: $o"
[ "$(grep -c 'then ctl_missing "$cid" "$subj" "$sp" "$ref" "$rp" || fails=$((fails + 1)); continue; fi' "$a")" = 3 ] && ok "encode-check's three control loops use it" || no "encode-check: a loop leaves a missing file"
[ "$(grep -c 'echo "FAIL: control $cid: left, a file not in the level.s list ($subj or $ref)"; fails=$((fails + 1)); continue; fi' "$a")" = 2 ] \
  && ! grep -q 'if \[ -z "$a" \] || \[ -z "$b" \]; then echo "control $cid: left (not in this run)"' "$a" && ok "decode-check (amd64, riscv64): a file its run level's list lacks fails the control" || no "decode-check: left"
# synth.bash's wrong-digest control, its generator a stub
D=$(awk 'index($0, "first=$(carg digest 1)") { on = 1 } on { print } on && index($0, "else echo \"FAIL: rv64i synth control: the generator failed") { exit }' "$s")
dg() { ( dir=$t/sd; mkdir -p "$dir"; digests=$t/dg.edn gen=g bad=0; printf '{"synth-a" "aa"}\n' > "$digests"
         carg() { echo synth-a; }; arbace_tool() { echo "$STUB_OUT"; return "$STUB_ST"; }; eval "$D"; echo "bad=$bad" ); }
o=$(STUB_ST=1 STUB_OUT="FAIL: rv64i synth: the digests differ from $t/sd/control-digests.edn: [\"synth-a\"]" dg)
grep -q 'a wrong digest of synth-a fails, as it must' <<< "$o" && grep -qx 'bad=0' <<< "$o" && ok "synth: the wrong digest fails by its judge's words: the control holds" || no "synth digest: $o"
o=$(STUB_ST=1 STUB_OUT="Exception: no such var" dg); grep -q '^FAIL: rv64i synth control: the generator failed, not by synth-a' <<< "$o" && grep -qx 'bad=1' <<< "$o" \
  && ok "synth: the generator's crash is not the control's failure" || no "synth crash: $o"
o=$(STUB_ST=0 STUB_OUT="ok" dg); grep -qx 'bad=1' <<< "$o" && ok "synth: a wrong digest that passes fails, as before" || no "synth pass: $o"
grep -q 'echo "FAIL: rv64i synth: $n (eval-$m): no $(\[ -f "$dir/eval-$m/$n.forms" \] && echo "executable $n.$m" || echo "forms")"; bad=1' "$s" \
  && ok "synth: a program with no forms or executable fails" || no "synth: a program without forms skipped"
B=$(awk 'index($0, "  if [ -f \"$dir/eval-blind/$subj.forms\" ] && grep -qE") { on = 1 } on { print } on && /^  else echo "FAIL: rv64i synth control: .subj laid out blind/ { exit }' "$s")
bl() { ( dir=$t/b subj=p bad=0; mkdir -p "$dir/eval-blind"; : > "$dir/eval-blind/p.forms"; printf '%s\n' "$1" > "$dir/eval-blind/p.fc"; eval "$B"; echo "bad=$bad" ); }
o=$(bl "forms-check: 10 of 12 equal, 2 differ, 0 not lowered, 0 not decoded"); grep -qx 'bad=0' <<< "$o" && ok "synth relax-blind: a summary that differs holds the control" || no "blind differs: $o"
o=$(bl "panic: index out of range"); grep -qx 'bad=1' <<< "$o" && ok "synth relax-blind: forms-check's crash fails the control" || no "blind crash: $o"
o=$(bl "forms-check: 12 of 12 equal, 0 differ, 0 not lowered, 0 not decoded"); grep -qx 'bad=1' <<< "$o" && ok "synth relax-blind: all equal fails it, as before" || no "blind equal: $o"
echo "fail-open-repr-asm-test: $n checks, $([ $fail = 0 ] && echo "all ok" || echo "FAILED")"
exit $fail
