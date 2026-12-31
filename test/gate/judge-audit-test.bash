#!/bin/bash
# The core's judges fail when they compared nothing (judge-audit-1223: two harnesses said "equal" without having compared). Each
# plant below passed the judge as it was; the judge's own code runs, sourced or cut out of its script, over planted rows and
# stubs of the tools: no tool, no build, seconds. JUDGE_AUDIT_SRC=DIR: another checkout's bin/ judged by the same plants (the
# base a cure was made on: every "must fail" row passes there).
# gate-tests: light (the essential step gate-tests-light, not gate-tests)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd); src=${JUDGE_AUDIT_SRC:-$here}
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
. "$here/bin/lib/core/ask.bash" # out_has
t=$(mktemp -d "$TMPDIR/judge-audit-test.XXXXXX"); trap 'rm -rf "$t"' EXIT
n=0 fail=0
# must fail|pass NAME WORDS CMD...: CMD's status, and WORDS in its output when it fails
must() {
  local how=$1 name=$2 words=$3 st; shift 3; n=$((n + 1))
  ("$@") > "$t/o" 2>&1; st=$?
  if [ "$how" = pass ] && [ $st = 0 ]; then echo "ok   $name: passes"
  elif [ "$how" = fail ] && [ $st != 0 ] && grep -q -- "$words" "$t/o"; then echo "ok   $name: fails ($(grep -m1 -- "$words" "$t/o" | sed 's/^ *//' | cut -c1-110))"
  else fail=1; echo "FAIL $name: status $st, wanted $how${words:+ by \"$words\"}: $(tail -2 "$t/o" | tr '\n' ' ' | cut -c1-200)"; fi
}
L=$src/bin/lib/core
body() { sed -n "/^$2() {/,/^}/p" "$1"; }

