#!/bin/bash
# test/java/judge-test.bash [ROOT [JAVA-CHECK]]: the judges census's P4 (doc/JUDGES-CENSUS.md, 2026-12-21): bin/java-check's
# judge of stdout where the JDK's two runs disagreed even with identity hash codes masked (the plan's DET and DET-MASKED 0),
# by the digest with the varying parts masked too (mask_vary; the plan's vary line, a control line's ninth column).
# Part A runs copies of JAVA-CHECK's functions (default ROOT/bin/java-check; extracted by sed as timeouts-test.bash does,
# not retyped) on planted stdouts and plan lines, no JVM, no jtreg, no Arbace executable: a difference in a masked part
# passes, one in an unmasked part (a word, a dropped line, an empty stdout) differs, an older plan line (no vary line,
# eight columns) judges its status alone as before, a DET or DET-MASKED line ignores the vary digest; then two mutants of
# mask_vary (masking nothing, masking everything) must each be caught. Part B (with ARBACE_HOST_EXE, the tools' host:
# stage 0) runs java.check's gather over a fabricated record (the files --record-ref writes) and its plan over the
# reference gather wrote: the vary line and the control's ninth column written where the runs agreed only under the mask,
# none where they disagreed under it or where the record has no vary digest (a record made before P4); then run_actions
# judges the plan gather and plan made. Run against the base's bin/java-check (JAVA-CHECK) the unmasked difference
# passes, as it did before P4. PASS/FAIL, exit 0/1. The gate runs it from bin/gate-tests, through its registration
# test/gate/java-judge-test.bash, as test/gate/java-timeouts-test.bash registers timeouts-test.bash.
set -u
R=${1:-$(cd "$(dirname "$0")/../.." && pwd)}
JC=${2:-$R/bin/java-check}
TMPDIR=${TMPDIR:-$R/.tmp/tmp}; mkdir -p "$TMPDIR"
T=$(mktemp -d "$TMPDIR/java-judge-test.XXXXXX") || exit 2
[ -n "${KEEP:-}" ] || trap 'rm -rf "$T"' EXIT
fails=0 n=0
ok() { n=$((n + 1)); echo "ok   $1"; }
bad() { n=$((n + 1)); echo "FAIL $1"; fails=$((fails + 1)); }
check() { if [ "$2" = "$3" ]; then ok "$1: ${2:-pass}"; else bad "$1: got '${2:-pass}', want '${3:-pass}'"; fi; }
# caught NAME GOT WANT: a mutant caught, its verdict GOT on a planted case not the verdict WANT of the code under test
caught() { if [ "$2" != "$3" ]; then ok "$1: $2 (the code under test: $3)"; else bad "$1: not caught, $2 as the code under test"; fi; }
# the result's kind (pass when judge printed nothing)
kind() { local r; r=$(cat); [ -z "$r" ] && echo pass || printf '%s\n' "${r%%	*}"; }

ext() { # FILE NAMES...: the functions as FILE defines them
  local f=$1 g; shift
  for g in "$@"; do sed -n "/^$g() {.*}\$/p; /^$g() {\$/,/^}\$/p" "$f"; done
}
{ ext "$R/bin/lib/limit.bash" attempt_limits timeout_kind note_attempt program_tmo
  ext "$JC" first_line root_cause mask_hashes mask_vary run_dirs mask_dirs judge test_limit plan_bad run_actions; } > "$T/fns.bash"
. "$T/fns.bash"
declare -F mask_vary > /dev/null || mask_vary() { cat; } # a java-check before P4: no such mask (its judge never calls it)
d16() { sha256sum | cut -c1-16; }

# the JDK's stdout (hotspot's vector tests print their timings, TestIntVect.java:498-506 at the pin; printf pads them) and
# what mask_vary must make of it: its digest is the record's, written here from the masked text, not by the mask under test
jdk=$'Testing Integer vectors\nWarmup\nTime\ntest_sum: 123\ntest_addc:     4567 ms\nlocal port: 40213\nPASSED\n'
want=$'Testing Integer vectors\nWarmup\nTime\ntest_sum: #\ntest_addc: # ms\nlocal port: #\nPASSED\n'
vd=$(printf '%s' "$want" | d16)
w=$T/w tmp=$T/tmp work=$T/work root=$T/root jdktest=$T/jdk timeout=20
mkdir -p "$w" "$tmp" "$work" "$root/test/java"; : > "$work/empty"; : > "$root/test/java/timeouts.txt"
judge1() { # NAME STDOUT [VARY] [PLAN COLUMNS 2-7]: judge's verdict on STDOUT against x
  printf '%s' "$2" > "$T/out"; : > "$T/err"
  judge 0 "$T/out" "$T/err" ${3+"$3"} | kind
}

