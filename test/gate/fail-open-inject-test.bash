#!/bin/bash
# The injected controls state how their runs must end (fail-open-2-1222, the sweep's item 4; main's rule: every step of the final
# proof must be able to fail). A control run under an injected fault (rv64i's RV64I_LINUX_INJECT, a64i's A64I_INJECT) was judged
# only by its output not being its reference's, whatever its end: a crash, or a hang where an end was due, passed as the fault's
# effect. Each now states its OUTCOME, `timeout` (124) or `exit:N`, joined by `|` (test/asm/controls-rv64i-go.txt,
# test/asm/controls-a64i-go.txt), or its status (test/asm/rv64i/linux_programs.bash's list); any other end fails it. The control
# loops of bin/lib/rv64i/go-check.bash, test/asm/rv64i-go/check.bash, bin/repr-asm (a64i go-check) and linux_programs.bash, as
# written, run on planted controls, wants and a stub emulator; and the data: every injected control states an outcome.
# gate-tests: light (the essential step gate-tests-light, not gate-tests)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/fail-open-inject-test.XXXXXX"); trap 'rm -rf "$t"' EXIT
n=0 fail=0
ok() { n=$((n + 1)); echo "ok   $1"; }
no() { n=$((n + 1)); fail=1; echo "FAIL $1"; }
# the stub emulator: `run ./PROG`, its end by the injected fault (either variable): hang 124, crash 2, pass 0 with the want's
# output, else (differ, the names exit:N) 0 or N with another output
cat > "$t/emu" <<'X'
#!/bin/bash
f=${RV64I_LINUX_INJECT:-${A64I_INJECT:-}}; f=${f#sys:}
case $f in hang) exit 124 ;; crash) echo "fatal error: fault" >&2; exit 2 ;; pass) cat want.txt; exit 0 ;; st3) echo three; exit 3 ;; *) echo other; exit 0 ;; esac
X
chmod +x "$t/emu"
R=$t/root; mkdir -p "$R/test/asm/rv64i-go/s" "$R/test/asm/a64i-go/s" "$R/test/asm/rv64i"
echo want > "$R/test/asm/rv64i-go/s/want.txt"; echo want > "$R/test/asm/a64i-go/s/want.txt"
G=$t/gw; mkdir -p "$G/s"; echo want > "$G/s/want.txt"; echo want > "$G/s/rv64i.out"; echo want > "$G/s/a64i.out"; echo want > "$G/s/native.out"
plant() { # FILE PREFIX: the planted controls, INJECT under PREFIX
  { echo "# planted"
    echo "c-hang s s ${2}hang timeout"; echo "c-crash s s ${2}crash timeout"; echo "c-none s s ${2}hang"
    echo "c-pass s s ${2}pass exit:0"; echo "c-either s s ${2}differ timeout|exit:0"; echo "c-st s s ${2}st3 exit:0"; } > "$1"
}
judge() { # WHAT OUT: each planted control's verdict as stated
  local w=$1 o=$2
  grep -q '^control c-hang: fails as it must.*status 124 as stated: timeout' "$o" && grep -q '^control c-either: fails as it must.*status 0 as stated' "$o" \
    && grep -q '^FAIL: control c-crash: .* ended with status 2, not its stated outcome timeout' "$o" \
    && grep -q '^FAIL: control c-none: .* not its stated outcome (none stated)' "$o" && grep -q '^FAIL: control c-pass: .* passes as s' "$o" \
    && grep -q '^FAIL: control c-st: .* ended with status 3, not its stated outcome exit:0' "$o" \
    && ok "$w: a stated end passes, a crash for a hang, none stated, another status and a pass each fail" || no "$w: $(cat "$o")"
}
loop() { awk -v a="$2" -v b="$3" 'index($0, a) == 1 { on = 1 } on { print } on && index($0, b) == 1 { exit }' "$here/$1"; }
# test/asm/rv64i-go/check.bash
plant "$R/test/asm/controls-rv64i-go.txt" linux:
( root=$R exe=$t/emu gw=$G ran=" s " bad=0; eval "$(loop test/asm/rv64i-go/check.bash 'control_outcome() {' 'done < "$root/test/asm/controls-rv64i-go.txt"')"; echo "bad=$bad" ) > "$t/o1" 2>&1
judge "test/asm/rv64i-go/check.bash" "$t/o1"; grep -qx 'bad=1' "$t/o1" && ok "  its status: bad" || no "  its status: $(tail -1 "$t/o1")"
# bin/lib/rv64i/go-check.bash (the program named PROG.rv64i)
ln -sf "$t/emu" "$t/rv64i"
( root=$R rv64i_exe=$t/rv64i gw=$G td=$R/test/asm/rv64i-go csi=rv64i nonly="" ran=" s " bad=0
  eval "$(loop bin/lib/rv64i/go-check.bash 'control_outcome() {' 'done')"; echo "bad=$bad" ) > "$t/o2" 2>&1