# ---- the round trips (haskell, ocaml, python, go): a tree of its own, the judge a stub that writes $ROWS and ends 0 as the real
# one does on refusals
r=$t/root; mkdir -p "$r/bin" "$r/test/core/kernel" "$r/test/haskell/records" "$r/test/python/samples" "$r/go/test" "$r/packs/a/haskell-stg-libs-O0-ghc-9.14.1/p" "$r/packs/b/haskell-stg-progs"
ln -s "$src/bin/lib" "$r/bin/lib"; : > "$r/VERSION"  # a checkout to the root guard (bin/lib/core/named.bash, which the drivers read)
printf '#!/bin/bash\nprintf "%%s\\n" "%s" "%s"\n' "$r/packs/a" "$r/packs/b" > "$r/bin/oracle-records"; chmod +x "$r/bin/oracle-records"
for x in a b; do echo x > "$r/packs/a/haskell-stg-libs-O0-ghc-9.14.1/p/$x.stg.ae"; echo 'x = 1' > "$r/test/python/samples/$x.py"; done
printf 'ok\ta.go\nok\tb.go\n' > "$r/forms.tsv"; mkdir -p "$r/oi/lib"; printf 'a\nb\n' > "$r/oi/lib/order.txt"
printf '%s\n' samples/a.py samples/b.py > "$r/test/python/essential-aot.txt"
trip() { # CROP PREFIX ROWS [FLAG]: CROP's driver over two units, PREFIXa and PREFIXb, its judge writing ROWS (@ the prefix); ocaml has a third, testlib/Testing
  local crop=$1 pre=$2 rows=$3 rc=${4:-}
  root=$r work=$t/work main=$r; mkdir -p "$work"
  arbace_tool() {
    if [ "$3" = ir ]; then awk -F'\t' '{ print $1 "\t" $3 "\tok\t" }' "$4" > "$5"; return; fi
    printf "${rows//@/$pre}" > "$5"; [ "$crop" != ocaml ] || printf 'testlib/Testing\tpass\t-\t1\t\n' >> "$5"
  }
  . "$L/$crop" || return 2
  case $crop in
    haskell) run_haskell --libs ;;
    ocaml) OI_DIR=$r/oi run_ocaml --stdlib ;;
    python) run_python --essential ;;
    go) GO_CORE_FORMS=$r/forms ARBACE_GOROOT=$r/go run_go $rc ;;
  esac
}
for c in haskell:lib/p/ ocaml:stdlib/ python:samples/ go:; do
  crop=${c%%:*} pre=${c#*:}; x=; [ "$crop" = python ] && x=.py
  a="@a$x\tpass\t-\t1\t\n"
  # (go's run here is of its whole corpus, which fails when no record is there; with one, below)
  want=pass text=; [ "$crop" = go ] && want=fail text='NO RECORD'
  must $want "$crop: a pass and a refusal by name" "$text" trip "$crop" "$pre" "$a@b$x\trefused\tshape\t1\tno shape\n"
  must fail "$crop: a crash of the lowering written as a refusal" "no refusal by name" trip "$crop" "$pre" "$a@b$x\trefused\tlower\t1\tNullPointerException\n"
  must fail "$crop: a unit with no row" "have no row" trip "$crop" "$pre" "$a"
done
must fail "go: a crash of the checker or the printer" "no refusal by name" trip go "" 'a\tpass\t-\t1\t\nb\trefused\tcrash\t1\tthe printer: NullPointerException\n'
must fail "python: IR its own verifier refuses" "no refusal by name" trip python samples/ 'samples/a.py\tpass\t-\t1\t\nsamples/b.py\trefused\tinvalid\t1\tx\n'
must fail "go: a unit judged twice" "a second row" trip go "" 'a\tpass\t-\t1\t\nb\tpass\t-\t1\t\nb\tpass\t-\t1\t\n'
recording() { (trip go "" "$1" --record); local st=$?; [ $st != 0 ] && [ -e "$r/test/core/kernel/go-results.edn" ] && echo "a record written"; [ $st = 0 ] && [ ! -e "$r/test/core/kernel/go-results.edn" ] && { echo "no record"; st=1; }; rm -f "$r/test/core/kernel/go-results.edn"; return $st; }
must fail "go --record: a crash is not recorded" "nothing recorded" recording 'a\tpass\t-\t1\t\nb\trefused\tlower\t1\tx\n'
must pass "go --record: a pass and a refusal by name are" "" recording 'a\tpass\t-\t1\t\nb\trefused\tshape\t1\tx\n'
must fail "go: every unit refused" "no unit passed" trip go "" 'a\trefused\tshape\t1\tx\nb\trefused\tshape\t1\tx\n'
printf '{:units 2 :pass 2 :fail 0 :refused {}\n :failing []}\n' > "$r/test/core/kernel/go-results.edn"
must fail "go: a recorded pass now refused" "1 pass, 2 recorded" trip go "" 'a\tpass\t-\t1\t\nb\trefused\tshape\t1\tx\n'
printf '{:units 2 :pass 1 :fail 0 :refused {:shape 1}\n :failing []}\n' > "$r/test/core/kernel/go-results.edn"
must pass "go: the record's counts" "" trip go "" 'a\tpass\t-\t1\t\nb\trefused\tshape\t1\tx\n'
rm "$r/test/core/kernel/go-results.edn"

# python's ir rows (arbace.kernel.python ir-row, judges-named-3-1223): a crash of the reader or the compiler is its own class, crash,
# never no-ir; the driver fails it by name (the class itself is held by python-sample's controls ir-crash, ir-text, ir-other)
pyir() { # RAW: the driver over the two samples, the ir verb's rows RAW, the judge passing what it is given
  root=$r work=$t/work main=$r; local raw=$1; mkdir -p "$work"
  arbace_tool() { if [ "$3" = ir ]; then printf "$raw" > "$5"; return; fi; awk -F'\t' '{ print $1 "\tpass\t-\t1\t" }' "$6" > "$5"; }
  . "$L/python" || return 2; run_python --essential
}
must pass "python: a source the reader refuses, no-ir" "" pyir 'samples/a.py\tx\tok\t\nsamples/b.py\t-\tno-ir\tnot read: x\n'
must fail "python: a crash of the compiler, crash" "no refusal by name" pyir 'samples/a.py\tx\tok\t\nsamples/b.py\t-\tcrash\tjava.lang.NullPointerException\n'

# ocaml's programs without a Lambda: the typer's type error is a refusal, its time limit and any other exception a crash
verdict() { . "$L/judged.bash"; [ "$(typer_verdict "$1" "$t/none" "$t/err")" = no-dump ] || { echo "a crash"; return 1; }; }
echo 'Execution error (ExceptionInfo) at arbace.repr.ocaml.typer.env/type-error (env.ae:85).' > "$t/err"
must pass "ocaml's typer: a type error is no-dump" "" verdict 1
echo 'Execution error (ExceptionInfo) at arbace.repr.ocaml.typer.fmt/fail (fmt.ae:26).' >> "$t/err"; sed -i 1d "$t/err"
must pass "ocaml's typer: a format's type error is no-dump" "" verdict 1
must fail "ocaml's typer: a time limit" "a crash" verdict 124
echo 'Execution error (NullPointerException) at arbace.repr.ocaml.typer/x (typer.ae:1).' > "$t/err"
must fail "ocaml's typer: an exception of another kind" "a crash" verdict 1

# ---- scheme: every expansion failing left no dump, and the verb ended 0
schemes() {
  root=$t/si work=$t/work; mkdir -p "$root/.tmp/si"; printf '#!/bin/bash\nexit 1\n' > "$root/.tmp/si/si-light"; chmod +x "$root/.tmp/si/si-light"; : > "$root/.tmp/si/psyntax.pp.ss"
  eval "$(body "$L/scheme" run_scheme)"
  scheme_list() { printf 'x\t%s\tf\tl\t-\n' "$t" > "$2/list.tsv"; echo rec > "$2/record"; }
  run_scheme
}
must fail "scheme: no program dumped" "none judged" schemes
# ---- scheme: one program dumped, the other's expansion failed (STATUS): the count of programs without a dump was printed and nothing
# held (judges-named-3-1223). What the expansion left is judged by si's judge (here a stub that ends with JUDGE and says it was
# asked; the real one's verdicts, over si's record: core-cures-test's rows "N9: scheme, no dump"), and the program dumped all the same
schemes2() { # CORPUS STATUS JUDGE
  local judged=$3 corpus=$1
  root=$t/si2 work=$t/work2; rm -rf "$root" "$work" "$t/asked"; mkdir -p "$root/.tmp/si" "$work"; : > "$root/.tmp/si/psyntax.pp.ss"
  printf '#!/bin/bash\nfor a; do o=$f; f=$a; done\n[ "$f" = x.sps ] || { echo "Exception: y" >&2; exit %s; }\necho dump > "$o"\n' "$2" > "$root/.tmp/si/si-light"; chmod +x "$root/.tmp/si/si-light"
  eval "$(body "$L/scheme" scheme_nodump_held)"; eval "$(body "$L/scheme" run_scheme)"
  scheme_list() { printf 'x\t%s\tx.sps\tl\t-\ns/y\t%s\ty.sps\tl\t-\n' "$t" "$t" > "$2/list.tsv"; echo "$t/rec.edn" > "$2/record"; }
  arbace_tool() {
    if [ "$2" = arbace.scheme.check ]; then echo "$3 $5 $6 $(cat "$4/s__y.rc") $(cat "$4/s__y.err")" >> "$t/asked"; echo "  FAILING crash s/y"; return "$judged"; fi
    echo dumps >> "$t/asked"
  }
  run_scheme --corpus "$corpus"; local st=$?
  echo "asked: $(paste -sd' ' "$t/asked")"; return $st
}
schemes2_asked() { out_has '^asked: judge --only s/y 255 Exception: y dumps$' -- schemes2 check 255 0; }
must pass "scheme: a program without a dump whose end si's judge takes" "" schemes2 check 255 0
must pass "scheme: si's judge is given the expansion's status and error, and the dumps are judged beside" "" schemes2_asked
must fail "scheme: a program without a dump whose end si's judge rejects" "FAIL s/y: no dump, and its expansion's end is not what si's record says" schemes2 check 255 1
must fail "scheme: the dumps are judged though a program without one failed" "asked: judge .* dumps$" schemes2 check 255 1
must fail "scheme: an expansion that ends with 0 and leaves no dump, whatever the judge says" "FAIL s/y: no dump, though its expansion ended with status 0" schemes2 check 0 0
must fail "scheme: a corpus whose record holds no failed expansion" "FAIL s/y: no dump, and si's record of srfi holds no failed expansion" schemes2 srfi 255 0

# ---- go-idiom: gofmt and vet that failed counted 0 findings
idiom() { # GOFMT VET: stubs of the two (shell text); 1 when either count is 0 though its tool failed
  local g=$t/goroot; rm -rf "$g" "$t/mod"; mkdir -p "$g/bin" "$t/mod" "$t/pk"; echo 'package p' > "$t/pk/a.go"
  printf '#!/bin/bash\n%s\n' "$1" > "$g/bin/gofmt"; printf '#!/bin/bash\n%s\n' "$2" > "$g/bin/go"; chmod +x "$g/bin/"*
  ARBACE_GOROOT=$g GO_IDIOM_MODULE=$t/mod GO_IDIOM_PKG=ja_test "$L/go-idiom" "$t/pk" > "$t/idiom" 2>&1
  cat "$t/idiom"; ! grep -q '^\(gofmt-changed\|vet-findings\) -1' "$t/idiom"
}
must pass "go-idiom: both ran" "" idiom 'exit 0' 'exit 0'
must fail "go-idiom: gofmt failed" "gofmt-changed -1" idiom 'echo a.go:1: x >&2; exit 2' 'exit 0'
must fail "go-idiom: vet killed" "vet-findings -1" idiom 'exit 0' 'echo "go: signal: killed" >&2; exit 1'

# ---- js-hosts: a Bun row absent from both sides was "equal, 0 rows"
bun() { # ROWS
  local d; eval "$(body "$L/js-hosts" js_hosts_bun_verdict)"; eval "$(body "$L/js-hosts" js_hosts_children)"
  for d in j c; do mkdir -p "$t/$d/work"; echo 0 > "$t/$d/status"; printf "$1" > "$t/$d/work/rows.tsv"; : > "$t/$d/work/controls.tsv"; echo u > "$t/$d/trace.log"; : > "$t/$d/spawned"; echo 'process 1 0' > "$t/$d/core.log"; done
  printf '1\t0\t0\t\n' > "$t/c/counts"; js_hosts_bun_verdict "$t/j" "$t/c" app > "$t/v"; cat "$t/v"; grep -q ^equal "$t/v"
}
must pass "js-hosts: the row on both sides" "" bun 'app\tok\n'
must fail "js-hosts: the row on neither side" "nothing compared" bun 'other\tok\n'

# ---- jvm-eval: a known fixture whose run died; the JVM's answers missing
jvm() { # PART OUTPUT: the verb's case arm run with the tool stubbed
  local root=$t/jv only ctls=0; mkdir -p "$root/test/core/kernel/jvm_eval"; printf '{nests {:class :host :why "x"}}\n' > "$root/test/core/kernel/jvm_eval/b2j-known.edn"
  only=("$1" nests); out=$2; quiet() { cat; }; arbace_tool() { [ -z "$out" ] || printf '%s\n' "$out"; }
  eval "$(awk -v p="  $1)" '$0 == "case ${only[0]:-} in" { print; on = 1; next } on && $0 == p { arm = 1 } arm { print } arm && (/^    \[ \$bad = 0 \]; exit/ || /^    fi$/) { print "esac"; exit }' "$L/jvm-eval")"
}
must pass "jvm-eval b2j-fixtures: a known difference" "" jvm b2j-fixtures 'fixture nests: differs x'
must fail "jvm-eval b2j-fixtures: a known fixture with no result" "no result" jvm b2j-fixtures ''
must fail "jvm-eval jar-calls: no answers of the JVM's" "nothing judged" jvm jar-calls '1 x'

