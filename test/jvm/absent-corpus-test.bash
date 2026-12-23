#!/bin/bash
# The JVM .class crop's checks on a named corpus or list that is absent or resolves to no case (queue 651): each fails with its
# name (and its maker where it has one) instead of passing on nothing; an unnamed run takes the corpora present and counts the
# absent ones. No build, no JVM, no executable under test (JVMI_EXE=/bin/false: every case below fails before a run, or is a
# judge on stage 0); the frozen jar's bytes by their pin (bin/lib/crops/frozen-jar.bash) for the present corpus. Seconds.
#
#  1. negative controls, each must fail with its message: bin/repr-jvm corpus check, corpus lists, roundtrip, symbolic,
#     classfile-check and checks --corpora on a named corpus that is absent (the frozen jar under FROZEN_JAR=<none>), unknown or
#     :deferred; bin/jvmi check on an unknown corpus, an empty --corpus, an empty, comment-only or missing --list, --list
#     without java; bin/jvmi aot --plan --only and aot-b2j --plan --list on an empty list, make java --list on one; bin/javad
#     source run on a module not of the pin, an empty or missing --only; the judges (judge.ae, levels.ae, checks_corpus.ae,
#     eval.ae by bin/jvmi judge --partial, eval_b2j.ae, eval_aot.ae by bin/jvmi aot --judge --partial, source.ae, three_ways.ae)
#     on no result row for a named corpus.
#  2. the positive pairs: bin/repr-jvm corpus check frozen-jar with the jar present passes; each judge given one row of the
#     corpus no longer says it judged no case (the same invocation, one row more).
#  0. the test's own judge: must_fail on a command that passes and must_pass on one that fails each count a failure.
#  3. the unnamed run: bin/repr-jvm corpus check with no corpus, the platform and javac-vendor's corpora made absent
#     (ARBACE_GATE_EXES, REPR_JVM_JAVAC_CLASSES an empty directory, REPR_JVM_PACK none): passes on the corpora present, each
#     absent one "absent, left" with its maker, its summary line counting them ("..., A absent (left: the corpora present)").
#
#  1b. queue 652: the named-absent cases leave the checkout's .tmp/repr-jvm/{rt,classfile,checks,lists} alone (a marker file in each,
#     present after; the verbs write into a scratch directory and clear their own only past every refusal; a directory the test
#     made it removes).
#  5. bin/javad vendor convert with no javac tool is refused before anything is written (small-cures-1222: forms.edn took
#     :host "arbace-javac stale"), into a scratch OUT.
#  4. bin/repr-jvm corpus lists, unnamed, nothing present at all (no pack, no made corpus, FROZEN_JAR=<none>): fails with the makers.
#
# Usage: test/jvm/absent-corpus-test.bash    (stage 0 as the tools' host: ARBACE_HOST_EXE, else the checkout's)
set -u
root=$(cd "$(dirname "$0")/../.." && pwd)
cd "$root"
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/tools.bash"
S=$(mktemp -d "$TMPDIR/absent-corpus-test.XXXXXX") || exit 2
[ -n "${KEEP:-}" ] || trap 'rm -rf "$S"' EXIT
n=0 bad=0
ok() { n=$((n + 1)); echo "ok   $*"; }
no() { n=$((n + 1)); bad=$((bad + 1)); echo "FAIL $*"; }
mkdir -p "$S/empty"
: > "$S/empty.txt"; printf '# a comment\n\n' > "$S/comment.txt"; : > "$S/none.tsv"
none=$S/no-such-file
export JVMI_EXE=/bin/false JVMI_WORK=$S/jvmi JVMI_CORPORA=$S/jvmi/corpora