# --- Part A: judge on planted lines -------------------------------------------------------------------------------------
check "the mask: the JDK's stdout masked as the record's" "$(printf '%s' "$jdk" | mask_hashes | mask_vary | d16)" "$vd"
x=(run 0 0 - - 0 - 0 Main)
check "vary: numbers and padding differ (a masked part)" "$(judge1 a $'Testing Integer vectors\nWarmup\nTime\ntest_sum: 98765\ntest_addc: 12 ms\nlocal port: 5\nPASSED\n' "$vd")" pass
check "vary: a word differs (FAILED for PASSED)" "$(judge1 b $'Testing Integer vectors\nWarmup\nTime\ntest_sum: 98765\ntest_addc: 12 ms\nlocal port: 5\nFAILED\n' "$vd")" differ
check "vary: the last line dropped" "$(judge1 c $'Testing Integer vectors\nWarmup\nTime\ntest_sum: 98765\ntest_addc: 12 ms\nlocal port: 5\n' "$vd")" differ
check "vary: stdout empty" "$(judge1 d '' "$vd")" differ
check "vary: the run's directories masked first (W, as the record's)" "$(judge1 e "dir: $w"$'\nPASSED\n' "$(printf 'dir: W\nPASSED\n' | d16)")" pass
x=(run 0 1 - - 0 - 0 Main)
check "vary: the status differs" "$(judge1 f "$jdk" "$vd")" fail
x=(run 0 0 - - 0 - 0 Main)
check "older line (no vary): a word differs, the status alone as before" "$(judge1 g 'FAILED' )" pass
check "vary -: a word differs, the status alone as before" "$(judge1 h 'FAILED' -)" pass
x=(run 0 0 "$(printf '%s' "$jdk" | d16)" "${#jdk}" 1 - 0 Main)
check "DET 1: the plain digest judges, the vary digest ignored" "$(judge1 i $'Testing Integer vectors\nWarmup\nTime\ntest_sum: 98765\ntest_addc:     4567 ms\nlocal port: 40213\nPASSED\n' "$vd")" differ
check "DET 1: the JDK's stdout passes" "$(judge1 j "$jdk" "$vd")" pass
x=(run 0 0 - - 0 "$(printf '%s' "${jdk/Warmup/Warmup@1a2b3c}" | mask_hashes | d16)" 1 Main)
check "DET-MASKED 1: the masked digest judges, the vary digest ignored" "$(judge1 k "${jdk/test_sum: 123/test_sum: 9}" "$vd")" differ
check "DET-MASKED 1: another hash passes" "$(judge1 l "${jdk/Warmup/Warmup@ffeedd}" "$vd")" pass

# run_actions over plans: the vary line read for its action, a control line's ninth column, older plans as before
limited() { cat "$T/arbace.out"; return 0; }
note_attempt() { :; }; cover_settle() { :; }; test_wall() { return 1; }; tool_test() { return 1; }; tool_listed() { return 1; }
mkplan() { # ID LINES...: a plan of run lines and others, its end line
  mkdir -p "$work/run/$1"; local id=$1; shift
  { printf 'test\tx/%s.java\ndir\tx\nroot\tjdk26u\nclasses\t0\nverdict\tstdout\n' "$id"; printf '%s\n' "$@"; echo end; } > "$work/run/$id/plan.tsv"
}
ra() { # ID STDOUT: run_actions' rows, the reasons cut
  printf '%s' "$2" > "$T/arbace.out"
  (id=$1 p=$work/run/$1 dir=$T; run_actions interp "$T/exe" files "$T/forms" 2>/dev/null) | cut -f1-3 | tr '\t' ' ' | paste -sd' '
}
good=$'Testing Integer vectors\nWarmup\nTime\ntest_sum: 1\ntest_addc: 2 ms\nlocal port: 3\nPASSED\n'
mkplan t1 $'run\t0\t0\t-\t-\t0\t-\t0\tMain' $'vary\t0\t'"$vd"
check "run_actions, vary line: a masked part differs" "$(ra t1 "$good")" "t1 interp pass"
check "run_actions, vary line: a word differs" "$(ra t1 "${good/PASSED/FAILED}")" "t1 interp differ"
mkplan t2 $'run\t0\t0\t-\t-\t0\t-\t0\tMain' $'run\t1\t0\t-\t-\t0\t-\t0\tMain' $'vary\t1\t'"$vd"
check "run_actions, vary line of action 1 only: action 0 by status" "$(ra t2 "$good")" "t2 interp pass"
check "run_actions, vary line of action 1 only: action 1 judged" "$(ra t2 "${good/PASSED/FAILED}")" "t2 interp differ"
mkplan t3 $'run\t0\t0\t-\t-\t0\t-\t0\tMain'
check "run_actions, an older plan (no vary line): as before" "$(ra t3 "${good/PASSED/FAILED}")" "t3 interp pass"
other=$(printf 'Another test\n#\n' | d16)
mkplan t4 $'run\t0\t0\t-\t-\t0\t-\t0\tMain' $'vary\t0\t'"$vd" $'control\tc1\t0\t-\t-\t0\t-\t0\t'"$other" $'control\tc2\t0\t-\t-\t0\t-\t0'
check "run_actions, controls: the ninth column judged (differ), an eight-column line as before (pass)" "$(ra t4 "$good")" "c1 interp differ c2 interp pass t4 interp pass"