# ---- llvm-rust: a batch that died part-way, and no program at all
rustj() { # LIST ROWS
  local w=$t/lr linked= rtlib= batch=9 n rc=0; rm -rf "$w"; mkdir -p "$w/p/1"; printf "$1" > "$w/list.tsv"; n=$(wc -l < "$w/list.tsv"); rows=$2; root=$t/lrroot; mkdir -p "$root/bin/lib"
  echo 'arbace_tool() { printf "$rows" > "$w/p/1/rust.tsv"; echo "fatal error: out of memory" >&2; return 2; }' > "$root/bin/lib/tools.bash"
  eval "$(body "$L/llvm-rust" judge1)"; judge1 1; cp "$w/p/1/rust.tsv" "$w/rust.tsv"
  eval "$(sed -n '/^echo "core.kernel llvm-rust: \$w\/rust.tsv"$/,$p' "$L/llvm-rust")"; rc=$?; cat "$w/rust.tsv"; return $rc
}
ok1='pass\t-\tpass\t-\tpass\t-\t1\t1\n'
must pass "llvm-rust: every program its row" "" rustj 'a\tx\n' "a\tok\t$ok1"
must fail "llvm-rust: a batch that died part-way" "died" rustj 'a\tx\nb\tx\n' "a\tok\t$ok1"
must fail "llvm-rust: no program" "0 rows of 0" rustj '' ''

