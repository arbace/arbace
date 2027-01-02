#!/bin/bash
# repr/rust's round-trip judges held to queue 871's rules (test/judges/lib.bash; after-tag 213 and 214): the tree and
# interface levels (compare-file, compare-crate: 861's F1 cure, the same lines), native-check --trees (bin/repr-rust's
# same_trees), the behaviour level (compare-run) and the lowered and code levels (compare-code), whose rows come from jobs
# (bin/lib/repr-rust/run-program, code-unit) and are held to the plan. rustc's helper stands in as empty files and
# fabricated rows. JUDGES_BASE=REV: the cases against REV's arbace/repr/rust.ae and bin/repr-rust.
here=$(cd "$(dirname "$0")/../.." && pwd)
. "$here/test/judges/lib.bash"
judges_overlay arbace/repr/rust.ae
script=$(base_file bin/repr-rust)
d=$scratch/rs; mkdir -p "$d/o/c" "$d/c/c" "$d/ref" "$d/nat"
for f in o/F.tree c/F.tree o/F.lines c/F.lines o/c/c.json c/c/c.json ref/F.rs.tree ref/F.rs.lines nat/F.rs.tree nat/F.rs.lines; do : > "$d/$f"; done
st() { ae -e "(require 'arbace.repr.rust) (prn (:status $1))" 2>&1 | tail -1; }
# rule 1: two empty sides
s=$(st "(arbace.repr.rust/compare-file \"$d/o/F.tree\" \"$d/c/F.tree\" \"$d/o/F.lines\" \"$d/c/F.lines\")")
judge "rule 1, the tree level: two empty trees and lines are $s" "$([ "$s" != :ok ]; echo $?)"
s=$(st "(arbace.repr.rust/compare-crate \"$d/o\" \"$d/c\" \"c\")")
judge "rule 1, the interface level: two empty JSON are $s" "$([ "$s" != :ok ]; echo $?)"
# decision (c)'s guard (the user, 2026-12-21): a tree opens with its root node, Crate (an empty or comment-only file's too, as
# the native reader writes it: checked 2026-12-21) or an include! expression file's Expr; a tree with text and no root is no
# reading. With --trees-only (no lines), the trees alone
mkdir -p "$d/nr/o" "$d/nr/c" "$d/ok/o" "$d/ok/c" "$d/ex/o" "$d/ex/c"
printf ' :items\n []\n' > "$d/nr/o/F.tree"; cp "$d/nr/o/F.tree" "$d/nr/c/F.tree"
printf '0(Crate :attrs \n1[] :items \n1[] :spans \n1(ModSpans :inner_span _ :inject_use_span _) :is_placeholder false)\n' > "$d/ok/o/F.tree"; cp "$d/ok/o/F.tree" "$d/ok/c/F.tree"
printf '0(Expr :kind \n1(Lit \n2(Lit :kind Integer :symbol "1" :suffix None)) :span _ :attrs \n1[])\n' > "$d/ex/o/F.tree"; cp "$d/ex/o/F.tree" "$d/ex/c/F.tree"
tr1() { st "(arbace.repr.rust/compare-file \"$d/$1/o/F.tree\" \"$d/$1/c/F.tree\" \"$d/$1/o/F.lines\" \"$d/$1/c/F.lines\" true)"; }
s=$(tr1 nr)
judge "(c), the tree level: two equal trees with text and no root node are $s" "$([ "$s" = :original-no-crate ]; echo $?)"
s=$(tr1 ok)
judge "control: an empty file's two trees (Crate, as the native reader writes it with --depths) are $s" "$([ "$s" = :ok ]; echo $?)"
s=$(tr1 ex)
judge "control: an include! expression file's two trees (Expr) are $s" "$([ "$s" = :ok ]; echo $?)"
# native-check --trees: the comparison as the script has it (the base's inline cmp -s, the tip's same_trees)
if grep -q '^same_trees()' "$script"; then
  eval "$(sed -n '/^same_trees()/,/^}/p' "$script")"