judge "bin/lib/rv64i/go-check.bash" "$t/o2"
# bin/repr-asm, a64i go-check
plant "$R/test/asm/controls-a64i-go.txt" sys:
( root=$R a64i_exe=$t/emu gw=$G ran=" s " bad=0; eval "$(loop bin/repr-asm '        control_outcome() {' '        done < "$root/test/asm/controls-a64i-go.txt"')"; echo "bad=$bad" ) > "$t/o3" 2>&1
judge "bin/repr-asm (a64i go-check)" "$t/o3"
# test/asm/rv64i/linux_programs.bash: its two controls by their stated status
W=$t/lw; mkdir -p "$W"; for p in linux-signal linux-clone; do printf '# exit: 0\n' > "$R/test/asm/rv64i/$p.s"; cp "$t/emu" "$W/$p"; done
lp() { # SIGNAL-FAULT CLONE-FAULT: the loop with the stub's fault names mapped
  cat > "$t/lexe" <<X
#!/bin/bash
case \$RV64I_LINUX_INJECT in nodeliver) RV64I_LINUX_INJECT=$1 ;; notls) RV64I_LINUX_INJECT=$2 ;; esac; export RV64I_LINUX_INJECT; exec "$t/emu" "\$@"
X
  chmod +x "$t/lexe"
  ( root=$R exe=$t/lexe w=$W bad=0; want() { sed -n 's/^# exit: \([0-9]*\)$/\1/p' "$1" | head -1; }
    eval "$(loop test/asm/rv64i/linux_programs.bash 'for c in "linux-signal' 'done')"; echo "bad=$bad" ) > "$t/o4" 2>&1
}
lp crash st3
grep -q '^control linux-signal under RV64I_LINUX_INJECT=nodeliver: fails as it must (status 2, as stated)' "$t/o4" && grep -q '^control linux-clone under RV64I_LINUX_INJECT=notls: fails as it must (status 3, as stated)' "$t/o4" && grep -qx 'bad=0' "$t/o4" \
  && ok "linux_programs.bash: each control ending with its stated status passes" || no "linux_programs.bash: $(cat "$t/o4")"
lp hang pass
grep -q '^FAIL: control linux-signal under RV64I_LINUX_INJECT=nodeliver: status 124, not its stated 2' "$t/o4" && grep -q '^FAIL: control linux-clone under RV64I_LINUX_INJECT=notls: status 0 passes' "$t/o4" && grep -qx 'bad=1' "$t/o4" \
  && ok "linux_programs.bash: a hang for its stated 2 fails; the program's own status passes no control" || no "linux_programs.bash: $(cat "$t/o4")"
# the data: every injected control states an outcome of the vocabulary
bad=""
for f in test/asm/controls-rv64i-go.txt test/asm/controls-a64i-go.txt; do
  bad="$bad$(awk '!/^#/ && NF >= 4 && !($5 ~ /^(timeout|exit:[0-9]+)(\|(timeout|exit:[0-9]+))*$/ && NF == 5) { print " " FILENAME ":" FNR }' "$here/$f")"