# ---- wasm: the twin's files of an earlier script; a route that refused every row; no function entered; no unit compiled
twin() {
  local w=$t/tw; root=$t/twroot; rm -rf "$w"; mkdir -p "$w" "$root/.tmp/wai"; printf 'testsuite/a\tp\t%s/mods/a\ntestsuite/b\tp\t%s/mods/b\n' "$t" "$t" > "$w/plans.list"; : > "$w/units.list"
  # both drivers write a's rows and die silently on b
  printf '#!/bin/bash\ngrep -q testsuite/a "$2" || exit 3\nprintf "[\\"testsuite/a#1\\" :pass \\"\\"]\\n" > "$3"\n' > "$root/.tmp/wai/wai"; chmod +x "$root/.tmp/wai/wai"
  eval "$(body "$L/wasm-run" wasm_twin)"; wasm_twin "$w" "$root/.tmp/wai/wai"
  cat "$w/rows.core" "$w/rows.wai"; [ "$(grep -c 'testsuite/a#1' "$w/rows.core")" = 1 ] && [ "$(grep -c 'testsuite/a#1' "$w/rows.wai")" = 1 ] || { echo "a's rows given for b"; return 1; }
}
must pass "wasm_twin: a script's rows its own" "" twin
wdj() { # FLAT-ROWS
  local w=$t/wd; root=$t; rm -rf "$w"; mkdir -p "$w/s" "$w/eval" "$w/flat/eval"; printf '(module)\n(assert_return)\n' > "$w/a.wast"; printf 'testsuite/a\t%s\n' "$w/a.wast" > "$w/s/scripts.list"
  printf '["testsuite/a#1" :pass ""]\n["testsuite/a#2" :pass ""]\n' | tee "$w/eval/rows.wai" > "$w/eval/rows.core"; printf "$1" > "$w/flat/eval/rows.edn"; echo 0 > "$w/flat.rc"
  eval "$(body "$L/wasm-diff" wd_commands)"; eval "$(body "$L/wasm-diff" wd_judge)"; WD_FLAT_NATIVE= wd_judge "$w" eval,flat; cat "$w/faults.tsv"; [ ! -s "$w/faults.tsv" ]
}
must pass "wasm-diff: a row refused by name" "" wdj '["testsuite/a#1" :pass ""]\n["testsuite/a#2" :refused "gc: x"]\n'
must fail "wasm-diff: a route that refused every row" "judged nothing" wdj '["testsuite/a#1" :refused "gc: x"]\n["testsuite/a#2" :refused "gc: x"]\n'
entered() { # REPORT: wasm-flat's own judge of its native reports (native-floor's nf_count and nf_allow)
  local w=$t/wf rc=0 fl fv; rm -rf "$w"; mkdir -p "$w/native"; printf "$1" > "$w/native/a.report"
  local root=$here; eval "$(sed -n '/^    \. "\$root\/bin\/lib\/core\/native-floor"/,/no floor}"; rc=1; fi$/p' "$L/wasm-flat")"; return $rc
}
must pass "wasm-flat --native: a function entered" "held" entered '1\tf\tnative\t10 words, 1 exits; 3 entries, 2 steps (core.call 2); 0 yields; 0 nested\n'
must fail "wasm-flat --native: none entered" "no function entered" entered '1\tf\tnative\t10 words, 1 exits; 0 entries, 0 steps (); 0 yields; 0 nested\n'
must fail "wasm-flat --native: a kind left that no record allows" "a kind not recorded: num.int" entered '1\tf\tnative\t10 words, 1 exits; 3 entries, 2 steps (num.int 2); 0 yields; 0 nested\n'
must fail "wasm-flat --native: a function the loader refused" "not native: refused-load 1" entered '1\tf\tnative\t10 words, 1 exits; 3 entries, 0 steps (); 0 yields; 0 nested\n2\tg\trefused-load\tx\n'
mw() { # UNIT-VERDICT [VERDICT-OF-A-SECOND-UNIT]
  local out=$t/mw root=$t; rm -rf "$out"; mkdir -p "$out/run/src"; printf 'u\t1\t%s\n' "$1" > "$out/run/src/u.unit"; echo 0 > "$out/run/bad"
  # (mw_left reads the modules' names by the two lists: native-refused-count-1224)
  printf 'u\t1\tu.core\n' > "$out/run/emit.list"; printf 'x/a.wasm\tu.core\n' > "$out/run/units.list"
  [ -z "${2:-}" ] || { printf 'v\t1\t%s\n' "$2" > "$out/run/src/v.unit"; printf 'v\t1\tv.core\n' >> "$out/run/emit.list"; printf 'x/b.wasm\tv.core\n' >> "$out/run/units.list"; }
  eval "$(body "$L/managed-wasm" mw_left)"; eval "$(body "$L/managed-wasm" mw_left_none)"
  mw_run() { :; }; set -- run
  eval "case run in $(sed -n '/^  run) only=/,/;;$/p' "$L/managed-wasm") esac"
}
must pass "managed-wasm run: a unit compiled" "" mw ok
must fail "managed-wasm run: every unit refused" "no unit compiled" mw 'managedc: x'
must pass "managed-wasm run: two units compiled" "" mw ok ok
must fail "managed-wasm run: one of two units refused" "a unit left to the evaluator: b.wasm: managedc: x" mw ok 'managedc: x'

