#!/bin/bash
# GT8 (doc/GATE-SURVEY.md, "As built: GT8 (the tools' lists)"): bin/java-check's runs by corpus and by list, judged
# over fabricated results files with the real ref, divergences and records, on stage 0 (ARBACE_HOST_EXE): nothing is
# run, seconds. A --save of whole corpora (--corpus alone, the gate's parts) writes DIR/corpus, and --judge judges
# those corpora whole (a test of theirs without a row is missing; the other corpora's tests are not), --record keeping
# the other corpora's lines; a --list run is partial (DIR/partial); java.check/plan --list selects by id. The
# checkout's bin/ and test/java/ are copied into a scratch root first. Also (JB6, queue 643) java.check's TestNG.dirs and
# JUnit.dirs over a fabricated suite, with two mutants as its negative controls, and java.check's descriptions over a commented-out
# description (the user's ruling of 2026-12-18), with a mutant. Usage: ARBACE_HOST_EXE=... test/java/corpora-test.bash
set -u
src=$(cd "$(dirname "$0")/../.." && pwd)
: "${ARBACE_HOST_EXE:?set ARBACE_HOST_EXE to stage 0 (a tool must not build one here)}"
mkdir -p "${TMPDIR:-$src/.tmp/tmp}"
t=$(mktemp -d "${TMPDIR:-$src/.tmp/tmp}/java-corpora-test.XXXXXX") || exit 2
[ -n "${KEEP:-}" ] || trap 'rm -rf "$t"' EXIT
root=$t/root; mkdir -p "$root/test" "$root/.git" # (.git: queue 638, the libraries load in a checkout)
# what --judge reads (the gate-tests step declares them): the script and its libraries, java.check, the ref, the records,
# the classes and the controls
mkdir -p "$root/bin" "$root/test/java"; cp "$src/bin/java-check" "$root/bin/"; cp -r "$src/bin/lib" "$root/bin/lib"
for f in check.ae ref-jdk26.edn corpora.edn controls.edn verdicts.edn divergences.edn levels-known.edn check-interp.edn; do cp "$src/test/java/$f" "$root/test/java/"; done
export JAVA_CHECK_WORK=$t/work
n=0 bad=0
ok() { n=$((n + 1)); echo "ok   $*"; }
no() { n=$((n + 1)); bad=$((bad + 1)); echo "FAIL $*"; }

# the jls corpus's tests the JDK passes, and their recorded interp results (pass at the record: a whole jls run)
grep -oE '^ \{:id "t[0-9]+" :test "[^"]*" :corpus :jls :category :[a-z-]+ :jdk :pass ' "$root/test/java/ref-jdk26.edn" \
  | sed -E 's/^ \{:id "(t[0-9]+)".*/\1/' > "$t/jls.ids"
nj=$(wc -l < "$t/jls.ids")
mkdir -p "$t/jls"
while read -r id; do
  l=$(grep -F "[\"$id\" " "$root/test/java/check-interp.edn") || continue
  r=$(echo "$l" | sed -E 's/^ \["[^"]+" "[^"]*" :([a-z-]+) "(.*)"\]$/\1\t\2/; s/\\"/"/g')
  printf '%s\tinterp\t%s\n' "$id" "$r"
done < "$t/jls.ids" | LC_ALL=C sort > "$t/jls/results.tsv"
# the negative control c00001 (its subject t03208 a jls test): its row as a real run has it (judged against t03209's reference)
printf 'c00001\tinterp\tdiffer\tstdout\n' >> "$t/jls/results.tsv"; LC_ALL=C sort -o "$t/jls/results.tsv" "$t/jls/results.tsv"
echo interp > "$t/jls/levels"; echo jls > "$t/jls/corpus"
[ "$nj" -gt 5 ] && [ "$(wc -l < "$t/jls/results.tsv")" = "$((nj + 1))" ] || { echo "corpora-test: no jls tests ($nj, $(wc -l < "$t/jls/results.tsv") rows)"; exit 2; }

judge() { "$root/bin/java-check" --judge "$@" > "$t/out" 2>&1; st=$?; }

# 1. a whole run of one corpus (DIR/corpus): judged whole within it, the other corpora's tests not missing
judge "$t/jls/results.tsv"
if [ $st = 0 ] && ! grep -q 'missing' "$t/out" && grep -q "java-check interp: $nj tests" "$t/out"; then ok "a corpus's whole run: judged within its corpus ($nj tests), nothing missing"
else no "a corpus's whole run (status $st): $(grep -E 'missing|interp:' "$t/out" | head -3)"; fi