else
  grep -q 'if cmp -s "$nc/ref/$i/$f.tree" "$nc/native/$i/$f.tree" && cmp -s "$nc/ref/$i/$f.lines" "$nc/native/$i/$f.lines"' "$script" || exit 2
  same_trees() { cmp -s "$1.tree" "$2.tree" && cmp -s "$1.lines" "$2.lines"; }
fi
same_trees "$d/ref/F.rs" "$d/nat/F.rs"; s=$?
judge "rule 1, native-check --trees: two empty trees and lines (helper's and native) are $([ $s = 0 ] && echo equal || echo refused)" "$([ $s != 0 ]; echo $?)"
printf 'Crate\n' > "$d/ref/G.rs.tree"; printf '0 1\n' > "$d/ref/G.rs.lines"; cp "$d/ref/G.rs.tree" "$d/ref/G.rs.lines" "$d/nat/"
same_trees "$d/ref/G.rs" "$d/nat/G.rs"; s=$?
judge "control: native-check --trees, two equal trees with text are $([ $s = 0 ] && echo equal || echo refused)" "$s"
# rule 2: a job that dies without its line. The plan names a and b; b's job left nothing (compare-run), u's job printed its
# HIR's row and died (compare-code). The script must pass the plan, and the judge fail.
printf 'a\x1fa.rs\x1f2024\x1f\x1f\x1f\x1f\nb\x1fb.rs\x1f2024\x1f\x1f\x1f\x1f\n' > "$d/run.plan"
printf 'same\tlines\ta\t\n' > "$d/run.tsv"
ae -m arbace.repr.rust compare-run --results "$d/run.tsv" --plan "$d/run.plan" --known "$d/none" --sides lines > "$d/out" 2>&1; s=$?
grep -q 'compare-run --results "$rb/results.tsv" --plan "$rb/plan.tsv"' "$script"; p=$?
judge "rule 2, the behaviour level: a program whose job left no line (judge exit $s, the script passes its plan: $([ $p = 0 ] && echo yes || echo no))" "$([ $s = 1 ] && [ $p = 0 ]; echo $?)"
printf 'u\x1fu.rs\x1fobj\x1f\x1f\n' > "$d/code.plan"
printf 'same\tlines\tu\thir\t10 bytes\n' > "$d/code.tsv"
ae -m arbace.repr.rust compare-code --results "$d/code.tsv" --plan "$d/code.plan" --known "$d/none" --sides lines > "$d/out" 2>&1; s=$?
grep -q 'compare-code --results "$cb/results.tsv" --plan "$cb/plan.tsv"' "$script"; p=$?
judge "rule 2, the code levels: a unit whose job died after its HIR's row (judge exit $s, the script passes its plan: $([ $p = 0 ] && echo yes || echo no))" "$([ $s = 1 ] && [ $p = 0 ]; echo $?)"
printf 'same\tlines\ta\t\nskip\t-\tb\tthe baseline (orig) does not build: error\n' > "$d/run2.tsv"
ae -m arbace.repr.rust compare-run --results "$d/run2.tsv" --plan "$d/run.plan" --known "$d/none" --sides lines > "$d/out" 2>&1; s=$?
judge "control: every planned program with its line (one skipped) passes (exit $s)" "$s"
# rule 3: a known row names its status. Program a fails to build; unit u was not printed; file F has no trees.
printf 'build-fail\tlines\ta\terror[E0425]\n' > "$d/run3.tsv"
run_known() { echo "{\"a\" $1}" > "$d/k-lines-known.edn"
  ae -m arbace.repr.rust compare-run --results "$d/run3.tsv" --known "$d/k" --sides lines > "$d/out" 2>&1; echo $?; }