# ---- core-kernel: an empty units run, no unit native
ck=$src/bin/core-kernel
units() { # UNITS: a list of two programs with UNITS' rows
  local fw=$t/fc; mkdir -p "$fw"; printf 'a\nb\n' > "$fw/list.tsv"; printf "$1" > "$fw/units.tsv"; eval "$(body "$ck" flat_units_whole)"; flat_units_whole "$fw"
}
must pass "flat units: each program its unit" "" units 'a\tok\nb\tok\n'
must fail "flat units: the units' run left nothing" "0 units' rows for 2" units ''
nat() { eval "$(body "$ck" units_native)"; printf "$1" > "$t/native.tsv"; eval "$(grep '^  awk .*"\$nw/native.tsv"\( && units_native.*\)\?$' "$ck" | tail -1 | sed "s#\$nw#$t#g")"; }
must pass "native: a unit native" "" nat 'a\tequal\t0\t0\t3\t0\t1\t1\t\n'
must fail "native: no program run" "no program run" nat ''
must fail "native: every unit refused by the emitter" "beside itself" nat 'a\tequal\t0\t0\t0\t3\t1\t1\t\n'

# ---- cgo and c2r: a program listed with no row; c2r's layout judge silent; go vet not run
rowsw() { eval "$(body "$L/corpus-driver" rows_whole)"; printf 'a\nb\n' > "$t/l"; printf "$1" > "$t/rw"; rows_whole x "$t/l" "$t/rw"; }
must pass "rows_whole: each its row" "" rowsw 'b\t1\na\t1\n'
must fail "rows_whole: a program lost" "1 of 2 programs listed have no row: b" rowsw 'a\t1\n'
must fail "rows_whole: no row at all" "2 of 2" rowsw ''
bar() { # SCRIPT FROM ROW: SCRIPT's bar, the lines from FROM to rows_whole's (or the last of its awk), over ROW
  local cw=$t/bar rc=0 controls=; mkdir -p "$cw"; printf "$3" > "$cw/rows.tsv"; printf 'x\nlost\n' > "$cw/all.txt"; eval "$(body "$L/corpus-driver" rows_whole)"
  eval "$(sed -n "/$2/,\$p" "$L/$1" | sed '/|| rc=1$/q')"; return $rc
}
c2='x\tS=1\tu\tr\tdet=same\trt=same\trun='
must pass "c2r-sample's bar: run and layout judged" "" bar c2r '^  awk .*\$9 == "ok" \&\& (\$5' "${c2}equal\tcensus\tok\td\trt\t1s\tlayout=ok\n"
must fail "c2r-sample's bar: no layout row" "no row of the layout judge" bar c2r '^  awk .*\$9 == "ok" \&\& (\$5' "${c2}equal\tcensus\tok\td\trt\t1s\tlayout=-\n"
must fail "c2r-sample's bar: no verdict of the run" "no verdict of its run" bar c2r '^  awk .*\$9 == "ok" \&\& (\$5' "${c2}n/a\tcensus\tok\td\trt\t1s\tlayout=ok\n"
cg() { printf 'x\t1/1\tgofmt=0\tvet=%s\tgoi=0\trun=equal (status 0)\t1s\tok\td\t1\tc\tunreach=0\town=0/0\tplain=0\tmachine=-\n' "$1"; }
must pass "cgo-sample's bar: vet ran" "" bar cgo "^  awk .*run=(differs|no-build)" "$(cg 0/3)\n"
must fail "cgo-sample's bar: vet did not run" "go vet did not run" bar cgo "^  awk .*run=(differs|no-build)" "$(cg -1/3)\n"
for s in cgo c2r; do n=$((n + 1)); if grep -q "^  rows_whole \"core.kernel $s-sample\" \"\$cw/all.txt\" \"\$cw/rows.tsv\" || rc=1" "$L/$s"; then echo "ok   $s-sample: its list held to its rows"; else fail=1; echo "FAIL $s-sample: its list not held to its rows"; fi; done

# cgo's two runs (cgo_same, judges-named-3-1223): the same run of the program is equal, its own fault included; two equal crashes are not
cgos() { eval "$(grep '^cgo_same()' "$L/cgo")"; eval "$(body "$L/cgo" cgo_crashed)"; cgo_same "$1" "$2" || { echo "not the same"; return 1; }; }
must pass "cgo_same: one output" "" cgos $'0\tab\t3\t' $'0\tab\t3\t'
must pass "cgo_same: one fault of the program's" "" cgos $'139\tab\t3\tciaot: fault: segmentation fault in f' $'139\tab\t3\tcirun: fault: segmentation fault in g'
must fail "cgo_same: two runs killed" "not the same" cgos $'killed\tab\t0\t' $'killed\tab\t0\t'
must fail "cgo_same: two runs out of their budget" "not the same" cgos $'timeout\tab\t0\t' $'timeout\tab\t0\t'
must fail "cgo_same: two equal panics" "not the same" cgos $'2\tab\t0\tpanic: x' $'2\tab\t0\tpanic: x'
must fail "cgo_same: the runner's internal error twice" "not the same" cgos $'70\tab\t0\tciaot: internal: x' $'70\tab\t0\tcirun: internal: x'

# ---- c2r-refs: no mutant raised
muts() { root=$t work=$t/cr; eval "$(body "$L/c2r-refs" c2r_refs_mutants)"; arbace_tool() { : > "$work/c2r-refs/mutants/mutants.tsv"; }; c2r_refs_mutants; }
must fail "c2r-refs --mutants: none raised" "no mutant raised" muts

# ---- c-diff: a file the generator failed on or gcc's builds never agree on; mlir-flat diff: a file mliri's prepare dropped;
# c2r-objects: a host nm that names nothing
cdiff() { # FILE-WITH-AN-ANSWER...: of the two asked for, a and b; CD_LOST programs dropped as the generator's
  local root=$here cw=$t/cd none= lost=0 i; rm -rf "$cw"; mkdir -p "$cw/want" "$cw/log" "$cw/c"; printf 'a\nb\n' > "$cw/ids"; : > "$cw/differs.tsv"; seq "${CD_LOST:-0}" > "$cw/dropped.tsv"; echo a > "$cw/list.tsv"; progs() { echo 9; }
  for i in "$@"; do echo 1 > "$cw/want/$i.out"; done; say() { echo "$*"; }
  eval "$(sed -n '/^sed .*dropped\.tsv"$/,/^\[ -s "\$cw\/list.tsv" \]/p' "$L/c-diff")"; eval "$(tail -1 "$L/c-diff")"
}
env_cdiff() { local CD_LOST=$1; shift; cdiff "$@"; }
must pass "c-diff: gcc's answer of each file" "" cdiff a b
must fail "c-diff: a file with no answer of gcc's" "FAIL reference b" cdiff a
must pass "c-diff: one program in ten dropped as the generator's" "" env_cdiff 1 a b
must fail "c-diff: two in eleven dropped as the generator's" "FAIL c-diff" env_cdiff 2 a b
mdiff() { # FILES-GENERATED FILES-RUN: mlir-flat diff's text after its stubs
  local d=$t/md work=$t root=$t fam=x seed=1 n=1 st=0 t0=0 f rc; rm -rf "$d"; mkdir -p "$d/gen" "$d/mliri"; for f in $1; do : > "$d/gen/$f.mlir"; done; for f in $2; do echo "$f"; done | tee "$d/mliri/runs.tsv" > "$d/list"
  diff_floor() { :; }   # (the floor its own rows: mfloor below)
  eval "$(awk '/^    done < "\$d\/mliri\/runs.tsv"$/ { on = 1; next } on { if (/MLIR_FLAT_WORK=/) print "    echo \"   ok  \" > \"$d/flat.log\""; else print } on && /^    exit \$st/ { exit }' "$L/mlir-flat" | sed 's/ ;;$//')"
}
must pass "mlir-flat diff: each file run by mliri" "" mdiff "a b" "a b"
must fail "mlir-flat diff: a file mliri's prepare dropped" "2 files generated, 1 run" mdiff "a b" "a"
must fail "mlir-flat diff: no file" "0 files generated" mdiff "" ""
mfloor() { # REPORTS: mlir-flat diff's floor over a run of those native reports (arm64-random-1224)
  local d=$t/mf root=$here exe=false; rm -rf "$d"; mkdir -p "$d/flat/run/runs"; [ -z "$1" ] || printf "%b" "$1" > "$d/flat/run/runs/a.report"
  . "$here/bin/lib/core/native-floor"; eval "$(body "$L/mlir-flat" diff_floor)"; diff_floor "$d" x
}
must fail "mlir-flat diff: a run with no native report" "floor: no report of any native run" mfloor ""
must fail "mlir-flat diff: a family with no record" "no record for \"random mlir-flat diff x\"" mfloor "1\tmain\tnative\t9 words, 1 exits; 1 entries, 1 steps (core.call 1); 0 yields; 0 nested\n"
objs() { # NM: the symbols' comparison with nm a stub printing NM (both places that make it, one after the other; the join before it a stub)
  local o=$t w= links=(); nmout=$1; ld() { :; }; nm() { printf "$nmout"; return "${nmst:-0}"; }; eval "$(body "$L/c2r-objects" c2r_globals_told)"; eval "$(grep '^c2r_made()' "$L/c2r-objects")"; eval "$(grep '^c2r_object_globals()' "$L/c2r-objects")"; eval "$(grep '^c2r_weak_bodies()' "$L/c2r-objects")"
  eval "cmpr() { $(sed -n '/^  ld -r -o "\$o\/unit.o"/,/the symbols differ/p' "$L/c2r-objects"); return 0; }"; cmpr
}
must pass "c2r-objects: the same symbols" "" objs '0 T f\n'
must fail "c2r-objects: nm names what the comparison leaves out alone" "nothing compared" objs '0 T c2r_f\n'
must pass "c2r-objects: a unit with no global of its own (SPEC 15.60)" "" objs ''
unread() { local nmst=1; objs ''; }
must fail "c2r-objects: nm does not read the object" "nm does not read" unread