# 2. a test of that corpus without a row: missing, the run fails
lost=$(grep -v '^c' "$t/jls/results.tsv" | head -1 | cut -f1)
mkdir -p "$t/jls2"; cp "$t/jls/levels" "$t/jls/corpus" "$t/jls2/"; grep -v "^$lost	" "$t/jls/results.tsv" > "$t/jls2/results.tsv"
judge "$t/jls2/results.tsv"
if [ $st = 1 ] && grep -q "missing: $lost " "$t/out" && [ "$(grep -c 'missing: ' "$t/out")" = 1 ]; then ok "a corpus's lost row: missing (that test alone)"
else no "a corpus's lost row (status $st): $(grep -c 'missing: ' "$t/out") missing lines"; fi

# 3. the same file without the corpus marker and without partial: a whole run, every other test missing
rm "$t/jls2/corpus"
judge "$t/jls2/results.tsv"
if [ $st = 1 ] && [ "$(grep -c 'missing: ' "$t/out")" -gt 1000 ]; then ok "no marker: a whole run of every corpus (the others missing)"; else no "no marker (status $st)"; fi

# 4. two corpora's files, one marker each: the union judged whole
mkdir -p "$t/oth"; echo interp > "$t/oth/levels"; echo hotspot-runtime > "$t/oth/corpus"
grep -oE '^ \{:id "t[0-9]+" :test "[^"]*" :corpus :hotspot-runtime :category :[a-z-]+ :jdk :pass ' "$root/test/java/ref-jdk26.edn" \
  | sed -E 's/^ \{:id "(t[0-9]+)".*/\1/' > "$t/oth.ids"
while read -r id; do
  l=$(grep -F "[\"$id\" " "$root/test/java/check-interp.edn") || continue
  printf '%s\tinterp\t%s\n' "$id" "$(echo "$l" | sed -E 's/^ \["[^"]+" "[^"]*" :([a-z-]+) "(.*)"\]$/\1\t\2/; s/\\"/"/g')"
done < "$t/oth.ids" | LC_ALL=C sort > "$t/oth/results.tsv"
judge "$t/jls/results.tsv" "$t/oth/results.tsv"
if [ $st = 0 ] && ! grep -q 'missing' "$t/out"; then ok "two corpora's whole runs: judged within their union"; else no "two corpora (status $st): $(grep -E 'missing|regression' "$t/out" | head -3)"; fi

# 5. --record of a corpus's whole run keeps the other corpora's lines
before=$(grep -c '^ \["' "$root/test/java/check-interp.edn")
judge --record "$t/jls/results.tsv"
after=$(grep -c '^ \["' "$root/test/java/check-interp.edn")
if [ $st = 0 ] && [ "$before" = "$after" ] && cmp -s "$src/test/java/check-interp.edn" "$root/test/java/check-interp.edn"; then ok "--record of a corpus's run: the other corpora's lines kept ($after), the record unchanged"
else no "--record of a corpus's run (status $st): $before lines before, $after after"; fi

# 6. a --list run is partial (its DIR/partial): a slice's rows judged alone, nothing missing
mkdir -p "$t/sl"; echo interp > "$t/sl/levels"; : > "$t/sl/partial"; grep -v '^c' "$t/jls/results.tsv" | grep -v '^t03208	' | head -3 > "$t/sl/results.tsv"
judge "$t/sl/results.tsv"
if [ $st = 0 ] && ! grep -q 'missing' "$t/out" && grep -q 'java-check interp: 3 tests' "$t/out"; then ok "a list's run (partial): its 3 rows judged, nothing missing"; else no "a list's run (status $st)"; fi
# and a regression in it fails, named by the judge's line the gate's :judges reads
id1=$(head -1 "$t/sl/results.tsv" | cut -f1)
printf '%s\tinterp\tfail\tdiffer: stdout\n' "$id1" > "$t/sl/results.tsv"
judge "$t/sl/results.tsv"
if [ $st = 1 ] && [ "$(sed -nE 's/^   (regression|in no class|missing): (t[0-9]+) .*$/\2/p' "$t/out" | sort -u)" = "$id1" ]; then ok "a list's regression: failed, its id on the :judges line"
else no "a list's regression (status $st): $(grep -E 'regression|in no class' "$t/out" | head -2)"; fi