# must_fail NAME PATTERN CMD...: CMD fails and its output holds PATTERN (the reason, not any failure)
must_fail() {
  local name=$1 pat=$2 st=0; shift 2
  "$@" > "$S/out" 2>&1 || st=$?
  if [ $st = 0 ]; then no "$name: passed (status 0): $(tail -1 "$S/out")"
  elif grep -qE -- "$pat" "$S/out"; then ok "$name: fails ($(grep -m1 -E -- "$pat" "$S/out" | cut -c1-160))"
  else no "$name: failed (status $st) but not for its reason /$pat/: $(tail -2 "$S/out" | tr '\n' ' ' | cut -c1-300)"; fi
}
# must_pass NAME PATTERN CMD...: CMD passes and its output holds PATTERN
must_pass() {
  local name=$1 pat=$2 st=0; shift 2
  "$@" > "$S/out" 2>&1 || st=$?
  if [ $st != 0 ]; then no "$name: failed (status $st): $(tail -2 "$S/out" | tr '\n' ' ' | cut -c1-300)"
  elif grep -qE -- "$pat" "$S/out"; then ok "$name: passes ($(grep -m1 -E -- "$pat" "$S/out" | cut -c1-160))"
  else no "$name: passed without /$pat/: $(tail -1 "$S/out")"; fi
}
# lacks NAME PATTERN CMD...: CMD's output does not hold PATTERN (its status aside: the positive half of a judge's pair)
lacks() {
  local name=$1 pat=$2; shift 2
  "$@" > "$S/out" 2>&1 || :
  if grep -qE -- "$pat" "$S/out"; then no "$name: says /$pat/ with a row to judge"; else ok "$name: with one row, not /$pat/"; fi
}

# 0. the test's own judge: must_fail on a command that passes, and must_pass on one that fails, are each a failure here
(n=0 bad=0; must_fail "self" "." true > /dev/null; must_pass "self" "." false > /dev/null; [ $bad = 2 ]) \
  && ok "the test's judge: must_fail on a pass and must_pass on a failure each count a failure" \
  || no "the test's judge passes what it must fail"

rj=$root/bin/repr-jvm jv=$root/bin/jvmi jd=$root/bin/javad
# 1. bin/repr-jvm, named. A marker in each of the checkout's work directories the verbs below used to clear (queue 652): present after
work=$root/.tmp/repr-jvm; markers=(); made_dirs=(); made_work=
[ -d "$work" ] || { made_work=1; mkdir -p "$work"; }
for d in rt classfile checks lists; do
  [ -d "$work/$d" ] || { made_dirs+=("$work/$d"); mkdir -p "$work/$d"; }
  m=$work/$d/.absent-corpus-test-marker.$$; : > "$m"; markers+=("$m")