# ---- repr-asm print-oracle without llvm-mc; net-check with both clients dead
poracle() { # MC [B-LINE KNOWN]: a.s printed as llvm-mc prints it; with B-LINE b.s too, printed B-LINE; KNOWN the known list's rows
  local root=$t/po lists=$t/po objns=x arch=amd64 bl=${2:-} kn=${3:-}; rm -rf "$root"; mkdir -p "$root/test/asm"; make_list() { :; }
  printf "$kn" > "$root/test/asm/print-oracle-known.tsv"
  arbace_tool() { printf 'x86_64\t%s\n' "$t/po/a.s" > "$5/a.run"; printf '\tnop\n' > "$5/a.txt"
    [ -z "$bl" ] || { printf 'x86_64\t%s\n' "$t/po/b.s" > "$5/b.run"; printf "$bl\\n" > "$5/b.txt"; }; }
  eval "$(grep '^print_oracle_judged()' "$src/bin/repr-asm")"; eval "$(body "$src/bin/repr-asm" print_oracle_known)"; set -- print-oracle "" "$1"
  export REPR_ASM_MC=$3; eval "case print-oracle in $(sed -n '/^  print-oracle)$/,/;;$/p' "$src/bin/repr-asm") esac"
}
printf '#!/bin/bash\nprintf "\\tnop\\n"\n' > "$t/mc"; chmod +x "$t/mc"
must pass "repr-asm print-oracle: llvm-mc's line ours" "" poracle "$t/mc"
must fail "repr-asm print-oracle: no llvm-mc" "nothing compared" poracle "$t/no-mc"
# (judges-named-3-1223) the lines that are not llvm-mc's: each file's count held to test/asm/print-oracle-known.tsv
must fail "repr-asm print-oracle: a line not llvm-mc's, beside a file equal" "no row of the known list" poracle "$t/mc" '\tnopw'
must pass "repr-asm print-oracle: a line not llvm-mc's, known" "" poracle "$t/mc" '\tnopw' 'mc-x86\tb\t1\twhy\n'
must fail "repr-asm print-oracle: another count than the known" "2 known" poracle "$t/mc" '\tnopw' 'mc-x86\tb\t2\twhy\n'
must fail "repr-asm print-oracle: a known row of a file now equal" "a stale row" poracle "$t/mc" '' 'mc-x86\tb\t1\twhy\n'
# (ad027's review) the known list's rows of another corpus are not this run's: never stale here
must pass "repr-asm print-oracle: a known row of another corpus" "" poracle "$t/mc" '' 'mc-x86-other\tb\t1\twhy\n'
netr() { local status=0; eval "$(body "$src/bin/net-check" result)"; printf "$1" > "$t/n1"; printf "$1" > "$t/n2"; result x "$t/n1" "$t/n2"; return $status; }
must pass "net-check: two equal sessions" "" netr 'hi\n'
must fail "net-check: two empty sessions" "nothing compared" netr ''