# 7. java.check/plan --list: the listed ids alone (blank and # lines left out); bin/java-check passes --list on
printf '# a slice\n%s\n\n%s\n' "$(sed -n 1p "$t/jls.ids")" "$(sed -n 2p "$t/jls.ids")" > "$t/list.txt"
mkdir -p "$t/pw"
(cd "$src" && root=$src && . "$src/bin/lib/tools.bash" && arbace_tool -p "$src/test" -m java.check plan "$root/test/java/ref-jdk26.edn" "$t/pw" --list "$t/list.txt") > "$t/plan.out" 2>&1
if [ "$(cat "$t/pw/run.list" 2>&1)" = "$(head -2 "$t/jls.ids")" ]; then ok "plan --list: the listed tests alone"; else no "plan --list: $(cat "$t/pw/run.list" "$t/plan.out" 2>&1 | head -3)"; fi
if grep -q -- '--list) list=$(realpath -m "$2")' "$root/bin/java-check" && grep -q 'pargs+=(--list "$list")' "$root/bin/java-check" \
   && awk 'index($0, ": > \"$save/partial\"") && index($0, "[ -n \"$list\" ]") && index($0, "[ -n \"$core_partial\" ]") { f = 1 } END { exit !f }' \
        "$root/bin/java-check"; then ok "bin/java-check --list: passed to plan, its --save partial (a list's run and the core's subset)"
else no "bin/java-check --list's wiring"; fi
"$root/bin/java-check" --list "$t/list.txt" --essential > "$t/ess.out" 2>&1
if [ $? = 2 ] && grep -q 'with --essential' "$t/ess.out"; then ok "--list with --essential refused"; else no "--list with --essential: $(head -2 "$t/ess.out")"; fi