# the mutants of mask_vary, each caught by a planted case (the record's digest made by the same mask, as --record-ref makes it)
x=(run 0 0 - - 0 - 0 Main)
m0=$(judge1 m0 "$good" "$vd"); m0b=$(judge1 m0b "${good/PASSED/FAILED}" "$vd")
mask_vary() { cat; }
caught "mutant: mask_vary masking nothing (a number differs)" "$(judge1 m1 "$good" "$(printf '%s' "$jdk" | mask_vary | d16)")" "$m0"
mask_vary() { sed 's/.*/#/'; }
caught "mutant: mask_vary masking every line (a word differs)" "$(judge1 m2 "${good/PASSED/FAILED}" "$(printf '%s' "$jdk" | mask_vary | d16)")" "$m0b"
unset -f mask_vary; . "$T/fns.bash"; declare -F mask_vary > /dev/null || mask_vary() { cat; }

# --- Part B: java.check's gather and plan (stage 0) ----------------------------------------------------------------------
if [ -z "${ARBACE_HOST_EXE:-}" ]; then
  echo "not judged: java-judge-part-B: no ARBACE_HOST_EXE (the tools' host)"
else
  B=$T/b; mkdir -p "$B/work/record" "$B/ref"
  h64() { printf '%s' "$1" | sha256sum | cut -c1-64; }
  rec() { # ID EXIT1 EXIT2 OUT1 OUT2 VARY1 VARY2 (VARY - for none: a record made before P4)
    local d=$B/work/record/$1
    mkdir -p "$d"
    printf 'key\tx/%s.java\ncorpus\tjdk\ncategory\tlang\nroot\tjdk26u\t/base\ndir\t/base/x\n' "$1" > "$d/plan.tsv"
    printf 'A.java\t%s/A.java\t1\n' "$1" > "$d/rename.tsv"; echo A.java > "$d/sources.txt"; echo 0 > "$d/javac.exit"
    h64 classes > "$d/classes.sha"; printf '0\t120\t%s.A\n' "$1" > "$d/runs.tsv"
    echo "$2" > "$d/run0.exit"; echo "$3" > "$d/run0.exit2"; echo 57 > "$d/run0.len"
    h64 "$4" > "$d/run0.out"; h64 "$5" > "$d/run0.out2"; h64 "$4" > "$d/run0.masked"; h64 "$5" > "$d/run0.masked2"
    [ "$6" = - ] || { h64 "$6" > "$d/run0.vary"; h64 "$7" > "$d/run0.vary2"; }
    echo "$1" >> "$B/work/record.list"
  }
  rec t00001 0 0 "test_sum: 1" "test_sum: 2" "test_sum: #" "test_sum: #"   # agreed only under the mask
  rec t00002 0 0 "x 1" "x 2" - -                                          # a record made before P4
  rec t00003 0 0 "a 1" "b 2" "a #" "b #"                                  # disagreed under the mask too
  rec t00004 0 0 "same" "same" "same" "same"                              # agreed plain
  : > "$B/work/scan.tsv"
  printf '[\n {:id "c00001" :subject "t00002" :reference "t00001" :levels [:interp]}\n {:id "c00002" :subject "t00001" :reference "t00003" :levels [:interp]}\n]\n' > "$B/ref/controls.edn"
  (cd "$R" && root=$R && . "$R/bin/lib/tools.bash" && arbace_tool -p "$R/test" -m java.check gather "$B/work" "$B/ref/ref.edn" "$B/none.edn" \
     && arbace_tool -p "$R/test" -m java.check plan "$B/ref/ref.edn" "$B/pw") > "$B/log" 2>&1
  st=$?
  check "gather and plan ran" "$st" 0
  [ "$st" = 0 ] || sed 's/^/     /' "$B/log" | tail -5
  ref1=$(grep -F '{:id "t00001"' "$B/ref/ref.edn")
  v1=$(h64 "test_sum: #" | cut -c1-16)
  check "gather: agreed only under the mask, :out-vary and :det-vary true" \
    "$(printf '%s' "$ref1" | grep -oE ':out "-" :out-len "-" :out-vary "[0-9a-f]+" :err "" :det false :det-vary true')" \
    ":out \"-\" :out-len \"-\" :out-vary \"$v1\" :err \"\" :det false :det-vary true"
  check "gather: a record before P4, no :out-vary (the line as before)" "$(grep -F '{:id "t00002"' "$B/ref/ref.edn" | grep -c 'vary')" 0
  check "gather: disagreed under the mask too, :out-vary \"-\" :det-vary false" \
    "$(grep -F '{:id "t00003"' "$B/ref/ref.edn" | grep -oE ':out-vary "-" :err "" :det false :det-vary false')" ':out-vary "-" :err "" :det false :det-vary false'
  check "gather: agreed plain, no :out-vary" "$(grep -F '{:id "t00004"' "$B/ref/ref.edn" | grep -c 'vary')" 0
  check "plan: the vary line where the runs agreed only under the mask" "$(grep -P '^vary\t' "$B/pw/run/t00001/plan.tsv")" "$(printf 'vary\t0\t%s' "$v1")"
  check "plan: no vary line elsewhere" "$(cat "$B/pw/run/t0000"[234]/plan.tsv | grep -cP '^vary\t')" 0
  check "plan: the control's ninth column, its reference's vary digest" "$(grep -P '^control\t' "$B/pw/run/t00002/plan.tsv" | cut -f9)" "$v1"
  check "plan: a control whose reference has none, eight columns" "$(grep -P '^control\t' "$B/pw/run/t00001/plan.tsv" | awk -F'\t' '{print NF}')" 8
  # the plan gather and plan made, judged: Arbace's stdout differing from the record's runs in a number, then in a word
  mkdir -p "$work/run/t00001"; cp "$B/pw/run/t00001/plan.tsv" "$work/run/t00001/plan.tsv"
  check "run_actions on that plan: a number differs" "$(ra t00001 'test_sum: 77')" "c00002 interp pass t00001 interp pass"
  check "run_actions on that plan: a word differs" "$(ra t00001 'test_max: 77')" "c00002 interp pass t00001 interp differ"