# ---- native-sample's controls (nat_control, bin/core-kernel): flatrun a stub that runs EXPR, the native run's when --native is given:
# a control is caught by its own fault's status, line or words, never by a refusal, a time limit or a missing image
printf '#!/bin/bash\ncase " $* " in *" --native "*) eval "$NATIVE" ;; *) eval "$EVAL" ;; esac\n' > "$t/flatrun"; chmod +x "$t/flatrun"; echo img > "$t/x.img"
natc() { # SPEC EVAL NATIVE [IMG]
  local n=0 bad=0 flat_exe=$t/flatrun; export EVAL=$2 NATIVE=$3
  . "$src/bin/lib/budget-run.bash"; eval "$(body "$src/bin/core-kernel" nat_control; body "$src/bin/core-kernel" nat_reject | sed 's/ 60 "/ 1 "/')"
  nat_control x "${4:-$t/x.img}" c.core - "$1"; [ $bad = 0 ]
}
nref='echo "flatrun: internal: native: an image of an earlier format" >&2; exit 70' nseg='echo "flatrun: fault: segmentation fault at 0x0 in f" >&2; exit 139'
must pass "native control: the status of its fault" "" natc status:2 'exit 1' 'exit 2'
must pass "native control: its line changed" "" natc line:sum 'echo sum 1; exit 3' 'echo sum 2; exit 3'
must pass "native control: a load past the end the evaluator faults on" "" natc line:a "$nseg" 'echo a 0; exit 3'
must pass "native control: its fault's words" "" natc 'line:sum//fault:segmentation fault at .* in f' 'echo sum 1' "$nseg"
must fail "native control: the evaluator's run" "is the evaluator's" natc line:sum 'echo sum 1; exit 3' 'echo sum 1; exit 3'
must fail "native control: another status than its fault's" "not the status 2" natc status:2 'exit 1' 'exit 3'
must fail "native control: another line changed" "its line sum is the evaluator's" natc line:sum 'echo sum 1; echo m 1' 'echo sum 1; echo m 2'
must fail "native control: a refused image" "did not end by itself" natc line:sum 'echo sum 1' "$nref"
must fail "native control: a refused image, a fault wanted" "no fault of its own" natc 'fault:segmentation fault' 'echo sum 1' "$nref"
must fail "native control: a time limit" "took the time limit" natc line:sum 'echo sum 1' 'echo sum 2; sleep 5'
must fail "native control: a missing image" "no image" natc line:sum 'echo sum 1' 'echo sum 2' "$t/none.img"
must fail "native control: the evaluator refused" "the evaluator's own run" natc line:sum "$nref" 'echo sum 2'
must fail "native control: the evaluator's own fault" "its fault is the evaluator's" natc 'fault:segmentation fault' "$nseg" "$nseg"

# ---- llvm-native's controls (bin/lib/core/llvm-native-controls' control): flatrun a stub that runs $NATIVE; a control is caught by a
# run that ended by itself, never by a time limit, a driver that did not start, a refused image, a missing image or no reference
lnc() { # NATIVE [IMG] [NO-EVAL]
  local lw=$t/lnc rc=0 flat_exe=$t/flatrun; rm -rf "$lw"; mkdir -p "$lw/controls" "$lw/nodes" "$lw/eval/out"; export NATIVE=$1
  [ -n "${3:-}" ] || echo 1 > "$lw/eval/out/c.out"
  eval "$(awk '/^  control\(\) \{$/ { on = 1 } on { print } on && /^  \}$/ { exit }' "$L/llvm-native-controls")"
  control x c "${2:-$t/x.img}"; return $rc
}
must pass "llvm-native control: another output" "" lnc 'echo 2'
must pass "llvm-native control: a fault's status" "" lnc 'exit 139'
must pass "llvm-native control: a software fault, as ci reports it" "" lnc 'echo "flatrun: fault: SIGSEGV at 0x10" >&2; exit 139'
must fail "llvm-native control: a panic of flatrun's" "flatrun crashed" lnc 'echo "panic: runtime error: index out of range" >&2; exit 2'
must fail "llvm-native control: flatrun out of memory" "flatrun crashed" lnc 'echo "fatal error: out of memory" >&2; exit 2'
must fail "llvm-native control: a kill" "flatrun crashed" lnc 'exit 137'
# (ad027's second review) a machine fault is no catch, wherever its pc: Go's runtime reports one in the image as one in flatrun
must fail "llvm-native control: SIGILL" "flatrun crashed" lnc 'echo "SIGILL: illegal instruction" >&2; echo "PC=0x4000a0 m=0 sigcode=2" >&2; exit 2'
must fail "llvm-native control: a SIGSEGV, fatal error: fault" "flatrun crashed" lnc 'printf "unexpected fault address 0x7f0000001000\nfatal error: fault\n[signal SIGSEGV: segmentation violation code=0x1 addr=0x7f0000001000 pc=0x7f0000000010]\n" >&2; exit 2'
must fail "llvm-native control: SIGTRAP" "flatrun crashed" lnc 'echo "SIGTRAP: trace trap" >&2; exit 2'
must fail "llvm-native control: the evaluator's output" "not caught" lnc 'echo 1'
must fail "llvm-native control: a time limit" "did not end by itself" lnc 'exit 124'
must fail "llvm-native control: a driver that did not start" "did not end by itself" lnc 'exit 127'
must fail "llvm-native control: an image refused" "did not end by itself" lnc 'echo "flatrun: internal: native: x" >&2; exit 70'
must fail "llvm-native control: a missing image" "no image" lnc 'echo 2' "$t/none.img"
must fail "llvm-native control: no output of the evaluator's" "no output of the evaluator" lnc 'echo 2' "$t/x.img" 1

