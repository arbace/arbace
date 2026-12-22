#!/bin/bash
# rv64i's synthetic programs (RV7; doc/asm/RISCV64-SURVEY.md §7.3, "As built: RV7, the synthetic programs"; RVS58):
#
#   test/asm/rv64i/synth.bash DIR [--record] [--no-build] [--run [--only NAME,...]]
#
# 1. test/asm/rv64i/gen.ae writes the programs into DIR (synth-NAME.s, one an RV64GC family, seeded and self-checking: each
#    case's expectation computed by the generator's exact model, which is audited first against its known answers, the host's
#    round-to-nearest results and the directed modes' brackets) and holds their digests to test/asm/rv64i/synth-digests.edn
#    (--record writes them);
# 2. unless --no-build, test/asm/rv64i/synth_check.ae builds each (Arbace's riscv64 assembler, C on, and static linker) and proves
#    it: its .text decoded to the instructions the encoder emitted and back to the same bytes, its forms read and printed
#    back byte for byte;
# 3. the controls, each must fail (test/asm/controls-rv64i-synth.txt): a wrong digest, an altered known answer of the model,
#    an executable with a changed register field, one program's forms against another's text, and (--run) a program with a
#    wrong expectation;
# 4. --run: each program run on rv64i (RV64I, default bin/rv64i) in both routes: AOT, step 2's executable, its bytes decoded
#    (`RV64I run EXE`), and eval, its forms laid out by `RV64I eval-build` and lowered by rv64i (`RV64I run --forms`); the
#    exit status is the verdict, 0 a pass, else the failing case's number, reported with the case's line (# N: ...); a
#    panic or an exit over 250 is not a verdict; and (RVS61 (a), the relaxation differential, RV9) each program with its cases'
#    `jal ra, check` written as `call check`, assembled with +relax and linked relaxed (NAME.relax) and with --no-relax
#    (NAME.norelax), both run from their bytes to the same verdict; and (RVS48 (b), RVS80) the same program laid out for eval
#    relaxed and --no-relax (eval-relax/, eval-norelax/: the placeholders where RV6's relaxation put them, as it left them), each
#    one's forms checked whole against NAME.relax's and NAME.norelax's words at their addresses and run from its forms to the same
#    verdict. --only NAME,... runs those programs alone (and the control).
#    The rows [ROUTE/NAME RESULT ""] of a whole run are held to test/asm/rv64i-synth-results-riscv64.edn (--record writes them
#    from a run with no fault; bin/reap reads them).
# No libc, no host toolchain, no emulator; light (under 2 GiB, about 2 minutes).
set -euo pipefail
root=$(cd "$(dirname "$0")/../../.." && pwd)
# shellcheck source=/dev/null
. "$root/bin/lib/tmpdir.bash" 2>/dev/null || { mkdir -p "$root/.tmp/tmp"; export TMPDIR=${TMPDIR:-$root/.tmp/tmp}; }
# shellcheck source=/dev/null
. "$root/bin/lib/tools.bash"
[ $# -ge 1 ] || { echo "usage: test/asm/rv64i/synth.bash DIR [--record] [--no-build] [--run]" >&2; exit 2; }
mkdir -p "$1"; dir=$(cd "$1" && pwd); shift
rec= build=1 run= only=
while [ $# -gt 0 ]; do a=$1; shift; case $a in --record) rec=1 ;; --no-build) build= ;; --run) run=1 ;; --only) only=$1; shift ;; *) echo "synth.bash: unknown option $a" >&2; exit 2 ;; esac; done
export REPR_ASM_RISCV64_TABLE=$root/asm/riscv64/table.edn REPR_ASM_TABLE=$root/asm/riscv64/table.edn
gen=$root/test/asm/rv64i/gen.ae chk=$root/test/asm/rv64i/synth_check.ae digests=$root/test/asm/rv64i/synth-digests.edn
# tool ARGS...: arbace_tool, its output less the evaluator's reflection notes; its status
tool() { local rc=0; arbace_tool "$@" > "$dir/.tool.out" 2>&1 || rc=$?; grep -v 'recur arg for primitive local\|Auto-boxing loop arg' "$dir/.tool.out" || true; return $rc; }

rm -f "$dir"/synth-*.s
tool -e "(do (load-file \"$gen\") nil)" -e "(asm.rv64i-gen/main \"$dir\" \"$digests\" \"$rec\")" || exit 1
: > "$dir/synth.list"; for f in "$dir"/synth-*.s; do n=${f##*/}; echo "${n%.s}" >> "$dir/synth.list"; done

bad=0
ctl=$root/test/asm/controls-rv64i-synth.txt
carg() { awk -v k="_control/$1" -v i="$2" '$1 == k { print $(i + 1) }' "$ctl"; }
# the controls of the generator: a wrong digest, an altered known answer
first=$(carg digest 1)
sed "s/\"$first\" \"\(.\)/\"$first\" \"x/" "$digests" > "$dir/control-digests.edn"
# fail-open-3-1222: any non-zero exit of the generator was taken for the control's failure (a load error, a crash); it must fail
# by its judge's own words, naming the altered program alone
if arbace_tool -e "(do (load-file \"$gen\") nil)" -e "(asm.rv64i-gen/main \"$dir/control\" \"$dir/control-digests.edn\" \"\")" > "$dir/control-digests.out" 2>&1; then
  echo "FAIL: rv64i synth control: a wrong digest of $first passes"; bad=1
elif grep -qxF "FAIL: rv64i synth: the digests differ from $dir/control-digests.edn: [\"$first\"]" "$dir/control-digests.out"; then
  echo "rv64i synth control: a wrong digest of $first fails, as it must"
else echo "FAIL: rv64i synth control: the generator failed, not by $first's digest: $(grep -v 'recur arg\|Auto-boxing' "$dir/control-digests.out" | tail -1)"; bad=1; fi
tool -e "(do (load-file \"$gen\") nil)" -e "(asm.rv64i-gen/control-model $(carg model 1))" || bad=1

if [ -n "$build" ]; then
  tool -e "(do (load-file \"$chk\") nil)" -e "(asm.rv64i-check/-main \"check\" \"$dir\" \"$dir/synth.list\")" || bad=1
  tool -e "(do (load-file \"$chk\") nil)" -e "(asm.rv64i-check/-main \"controls\" \"$dir\" \"$(carg decode 1)\" \"$(carg forms 2)\")" || bad=1
fi

if [ -n "$run" ]; then
  rv=${RV64I:-$root/bin/rv64i}
  [ -x "$rv" ] || { echo "FAIL: rv64i synth --run: no rv64i ($rv)"; exit 1; }
  [ -n "$build" ] || { echo "FAIL: rv64i synth --run needs the build" >&2; exit 2; }
  tool -e "(do (load-file \"$gen\") nil)" -e "(asm.rv64i-gen/control-wrong-expect \"$dir\" $(carg expect 2))" || bad=1
  echo control-expect > "$dir/control.list"
  tool -e "(do (load-file \"$chk\") nil)" -e "(asm.rv64i-check/-main \"check\" \"$dir\" \"$dir/control.list\")" || bad=1
  # eval's builds: the forms laid out by Arbace's assembler and linker, never encoded (bin/rv64i eval-build)
  ev=$dir/eval; rm -rf "$ev"; mkdir -p "$ev"
  cat "$dir/synth.list" "$dir/control.list" | while read -r n; do [ -z "$only" ] || [[ ",$only," == *",$n,"* ]] || [ "$n" = control-expect ] || continue; printf '%s\t%s\n' "$n" "$dir/$n.s"; done > "$ev/run.list"
  "$rv" eval-build "$ev/run.list" "$ev" 2>&1 | grep -v 'recur arg for primitive local\|Auto-boxing loop arg' || true
  # the relaxed link's eval (RVS48 (b)): the `call check` programs laid out relaxed and --no-relax, each one's forms held whole to
  # the relaxed and the unrelaxed AOT executables' words; then the control's layout, blind to the relaxation, which must not hold
  for m in relax norelax; do
    rm -rf "$dir/eval-$m"; mkdir -p "$dir/eval-$m"
    while IFS=$'\t' read -r n _; do printf '%s\t%s\n' "$n" "$dir/$n.relax.s"; done < "$ev/run.list" > "$dir/eval-$m/run.list"
    tool -m arbace.asm.riscv64.eval build "$dir/eval-$m/run.list" "$dir/eval-$m" "$([ $m = relax ] && echo relax || echo no-relax)" || bad=1
    while IFS=$'\t' read -r n _; do
      if [ -f "$dir/eval-$m/$n.forms" ] && [ -f "$dir/$n.$m" ]; then
        "$rv" forms-check "$dir/$n.$m" "$dir/eval-$m/$n.forms" > "$dir/eval-$m/$n.fc" 2>&1 || true
        if grep -qE '^forms-check: ([0-9]+) of \1 equal, 0 differ, 0 not lowered, 0 not decoded$' "$dir/eval-$m/$n.fc"
        then echo "rv64i synth: $n (eval-$m): $(tail -1 "$dir/eval-$m/$n.fc")"
        else echo "FAIL: rv64i synth: $n (eval-$m): $(tail -1 "$dir/eval-$m/$n.fc")"; bad=1; fi
      else # fail-open-3-1222: a program of the run with no forms or no executable was skipped unsaid
        echo "FAIL: rv64i synth: $n (eval-$m): no $([ -f "$dir/eval-$m/$n.forms" ] && echo "executable $n.$m" || echo "forms")"; bad=1
      fi
    done < "$ev/run.list"
  done
  subj=$(carg relax-blind 1); rm -rf "$dir/eval-blind"; mkdir -p "$dir/eval-blind"
  printf '%s\t%s\n' "$subj" "$dir/$subj.relax.s" > "$dir/eval-blind/run.list"
  tool -m arbace.asm.riscv64.eval build "$dir/eval-blind/run.list" "$dir/eval-blind" relax-blind || bad=1
  "$rv" forms-check "$dir/$subj.relax" "$dir/eval-blind/$subj.forms" > "$dir/eval-blind/$subj.fc" 2>&1 || true
  # fail-open-3-1222: forms-check's crash or refusal (no summary line) was taken for the control's difference; its summary must
  # say it, not all equal
  if [ -f "$dir/eval-blind/$subj.forms" ] && grep -qE '^forms-check: [0-9]+ of [0-9]+ equal, [0-9]+ differ, [0-9]+ not lowered, [0-9]+ not decoded$' "$dir/eval-blind/$subj.fc" \
     && ! grep -qE '^forms-check: ([0-9]+) of \1 equal, 0 differ, 0 not lowered, 0 not decoded$' "$dir/eval-blind/$subj.fc"
  then echo "rv64i synth control: $subj laid out blind to the relaxation differs from its relaxed build, as it must ($(tail -1 "$dir/eval-blind/$subj.fc"))"
  else echo "FAIL: rv64i synth control: $subj laid out blind to the relaxation: $(tail -1 "$dir/eval-blind/$subj.fc")"; bad=1; fi
  runs=0 fails=0; : > "$dir/rows.txt"
  while IFS=$'\t' read -r n _; do
    for route in aot eval relax norelax eval-relax eval-norelax; do
      st=0
      # AOT: this script's executable (its bytes decoded by rv64i); eval: the forms (bin/rv64i run --forms); relax, norelax
      # (RVS61 (a), the relaxation differential): the program assembled with +relax and linked relaxed and with --no-relax;
      # eval-relax, eval-norelax (RVS48 (b)): that program laid out for eval, relaxed and --no-relax, run from its forms
      if [ $route = aot ]; then timeout 900 "$rv" run "$dir/$n" > "$dir/$n.$route.out" 2>&1 || st=$?
      elif [ $route = relax ] || [ $route = norelax ]; then timeout 900 "$rv" run "$dir/$n.$route" > "$dir/$n.$route.out" 2>&1 || st=$?
      elif [ $route = eval-relax ] || [ $route = eval-norelax ]; then
        e=$dir/eval-${route#eval-}
        if [ -f "$e/$n.forms" ]; then timeout 900 "$rv" run --forms "$e/$n.forms" "$e/$n.eval" > "$dir/$n.$route.out" 2>&1 || st=$?
        else echo "not laid out for eval" > "$dir/$n.$route.out"; st=255; fi
      elif [ -f "$ev/$n.forms" ]; then timeout 900 "$rv" run --forms "$ev/$n.forms" "$ev/$n.eval" > "$dir/$n.$route.out" 2>&1 || st=$?
      else echo "not laid out for eval" > "$dir/$n.$route.out"; st=255; fi
      runs=$((runs + 1))
      crash=$(grep -m1 -E '^(panic|fatal error|rv64i: )' "$dir/$n.$route.out" || true)
      if [ "$n" = control-expect ]; then
        want=$(carg expect 2)
        if [ "$st" = "$want" ] && [ -z "$crash" ]; then echo "rv64i synth control: control-expect ($route) exits $want, as it must"
        else echo "FAIL: rv64i synth control: control-expect ($route) exits $st, not $want ${crash}"; bad=1; fi
      elif [ $st = 0 ] && [ -z "$crash" ]; then echo "rv64i synth: $n ($route): pass"; printf '%s/%s\tpass\n' "$route" "$n" >> "$dir/rows.txt"
      else
        fails=$((fails + 1)); bad=1; printf '%s/%s\tfail\n' "$route" "$n" >> "$dir/rows.txt"
        if [ -n "$crash" ] || [ $st -gt 250 ]; then echo "FAIL: rv64i synth: $n ($route): exit $st, not a verdict: ${crash:-$(head -c 200 "$dir/$n.$route.out" | tr '\n' ' ')}"
        else echo "FAIL: rv64i synth: $n ($route): case $(grep -m1 "^	# $st: " "$dir/$n.s" | sed 's/^	# //' || echo "$st")"; fi
      fi
    done
  done < "$ev/run.list"
  echo "rv64i synth: $runs runs, $fails failing"
  # the record (RV9, the REAP cells): a row a program and route, [ROUTE/NAME RESULT ""], written by --record from a whole run with
  # no fault, held to on a whole run without it
  res=$root/test/asm/rv64i-synth-results-riscv64.edn
  { echo ";; rv64i's synthetic programs by route (bin/rv64i synth DIR --run --record; test/asm/rv64i/synth.bash; doc/asm/RISCV64-SURVEY.md,"
    echo ";; \"As built: RV7, the synthetic programs\", \"As built: RV9\"): test/asm/rv64i/gen.ae's 19 programs (their digests"
    echo ";; test/asm/rv64i/synth-digests.edn) run on rv64i, the exit status the verdict: eval/NAME from the forms, aot/NAME from the"
    echo ";; proven executable's bytes, relax/NAME and norelax/NAME (RVS61 (a), the relaxation differential) from the program assembled"
    echo ";; with +relax and linked relaxed and with --no-relax, eval-relax/NAME and eval-norelax/NAME (RVS48 (b)) that program laid out"
    echo ";; for eval relaxed and --no-relax, run from its forms: :pass, else a class of test/asm/divergences-rv64i.edn. Written by the"
    echo ";; check, never by hand. Read with the Clojure reader."
    echo "["
    LC_ALL=C sort "$dir/rows.txt" | awk -F'\t' '{printf "[\"%s\" :%s \"\"]\n", $1, $2}'
    echo "]"; } > "$dir/results.edn"
  if [ -n "$only" ]; then :
  elif [ -n "$rec" ]; then
    if [ $bad = 0 ]; then cp "$dir/results.edn" "$res"; echo "rv64i synth: recorded test/asm/rv64i-synth-results-riscv64.edn"
    else echo "rv64i synth: not recorded (a fault)"; fi
  elif ! cmp -s "$dir/results.edn" "$res"; then
    echo "FAIL: rv64i synth: the runs differ from test/asm/rv64i-synth-results-riscv64.edn (--record)"; diff "$res" "$dir/results.edn" | head -5; bad=1
  fi
fi
[ $bad = 0 ] || { echo "FAIL: rv64i synth"; exit 1; }
echo "rv64i synth: passed"