fi

# ---- Part C (with ARBACE_HOST_EXE; leftovers-1222 row 27): a class of a program's forms that extends arbace.lang.AFn, or implements
# arbace.lang.IFn, loads by test/java/run.ae with the checkout on ARBACE_PATH, and a run.ae that takes arbace.lang (the runtime's own
# package, whose forms the checkout holds) for a library to load is refused by the host: it defines IFn again
if [ -n "${ARBACE_HOST_EXE:-}" ]; then
  C=$T/c; mkdir -p "$C/fa"
  echo '(ns fa) (load "fa/B")' > "$C/fa.ae"
  cat > "$C/fa/B.ae" <<'X'
(in-ns 'fa)
(defclass ^:public B
  (defclass ^:static F :extends arbace.lang.AFn
    (method ^:public invoke ^Object [this ^Object x] (java-str "extends " x)))
  (defclass ^:static G :implements [arbace.lang.IFn]
    (method ^:public invoke ^Object [this ^Object x] (java-str "implements " x)))
  (method ^:public ^:static main ^void [^String/1 args]
    (.println System/out (.invoke (B$F.) "x"))
    (.println System/out (.invoke ^arbace.lang.IFn (B$G.) "x"))))
X
  fn_run() { (cd "$R" && ulimit -v 8388608 && ARBACE_PATH=$C:$R timeout 300 "$ARBACE_HOST_EXE" "$1" --load files "$C" fa.B) > "$T/c.log" 2>&1; grep -E '^(extends|implements) x$|duplicate class definition' "$T/c.log" | tr '\n' ';'; }
  check "run.ae: classes over arbace.lang.AFn and IFn load and run" "$(fn_run test/java/run.ae)" "extends x;implements x;"
  sed 's/ (= p "arbace.lang"))$/)/' "$R/test/java/run.ae" > "$T/run-mutant.ae"
  caught "mutant: arbace.lang taken for a library" "$(cmp -s "$R/test/java/run.ae" "$T/run-mutant.ae" && echo "extends x;implements x;" || fn_run "$T/run-mutant.ae")" "extends x;implements x;"
fi

echo "java-judge-test: $n checks, $fails failed"
[ "$fails" = 0 ]