# flat-diff's plants (fd_plant_ok, judges-named-3-1223): a native plant's function the loader's check refused is a catch, as an output;
# a timeout still none
fdp() { mkdir -p "$t/fdp"; printf "$1" > "$t/fdp/faults.tsv"; eval "$(body "$L/flat-diff" fd_plant_ok)"; fd_plant_ok "$t/fdp" native-loop+p || { echo "not caught"; return 1; }; }
must pass "flat-diff plant: an output" "" fdp 'native-loop+p\tx-1\toutput differs from ci'"'"'s (8 bytes) \n'
must pass "flat-diff plant: refused by the loader's check" "" fdp 'native-loop+p\tx-1\trefused by the loader'"'"'s check: f: register: x27 is read by word 74\n'
must fail "flat-diff plant: a timeout" "not caught" fdp 'native-loop+p\tx-1\tstatus timeout, ci'"'"'s 0 \n'
must fail "flat-diff plant: refused by the emitter" "not caught" fdp 'native-loop+p\tx-1\tthrew: refused\n'
# the loader's other refusals are no catch of a register's plant (a29f's review): decode, poll, a check not linked
must fail "flat-diff plant: refused by the loader's decoder" "not caught" fdp 'native-loop+p\tx-1\trefused by the loader'"'"'s check: f: decode: word 3\n'
must fail "flat-diff plant: refused by the loader's poll check" "not caught" fdp 'native-loop+p\tx-1\trefused by the loader'"'"'s check: f: poll: word 3\n'
must fail "flat-diff plant: no check of native images linked" "not caught" fdp 'native-loop+p\tx-1\trefused by the loader'"'"'s check: f: no check of native images is linked\n'

# flat-diff's judge of a native plant's loader refusal (fd_judge, ad027's review): a catch only where the road without the plant does
# not refuse the same function; the road without the plant refusing its image is a fault of that road
fdl() { # CLEAN-REPORT-LINE ROAD
  local w=$t/fdl; rm -rf "$w"; mkdir -p "$w/g" "$w/native-loop+p" "$w/native-loop"
  printf 'x-1\tregs\t1\t0\n' > "$w/g/list.tsv"; printf 'x-1\tregs\t1\t0\n' > "$w/raised.tsv"
  printf 'ci\tx-1\t0\taa\t8\t\t0000000000000001\n' > "$w/ci.tsv"
  for r in native-loop native-loop+p; do printf '%s\tx-1\t0\taa\t8\t\n' "$r" > "$w/$r.tsv"; printf 'x-1\tok\n' > "$w/$r/emit.tsv"; done
  printf '4\tf\trefused-load\tregister: x27 is read by word 74\n' > "$w/native-loop+p/x-1.report"
  printf "$1" > "$w/native-loop/x-1.report"
  eval "$(body "$L/flat-diff" fd_judge)"; eval "$(body "$L/flat-diff" fd_plant_ok)"
  ! grep -q '^fd_loader() {' "$L/flat-diff" || eval "$(body "$L/flat-diff" fd_loader)"
  fd_judge "$w" "$2"
  case $2 in
    *+*) fd_plant_ok "$w" "$2" || { echo "not caught: $(cut -f3 "$w/faults.tsv" | head -1)"; return 1; } ;;
    *) [ ! -s "$w/faults.tsv" ] || { echo "a fault: $(cut -f3 "$w/faults.tsv" | head -1)"; return 1; } ;;
  esac
}
must pass "flat-diff plant: refused by the loader, the road without it not" "" fdl '2\tf\tnative\t-\n' native-loop+p
must fail "flat-diff plant: refused by the loader as in the road without it" "also refused in native-loop" fdl '2\tf\trefused-load\tregister: x27 is read\n' native-loop+p
must fail "flat-diff road: its image refused by the loader" "the image refused by the loader" fdl '2\tf\trefused-load\tregister: x27 is read\n' native-loop

# ---- a list that comes out empty is no pass (checks-left-1224): bin/ci selfcheck-controls and call-types, over a planted
# tree's table and a stub of bin/ci
mkdir -p "$r/test/c/run" "$r/test/c/call-types"
printf '#!/bin/bash\nexit 1\n' > "$r/bin/ci"; chmod +x "$r/bin/ci"
printf '/* ci-run verdict: exit 0. */\nint x = 1;\n' > "$r/test/c/run/a.c"
printf 'a.c\tx = 1\tx = 2\n' > "$r/test/c/selfcheck-mutants.tsv"
sc() { "$r/bin/lib/ci/selfcheck-controls" "$@"; }
must pass "selfcheck-controls: a mutant that differs" "" sc a.c
must fail "selfcheck-controls: a path where the table has bare names" "no mutant judged" sc test/c/run/a.c
must fail "selfcheck-controls: a name of none beside one it has" "FAIL selfcheck-controls b.c" sc a.c b.c
printf '# no row\n' > "$r/test/c/selfcheck-mutants.tsv"
must fail "selfcheck-controls: a table of no mutant" "no mutant judged" sc
printf '# name\tstd\tfiles\n' > "$r/test/c/call-types/rows.tsv"
must fail "call-types: a table of no row" "no row in" "$r/bin/lib/ci/call-types"

# rust-front's *-check verbs by name (rf_named)
rfn() { eval "$(body "$src/bin/rust-front" rf_named)"; mkdir -p "$t/rfn" && : > "$t/rfn/a.tc.edn"; rf_named typeck-check "$t/rfn" .tc.edn "$@"; }
must pass "rust-front: a program its directory holds" "" rfn a
must fail "rust-front: a name its directory does not hold" "FAIL typeck-check b:" rfn a b
must fail "rust-front: no program" "nothing to judge" rfn

echo "judge-audit-test: $n checks, $([ $fail = 0 ] && echo "all ok" || echo FAILED)"
exit $fail