judge "rule 3, the behaviour level: a row listed by its reason alone does not hide a build failure" "$([ "$(run_known '"stringify! spacing"')" = 1 ]; echo $?)"
judge "rule 3, the behaviour level: a row known as :differs does not hide a build failure" "$([ "$(run_known '{:status :differs :reason "r"}')" = 1 ]; echo $?)"
judge "control: a row known as :build-fail passes" "$([ "$(run_known '{:status :build-fail :reason "r"}')" = 0 ]; echo $?)"
printf 'missing\tlines\tu\t-\tnot printed\n' > "$d/code3.tsv"
code_known() { echo "{\"u\" $1}" > "$d/k-lines-known.edn"
  ae -m arbace.repr.rust compare-code --results "$d/code3.tsv" --known "$d/k" --sides lines > "$d/out" 2>&1; echo $?; }
judge "rule 3, the code levels: the bare :build of before does not hide a unit not printed" "$([ "$(code_known '{:build "refuses"}')" = 1 ]; echo $?)"
judge "rule 3, the code levels: a unit known as :build-fail does not hide one not printed" "$([ "$(code_known '{:build-fail "refuses"}')" = 1 ]; echo $?)"
judge "control: a unit known as :missing passes" "$([ "$(code_known '{:missing "r"}')" = 0 ]; echo $?)"
# the review of 871, F6: a unit known not to build, or not printed, that now builds and is the same at every level is FIXED
printf 'same\tlines\tu\thir\t10 bytes\nsame\tlines\tu\tmir\t10 bytes\nsame\tlines\tu\tobj\t1 files\n' > "$d/code4.tsv"
built_known() { echo "{\"u\" $1}" > "$d/k-lines-known.edn"
  ae -m arbace.repr.rust compare-code --results "$d/code4.tsv" --known "$d/k" --sides lines > "$d/out" 2>&1; echo $?; }
judge "rule 3, the code levels: a unit known as :build-fail that now builds the same is FIXED" "$([ "$(built_known '{:build-fail "r"}')" = 1 ] && grep -q '^FIXED .* lines u$' "$d/out"; echo $?)"
judge "rule 3, the code levels: a unit known as :missing that now builds the same is FIXED" "$([ "$(built_known '{:missing "r"}')" = 1 ] && grep -q '^FIXED .* lines u$' "$d/out"; echo $?)"
judge "control: a unit known to differ at :mir, built, the MIR the same, is FIXED at mir alone" "$([ "$(built_known '{:mir "r"}')" = 1 ] && [ "$(grep -c '^FIXED' "$d/out")" = 1 ] && grep -q '^FIXED .* lines u mir$' "$d/out"; echo $?)"
echo '{:crates [{:name "c" :files ["F.rs"]}]}' > "$d/corpus.edn"
tree_known() { echo "{\"F.rs\" $1}" > "$d/known.edn"
  ae -m arbace.repr.rust compare --corpus "$d/corpus.edn" --orig "$d/none" --cand "$d/none" --known "$d/known.edn" > "$d/out" 2>&1; echo $?; }
judge "rule 3, the tree level: a row listed by its reason alone does not hide :no-original" "$([ "$(tree_known '"r"')" = 1 ]; echo $?)"
judge "control: a row known as :no-original passes" "$([ "$(tree_known '{:status :no-original :reason "r"}')" = 0 ]; echo $?)"
# F4 (queue 871's round 3; decision (a)'s addition, the user 2026-12-21): a known row may name the result's :detail (a regular
# expression; the tree, text, interface and behaviour levels share known-as?), and every "known" line prints the result's
# detail. Program a's build now fails with error[E0425]: known by an older error's detail, it is no longer excused
judge "F4, the behaviour level: a row known as :build-fail with another error's :detail does not hide this build failure" \
  "$([ "$(run_known '{:status :build-fail :reason "r" :detail "E0599"}')" = 1 ] && grep -q '^KNOWN WITH :detail "E0599" -- NOW "error\[E0425\]" lines a' "$d/out"; echo $?)"
judge "F4: the known line prints the result's detail (a row known by its status alone)" \
  "$([ "$(run_known '{:status :build-fail :reason "r"}')" = 0 ] && grep -q '^known lines a build-fail "error\[E0425\]"' "$d/out"; echo $?)"