done
must_fail "corpus check frozen-jar (absent)" "frozen-jar: named but absent.*make it: bin/repr-jvm frozen-jar fetch" env FROZEN_JAR=$none "$rj" corpus check frozen-jar
must_fail "corpus check nosuch" "no corpus nosuch in test/jvm/corpora.edn" "$rj" corpus check nosuch
must_fail "corpus check java-check (:deferred)" "java-check is :deferred" "$rj" corpus check java-check
must_fail "corpus lists frozen-jar (absent)" "frozen-jar: named but absent or empty.*make it" env FROZEN_JAR=$none "$rj" corpus lists frozen-jar
must_fail "roundtrip frozen-jar (absent)" "roundtrip: frozen-jar is named but absent on this host; make it" env FROZEN_JAR=$none "$rj" roundtrip --jobs 1 frozen-jar
must_fail "roundtrip nosuch frozen-jar" "roundtrip: no corpus nosuch" "$rj" roundtrip --jobs 1 nosuch frozen-jar
must_fail "symbolic java-check (:deferred)" "symbolic: java-check is :deferred" "$rj" symbolic --jobs 1 java-check
must_fail "classfile-check frozen-jar (absent)" "classfile: frozen-jar is named but absent" env FROZEN_JAR=$none "$rj" classfile-check --jobs 1 frozen-jar
must_fail "checks --corpora frozen-jar (absent)" "checks --corpora: frozen-jar is named but absent" env FROZEN_JAR=$none "$rj" checks --corpora --jobs 1 frozen-jar
must_fail "checks --corpora nosuch" "checks --corpora: no corpus nosuch" "$rj" checks --corpora --jobs 1 nosuch
must_fail "corpus lists nosuch" "no corpus nosuch in test/jvm/corpora.edn" "$rj" corpus lists nosuch
for m in "${markers[@]}"; do [ -f "$m" ] && ok "the checkout's ${m%/*}: marker present after the named-absent cases" || no "the checkout's ${m%/*}: marker gone (a named absent corpus cleared it)"; done
ls -d "$work"/.new-* > /dev/null 2>&1 && no "a scratch directory .tmp/repr-jvm/.new-* left behind" || ok "no scratch directory .tmp/repr-jvm/.new-* left behind"
rm -f "${markers[@]}"; [ ${#made_dirs[@]} = 0 ] || rmdir "${made_dirs[@]}" 2>/dev/null; [ -z "$made_work" ] || rmdir "$work" 2>/dev/null
# bin/jvmi, named
must_fail "jvmi check --corpus nosuch" "no corpus nosuch of the way classfiles" "$jv" check --corpus nosuch
must_fail "jvmi check --corpus ''" "--corpus names no corpus" "$jv" check --corpus ""
must_fail "jvmi check --way b2j --corpus b2j" "no corpus b2j of the way b2j" "$jv" check --way b2j --corpus b2j
must_fail "jvmi check --list (empty)" "names no test" "$jv" check --list "$S/empty.txt"
must_fail "jvmi check --list (comments only)" "names no test" "$jv" check --list "$S/comment.txt"
must_fail "jvmi check --list (missing)" "no such file" "$jv" check --list "$none"
must_fail "jvmi check --corpus bytecode --list" "has no java" "$jv" check --corpus bytecode --list test/java/essential.txt
must_fail "jvmi aot --plan --only (empty)" "aot --only .* names no test" "$jv" aot --plan --only "$S/empty.txt"
must_fail "jvmi aot-b2j --plan --list (empty)" "aot-b2j --list .* names no test" "$jv" aot-b2j --plan --list "$S/empty.txt"
must_fail "jvmi make java --list (empty)" "make java --list .* names no test" "$jv" make java --list "$S/empty.txt"
must_fail "jvmi aot-b2j --plan (no java-jls)" "no java-jls corpus" env JVMI_JLS=$S/empty "$jv" aot-b2j --plan --list test/java/essential.txt
# bin/javad, named
must_fail "javad source run nosuch.mod" "no module nosuch.mod" "$jd" source run nosuch.mod
must_fail "javad source run --only (empty)" "names no class of the modules asked" "$jd" source run --only "$S/empty.txt"
must_fail "javad source run --only (missing)" "no such file" "$jd" source run --only "$none"
# (small-cures-1222) a refused javac tool: the vendoring refuses before it writes, into a scratch OUT
must_fail "javad vendor convert, no javac tool" "javad vendor convert: refused" env -u REPR_JAVA_STALE_OK REPR_JAVA_EXE="$none" "$jd" vendor convert "$S/jconv"
[ ! -e "$S/jconv" ] && ok "javad vendor convert: nothing written" || no "javad vendor convert wrote $S/jconv"
# the judges on no row of a named corpus, and their positive halves (one row)
printf 'frozen-jar/a/B.class\tpass\t-\t10\t\n' > "$S/rt.tsv"
must_fail "judge.ae (roundtrip), no row" "frozen-jar no class file judged" arbace_tool test/jvm/judge.ae "$S/none.tsv" "$S/none.tsv" test/jvm/roundtrip-results.edn test/jvm/divergences-read.edn "$S/attrs.tsv" frozen-jar
lacks "judge.ae (roundtrip)" "no class file judged" arbace_tool test/jvm/judge.ae "$S/rt.tsv" "$S/none.tsv" test/jvm/roundtrip-results.edn test/jvm/divergences-read.edn "$S/attrs.tsv" frozen-jar
must_fail "judge.ae (roundtrip), no corpus" "no corpus judged" arbace_tool test/jvm/judge.ae "$S/rt.tsv" "$S/none.tsv" test/jvm/roundtrip-results.edn test/jvm/divergences-read.edn "$S/attrs.tsv"
printf 'frozen-jar/a/B.class\tpass\t-\t1\t\t\n' > "$S/sym.tsv"
must_fail "levels.ae (symbolic), no row" "frozen-jar no class file judged" arbace_tool test/jvm/levels.ae symbolic "$S/none.tsv" "$S/none.tsv" test/jvm/symbolic-results.edn test/jvm/divergences-symbolic.edn frozen-jar
lacks "levels.ae (symbolic)" "no class file judged" arbace_tool test/jvm/levels.ae symbolic "$S/sym.tsv" "$S/none.tsv" test/jvm/symbolic-results.edn test/jvm/divergences-symbolic.edn frozen-jar
printf 'frozen-jar/a/B.class\tok\t-\t\n' > "$S/chk.tsv"
must_fail "checks_corpus.ae, no row" "frozen-jar no class file judged" arbace_tool test/jvm/checks_corpus.ae judge "$S/none.tsv" test/jvm/checks-corpora.edn test/jvm/divergences-checks.edn frozen-jar
lacks "checks_corpus.ae" "no class file judged" arbace_tool test/jvm/checks_corpus.ae judge "$S/chk.tsv" test/jvm/checks-corpora.edn test/jvm/divergences-checks.edn frozen-jar
printf 't03208\tjava\tpass\t\n' > "$S/ev.tsv"   # a test of test/java/check-interp.edn (three_ways' forms)
must_fail "eval.ae (jvmi judge --partial --corpora java), no row" "java no case judged" "$jv" judge --partial --corpora java "$S/none.tsv"
lacks "eval.ae (jvmi judge --partial --corpora java)" "no case judged" "$jv" judge --partial --corpora java "$S/ev.tsv"
must_fail "eval.ae (jvmi judge), no row at all" "no corpus judged" "$jv" judge "$S/none.tsv"
must_fail "eval_b2j.ae --partial --corpora java, no row" "java no case judged" arbace_tool test/jvm/eval_b2j.ae --partial --corpora java "$S/none.tsv"
lacks "eval_b2j.ae --partial --corpora java" "no case judged" arbace_tool test/jvm/eval_b2j.ae --partial --corpora java "$S/ev.tsv"
must_fail "eval_aot.ae (jvmi aot --judge --partial --corpora java), no row" "java no case judged" "$jv" aot --judge --partial --corpora java "$S/none.tsv"
lacks "eval_aot.ae (jvmi aot --judge --partial --corpora java)" "no case judged" "$jv" aot --judge --partial --corpora java "$S/ev.tsv"
must_fail "source.ae judge --only, no row" "java.compiler no class judged" arbace_tool test/jvm/source.ae judge "$S/none.tsv" "$S/none.tsv" test/jvm/source-results.edn test/jvm/divergences-source.edn "javad test" --only java.compiler
must_fail "three_ways.ae, no row" "no java test in" "$jv" three-ways "$S/none.tsv"
lacks "three_ways.ae" "no java test in" "$jv" three-ways "$S/ev.tsv"
# 2. a present corpus passes
must_pass "corpus check frozen-jar (present)" "frozen-jar: pinned, [0-9]+ class files" "$rj" corpus check frozen-jar
# 3. the unnamed run: the corpora present, the absent ones counted
must_pass "corpus check (unnamed)" "corpus check: [0-9]+ corpora \(every corpus not :deferred\), [1-9][0-9]* present, [1-9][0-9]* absent \(left: the corpora present\)" \
  env ARBACE_GATE_EXES=$S/empty REPR_JVM_JAVAC_CLASSES=$S/empty REPR_JVM_PACK=$S/none.tar.xz "$rj" corpus check
grep -q 'platform: absent, left (make it: bin/javac-vendor platform-cache)' "$S/out" && ok "corpus check (unnamed): the platform absent, left, with its maker" \
  || no "corpus check (unnamed): no line 'platform: absent, left (make it: ...)'"
# 4. corpus lists, unnamed, with nothing present at all: fails, the makers listed (the made corpora absent: no pack, no
#    .tmp/repr-jvm/corpora/java-jls and no test/bytecode/classes in the checkout; the frozen jar FROZEN_JAR=<none>)
if [ -e test/bytecode/classes ] || [ -e "$root/.tmp/repr-jvm/corpora/java-jls" ]; then
  ok "corpus lists (unnamed, nothing present): skipped, a made corpus is in this checkout"
else
  must_fail "corpus lists (unnamed, nothing present)" "corpus lists: no corpus present on this host" \
    env ARBACE_GATE_EXES=$S/empty REPR_JVM_JAVAC_CLASSES=$S/empty REPR_JVM_PACK=$S/none.tar.xz FROZEN_JAR=$none "$rj" corpus lists
  [ "$(grep -c 'absent, left (make it: ' "$S/out")" -ge 4 ] && grep -q 'frozen-jar absent, left (make it: bin/repr-jvm frozen-jar fetch' "$S/out" \
    && ok "corpus lists (unnamed, nothing present): each absent corpus listed with its maker" || no "corpus lists (unnamed, nothing present): the makers not listed"
fi

echo "absent-corpus-test: $n cases, $bad failing"
[ $bad = 0 ]