# 8. JB6, DECISION 642-3 (a): TestNG.dirs and JUnit.dirs over a fabricated suite, java.check/with-framework-root on stage 0
# (the dirs relative to their TEST.properties' directory, the nearest TEST.properties that has the key winning, a
# description with an action kept); then its negative controls, the same cases on mutants of the copied check.ae, which
# must fail: the dirs resolved against the test's own directory, and no default action
s=$t/fd; mkdir -p "$s/a/p" "$s/a/n" "$s/b/tck/x" "$s/c"; : > "$s/TEST.ROOT"
echo 'TestNG.dirs = .' > "$s/a/TEST.properties"; echo 'TestNG.dirs = sub' > "$s/a/n/TEST.properties"; echo 'JUnit.dirs = ..' > "$s/b/tck/TEST.properties"
for f in a/p/T1 b/tck/x/T2 a/n/T3 a/p/T4 c/T5; do printf '/* @test */\nclass %s {}\n' "$(basename $f)" > "$s/$f.java"; done
cat > "$t/fd.ae" <<'AE'
(require 'java.check)
(let [s (first *command-line-args*)]
  (doseq [[f d] [["a/p/T1" [["test" ""]]] ["b/tck/x/T2" [["test" ""]]] ["a/n/T3" [["test" ""]]]
                 ["a/p/T4" [["test" ""] ["run" "main T4"]]] ["c/T5" [["test" ""]]]]]
    (println f (pr-str (java.check/with-framework-root d (java.io.File. (str s "/" f ".java")))))))
AE
want='a/p/T1 [["test" ""] ["run" "testng T1"] ["library" "/a"]]
b/tck/x/T2 [["test" ""] ["run" "junit T2"] ["library" "/b"]]
a/n/T3 [["test" ""]]
a/p/T4 [["test" ""] ["run" "main T4"]]
c/T5 [["test" ""]]'
fd() { ARBACE_PATH=$1 "$ARBACE_HOST_EXE" "$t/fd.ae" "$s" 2>&1 | grep -v '^Reflection warning'; }
got=$(fd "$root/test")
if [ "$got" = "$want" ]; then ok "TestNG.dirs and JUnit.dirs: framework tests by the nearest TEST.properties, their package roots"; else no "TestNG.dirs and JUnit.dirs: $got"; fi
# each control's mutant one line of check.ae changed (a sed that fails, or changes nothing or more, is no mutant: until
# java-javac-1220 no-default's unescaped ( made sed -E fail, its empty mutant "failing" for no reason), and its run a
# reading of the five files that differs from the wanted one (java.check loaded and run: no error in place of a line)
for m in 'own-dir|s/\(io\/file pdir /(io\/file (.getParentFile f) /' \
         'no-default|s/\["run" \(str fw " "/["norun" (str fw " "/'; do
  mkdir -p "$t/mut/java"
  if ! sed -E "${m#*|}" "$root/test/java/check.ae" > "$t/mut/java/check.ae" 2> "$t/mut/sed.err"; then
    no "the control ${m%%|*}: no mutant, sed failed: $(cat "$t/mut/sed.err")"; continue
  fi
  nd=$(diff "$root/test/java/check.ae" "$t/mut/java/check.ae" | grep -c '^>')
  got_m=$(fd "$t/mut")
  ran=$(printf '%s\n' "$got_m" | grep -cE '^(a/p/T1|b/tck/x/T2|a/n/T3|a/p/T4|c/T5) \[\["test" ""\]')
  if [ "$nd" != 1 ]; then no "the control ${m%%|*}: the mutant changes $nd lines, not one"
  elif [ "$ran" != 5 ]; then no "the control ${m%%|*}: the mutant did not run: $(printf '%s\n' "$got_m" | head -2 | tr '\n' '|')"
  elif [ "$got_m" != "$want" ]; then ok "the control ${m%%|*}: the mutant fails ($(diff <(printf '%s\n' "$want") <(printf '%s\n' "$got_m") | grep -c '^>') of 5 readings differ)"
  else no "the control ${m%%|*}: the mutant passes"; fi
done

# 9. the descriptions' comments (the user's ruling of 2026-12-18): a // line comment is no block comment's opening, so a
# commented-out description (///* ... // */, as jdk26u's langtools/tools/javac/policy/test1/Test1b.java's) is none, and a /*
# after code on a line, or a // inside a block comment, is read as before; then its negative control, the parser's regex of
# before on a mutant of the copied check.ae, which must read the commented-out descriptions too
cat > "$t/desc.java" <<'JAVA'
/*
 * @test 1
 * @run main T a
 */
// These would be descriptions if uncommented
///*
// * @test 2
// * @run main T b
// */
class T { int x; /* @test 3
 * @summary after code // not a line comment inside a block
 * @run main T c */ }
JAVA
cat > "$t/desc.ae" <<'AE'
(require 'java.check)
(doseq [d (@#'java.check/descriptions (slurp (first *command-line-args*)))] (println (pr-str d)))
AE
want='[["test" "1"] ["run" "main T a"]]
[["test" "3"] ["summary" "after code // not a line comment inside a block"] ["run" "main T c"]]'
dd() { ARBACE_PATH=$1 "$ARBACE_HOST_EXE" "$t/desc.ae" "$t/desc.java" 2>&1 | grep -v '^Reflection warning'; }
got=$(dd "$root/test")
if [ "$got" = "$want" ]; then ok "descriptions: a // line comment opens no block comment (Test1b.java's commented-out @test)"; else no "descriptions: $got"; fi
# its mutant guarded as §8's (java-javac-1220's fix round, the review's L4): sed's status, exactly one line changed, and a
# run that read the commented-out description (the regex reads it as [["test" "2 // *"] ...: java.check loaded and run, no
# error in place of it)
mkdir -p "$t/mutd/java"
if ! sed -E 's/\(for \[c \(block-comments text\)/(for [c (re-seq #"(?s)\/\\*.*?\\*\/" text)/' "$root/test/java/check.ae" \
     > "$t/mutd/java/check.ae" 2> "$t/mutd/sed.err"; then
  no "the control regex: no mutant, sed failed: $(cat "$t/mutd/sed.err")"
else
  nd=$(diff "$root/test/java/check.ae" "$t/mutd/java/check.ae" | grep -c '^>')
  got_m=$(dd "$t/mutd")
  if [ "$nd" != 1 ]; then no "the control regex: the mutant changes $nd lines, not one"
  elif ! printf '%s\n' "$got_m" | grep -qF '[["test" "2 '; then
    no "the control regex: the mutant did not read the commented-out description: $(printf '%s\n' "$got_m" | head -2 | tr '\n' '|')"
  elif [ "$got_m" != "$want" ]; then ok "the control regex: the mutant fails (it reads the commented-out description)"
  else no "the control regex: the mutant passes"; fi
fi

echo "$((n - bad)) of $n passed"
[ "$bad" = 0 ]