judge "control: a row whose :detail the build failure matches passes" "$([ "$(run_known '{:status :build-fail :reason "r" :detail #"E0425"}')" = 0 ]; echo $?)"
# silent-judges-0102: the catches that took a fault of ours for a verdict (judges.faults rust; doc/core/SPEC.md §66), each planted and heard
ARBACE_PATH=$here/test:$apath "$exe" -m judges.faults rust "$scratch/faults" > "$scratch/faults.out" 2>&1; rc=$?; grep '^caught\|^MISSED' "$scratch/faults.out" || { rc=1; tail -3 "$scratch/faults.out"; }
judge "a fault of ours is no verdict (judges.faults rust)" "$rc"
# and its shell half, bin/rust-front codegen-check (bin/lib/repr-rust/codegen-check.bash): a program that isn't built, or whose status isn't rustc's, ended 0. rustc, the helper,
# clang and Arbace's tool stand in, so this asks the judge alone, never the code generator. Each fault twice: with the judge, which must name it and end 1, and with the one line
# that heeds it taken out, which must end 0
mkdir -p "$scratch/cg/src"; printf '// a parcel\n' | tee "$scratch/cg/src/parcel.rs" > "$scratch/cg/src/stamp.rs"
cg() { # cg LIB FAULT: the judge of LIB over two programs, FAULT in the second
  ( . "$1" || exit 3; fault=$2 helper=cg_helper
    cg_put() { printf '#!/bin/sh\nexit %s\n' "$2" > "$1"; chmod +x "$1"; }
    cg_helper() { [ "$fault" != unread ] || [[ "$*" != *stamp* ]]; }
    arbace_tool() { local n; if [ "$3" != --emit ]; then [ "$fault" != differs ]; return; fi; shift 4
      for n; do [ "$fault-$n" = unsupported-stamp ] || : > "$scratch/cg/out/$n.ours.ll"; done; [ "$fault" != emission ]; }
    rustc() { local o; while [ $# -gt 0 ]; do [ "$1" != -o ] || o=$2; shift; done; [ "$fault-$o" != rustc-stamp.rustc.bin ] && cg_put "$o" 7; }
    clang() { [ "$fault-$4" != clang-stamp.ours.bin ] || return 1; [ "$fault-$4" = status-stamp.ours.bin ] && cg_put "$4" 9 || cg_put "$4" 7; }
    rust_codegen_check "$scratch/cg/out" "$scratch/cg/src/parcel.rs" "$scratch/cg/src/stamp.rs" ) 2>&1
}
cglib=$here/bin/lib/repr-rust/codegen-check.bash; mkdir -p "$scratch/cg/bin/lib/repr-rust"; cp "$here/bin/lib/root-guard.bash" "$scratch/cg/bin/lib/"
for c in none unsupported; do
  o=$(cg "$cglib" $c); rc=$?
  [ $rc = 0 ] && [[ $o != *FAIL* ]] && { [ $c = none ] && [[ $o == *"2 of 2 programs"* ]] || [[ $o == *"stamp: not run"*"1 of 1 programs"* ]]; }
  judge "control: codegen-check with $([ $c = none ] && echo 'no fault' || echo 'an unsupported function') ends 0" $?
done
while IFS='|' read -r c want; do
  o=$(cg "$cglib" "$c"); rc=$?
  m=$scratch/cg/bin/lib/repr-rust/mutant.bash; sed "/FAIL.*$want/s/; rc=1//" "$cglib" > "$m"
  o2=$(cg "$m" "$c"); rc2=$?
  [ "$(diff "$cglib" "$m" | grep -c '^<')" = 1 ] && [ $rc = 1 ] && grep -q "^codegen-check: FAIL .*$want" <<< "$o" && [ $rc2 = 0 ]
  judge "codegen-check ends 1 and says it: $want (the line that heeds it gone: $rc2)" $?
done <<'CASES'
unread|rustc failed
differs|the forms' judge
emission|the emission ended by a fault
rustc|the build failed
clang|the build failed
status|rustc's status is
CASES
judges_end