done
[ -z "$bad" ] && ok "the data: each injected control of controls-rv64i-go.txt and controls-a64i-go.txt states its outcome" || no "no outcome stated:$bad"
[ "$(grep -cE '^for c in ("linux-[a-z-]+ [A-Z0-9_]+=[a-z]+ [0-9]+" ?)+; do$' "$here/test/asm/rv64i/linux_programs.bash")" = 1 ] \
  && ok "the data: linux_programs.bash's controls state their statuses" || no "linux_programs.bash: a control without its status"
# the two judges of bin/repr-asm's a64i-check and x86i-check (leftovers-1222 row 38), with ARBACE_HOST_EXE: a control's run that ended
# before it could show the fault's difference (the time limit, a crash of the emulator, a lockstep that did not run) finds nothing,
# but for an end its line states; INJECTJ_DIR: the judges of another checkout (the test against main's before the cure)
if [ -n "${ARBACE_HOST_EXE:-}" ]; then
  J=${INJECTJ_DIR:-$here/test/asm} D=$t/judge; mkdir -p "$D/lib/arbace/asm/amd64"
  # x86i's judge's decoder, not reached here: its tables are no input of this test
  echo '(ns arbace.asm.amd64.decode) (defn decode [bs off n] {:fail true})' > "$D/lib/arbace/asm/amd64/decode.ae"
  for x in a64i x86i; do
    w=$D/$x; mkdir -p "$w"; printf 's\t0\t6f6b\n' > "$w/want.tsv"; : > "$w/build.tsv"
    printf '# judge: verdict\n' > "$w/s.s"; printf 's\t%s\n' "$w/s.s" > "$w/list"
    run() { printf '%s\n' "$2" > "$w/s.$1.status"; printf '%s' "$3" > "$w/s.$1.out"; printf '%s' "${4:-}" > "$w/s.$1.err"; }
    printf '0\n' > "$w/s.status"; printf ok > "$w/s.out"; : > "$w/s.err"
    run inject-f-wrong 0 no; run inject-f-status 3 ok; run inject-f-same 0 ok; run inject-f-hang 124 ""; run inject-f-stated 124 ""
    case $x in a64i) run inject-f-died 132 "" "a64i: signal 4 at 0x10: :unimplemented"; k=sys tr=sys- ;;
               *) run inject-f-died 132 "" "x86i: signal 4 at 0x10 :unimplemented"; k=lockstep tr=trace- ;; esac
    echo "$x trace sys: DIFF after 2 system calls: x0" > "$w/s.${tr}f-diff"; echo "$x trace sys: EQUAL: 2 system calls" | { [ $x = a64i ] && cat || sed 's/EQUAL/equal/'; } > "$w/s.${tr}f-equal"
    echo "$x trace: operation not permitted" > "$w/s.${tr}f-refused"; : > "$w/s.${tr}f-empty"
    { for c in wrong status same hang died; do echo "$c inject s f:$c"; done; echo "stated inject s f:stated timeout"
      for c in diff equal refused empty; do echo "$c $k s f:$c"; done; } > "$w/controls"
    case $x in a64i) call="(asm.a64i-judge/controls \"$w\" \"$w/controls\" true)" ;; *) call="(asm.x86i-judge/controls \"$w\" \"$w/list\" \"$w/controls\")" ;; esac
    st=0; ( ulimit -v 8388608; ARBACE_PATH=$D/lib:$here timeout 300 "$ARBACE_HOST_EXE" -e "(do (load-file \"$J/${x}_judge.ae\") nil)" -e "$call" ) > "$w/log" 2>&1 || st=$?
    got=$(sed -n 's/^\(FAIL: \)\{0,1\}control \([a-z]*\): fails as it must$/\2/p' "$w/log" | tr '\n' ' ')
    [ "$st" = 1 ] && [ "$got" = "wrong status stated diff " ] && [ "$(grep -c 'control ' "$w/log")" -ge 10 ] \
      && ok "${x}_judge.ae: a wrong answer, a stated end and a difference found pass; a hang, a crash, no lockstep and the same answer fail" \
      || no "${x}_judge.ae: passed: $got(status $st): $(tail -3 "$w/log")"
  done
fi
echo "fail-open-inject-test: $n checks, $([ $fail = 0 ] && echo "all ok" || echo "FAILED")"
exit $fail
