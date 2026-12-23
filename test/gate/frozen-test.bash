#!/bin/bash
# bin/lib/frozen.bash's frozen_jar and bin/j2g-edge's work directory on fabricated trees (audit 041,
# finding 3): no JVM, no jar of the build. By hand: test/gate/frozen-test.bash [SCRATCH]
set -uo pipefail
src=$(cd "$(dirname "$0")/../.." && pwd)
scratch=${1:-$src/.tmp/frozen-test.$$}
rm -rf "$scratch"; mkdir -p "$scratch"
export TMPDIR=$scratch/tmp; mkdir -p "$TMPDIR"
# offline or not is the cases' own (offline-builds sets it), never the caller's: an ARBACE_SEED_OFFLINE=1 caller refused its file:// fetch
unset ARBACE_SEED_OFFLINE
fails=0
ok() { echo "ok:   $1"; }
bad() { echo "FAIL: $1"; fails=$((fails + 1)); }

root=$scratch/root
mkdir -p "$root/test/oracle" "$root/bin/lib" "$root/jdk" "$root/.tmp/oracle-frozen" "$root/.git" # (.git: queue 638, frozen.bash loads in a checkout)
echo "good jar" > "$scratch/good.jar"
pin=$(sha256sum "$scratch/good.jar" | cut -d' ' -f1)
echo "$pin  good.jar" > "$root/test/oracle/frozen-jar.sha256"
echo "other jar" > "$scratch/bogus.jar"
cp "$scratch/good.jar" "$root/.tmp/oracle-frozen/my-tag.jar"   # a built jar of a tag with no pin line

# JO4 (JDO6 (a), doc/JDK-OPTIONAL-SURVEY.md, "As built: JO3, JO4"): no JDK either. frozen.bash checks Java 26 when sourced
# (bin/lib/java26.bash: java and javac there, java -version 26), so the cases run on a fabricated JDK, as on fabricated jars;
# gate-tests needs no host :jdk
fjdk=$scratch/jdk; mkdir -p "$fjdk/bin"
printf '#!/bin/sh\necho %s >&2\n' "'openjdk version \"26\" 2026-03-17'" > "$fjdk/bin/java"
printf '#!/bin/sh\necho "javac 26"\n' > "$fjdk/bin/javac"
chmod +x "$fjdk/bin/java" "$fjdk/bin/javac"

run() { # run NAME WANT_STATUS VAR=VALUE...: frozen_jar with the variables, its status
  local name=$1 want=$2; shift 2
  local out st
  # the gate exports GATE_EXE to every step, and a clean run FROZEN_JAR (bin/gate --clean: the main checkout's jar; GG5's third
  # clean run, 2026-12-16): a case sets them only as its variables say
  out=$(root=$root env -u GATE_EXE -u FROZEN_JAR -u FROZEN_TAG -u FROZEN_CP -u FROZEN_ALLOW_UNPINNED -u ARBACE_ORACLE_JAR \
    -u ARBACE_ORACLE_TAG -u ARBACE_FROZEN_JAR_URLS -u ARBACE_FROZEN_JAR_MIRROR ARBACE_FROZEN_JAVA_HOME="$fjdk" "$@" bash -c '. "$0/bin/lib/frozen.bash"; frozen_jar' "$src" 2>&1); st=$?
  if [ "$st" = "$want" ]; then ok "$name (status $st)"; else bad "$name: status $st, wanted $want: $out"; fi
}

run pinned-jar 0 FROZEN_JAR="$scratch/good.jar"
run bogus-jar-fails 1 FROZEN_JAR="$scratch/bogus.jar"
run bogus-oracle-jar-fails 1 ARBACE_ORACLE_JAR="$scratch/bogus.jar"
run unpinned-tag-fails 1 FROZEN_TAG=my-tag
run unpinned-tag-allowed 0 FROZEN_TAG=my-tag FROZEN_ALLOW_UNPINNED=1
run unpinned-refused-in-gate 1 FROZEN_TAG=my-tag FROZEN_ALLOW_UNPINNED=1 GATE_EXE=/x
cp "$scratch/good.jar" "$scratch/unpinned.jar"
run unpinned-name-fails 1 FROZEN_JAR="$scratch/unpinned.jar"

# queue 656: the places before the build (test/oracle/frozen-jar.url's format, file:// places here): the pinned good.jar fetched
# (the fabricated root is no git checkout, so a build from the tag fails: status 0 proves the fetch), a changed copy first
# discarded, offline (ARBACE_SEED_OFFLINE=1) and only changed copies leaving the build (status 1, no jar kept)
gid=${pin:0:8}; mkdir -p "$scratch/rel/frozen-jar-$gid" "$scratch/bad/frozen-jar-$gid"
cp "$scratch/good.jar" "$scratch/rel/frozen-jar-$gid/good.jar"; echo "changed jar" > "$scratch/bad/frozen-jar-$gid/good.jar"
places() { printf '# places\n'; printf '%s\n' "$@"; }
places "file://$scratch/none/frozen-jar-$gid/good.jar" "file://$scratch/bad/frozen-jar-$gid/good.jar" "file://$scratch/rel/frozen-jar-$gid/good.jar" > "$root/test/oracle/frozen-jar.url"
rm -f "$root/.tmp/oracle-frozen/good.jar"
run fetched-from-places 0 FROZEN_TAG=good
cmp -s "$root/.tmp/oracle-frozen/good.jar" "$scratch/good.jar" && [ "$(ls "$root/.tmp/oracle-frozen" | grep -c '\.part\.')" = 0 ] \
  && ok "fetched: the pin's bytes, no temporary left" || bad "fetched: not the pin's bytes in .tmp/oracle-frozen/good.jar"
rm -f "$root/.tmp/oracle-frozen/good.jar"
run offline-builds 1 FROZEN_TAG=good ARBACE_SEED_OFFLINE=1
[ ! -e "$root/.tmp/oracle-frozen/good.jar" ] && ok "offline: nothing fetched" || bad "offline: a jar was fetched"
places "file://$scratch/bad/frozen-jar-$gid/good.jar" > "$root/test/oracle/frozen-jar.url"
run only-changed-builds 1 FROZEN_TAG=good
[ ! -e "$root/.tmp/oracle-frozen/good.jar" ] && ok "only a changed copy: refused, nothing kept" || bad "only a changed copy: a jar was kept"
rm -f "$root/test/oracle/frozen-jar.url"

# bin/j2g-edge refuses a work directory of tracked files, before any JVM (its --jvm path, the frozen JVM faked; the own
# path refuses it in the same lines, before the gate build is asked)
t=$scratch/edge; mkdir -p "$t/bin/lib" "$t/test/oracle" "$t/jdk"
cp "$src/bin/j2g-edge" "$t/bin/"; cp "$src/bin/lib/tmpdir.bash" "$src/bin/lib/renamed-env.bash" "$src/bin/lib/root-guard.bash" "$t/bin/lib/"
printf 'frozen_jar() { echo fake-jar; }\nfrozen_java() { echo "frozen_java $*" >> "$FAKE_LOG"; return 1; }\n' > "$t/bin/lib/frozen.bash"
echo edge > "$t/jdk/edge.edn"
(cd "$t" && git init -q . && git add -A && git -c user.name=t -c user.email=t@t commit -q -m t) || bad "git init"
for w in jdk "$t/jdk" "$t/jdk/sub/.." "$t" .; do
  out=$(cd "$t" && J2G_EDGE_WORK=$w FAKE_LOG=$scratch/fake.log bin/j2g-edge verify --jvm 2>&1); st=$?
  if [ "$st" = 2 ] && [ "$(cat "$t/jdk/edge.edn")" = edge ]; then ok "work $w refused"; else bad "work $w: status $st: $out"; fi
done
# report 046, finding 1: the checkout reached through a symlinked path, and an untracked directory in a tracked tree
ln -s "$t" "$scratch/link"
for w in jdk jdk/newdir; do
  out=$(cd "$scratch/link" && J2G_EDGE_WORK=$w FAKE_LOG=$scratch/fake.log "$scratch/link/bin/j2g-edge" verify --jvm 2>&1); st=$?
  if [ "$st" = 2 ] && [ "$(cat "$t/jdk/edge.edn" 2>&1)" = edge ] && [ ! -e "$t/jdk/newdir" ]; then ok "work $w refused through a symlinked checkout"
  else bad "symlinked checkout, work $w: status $st: $out"; fi
done
out=$(cd "$t" && J2G_EDGE_WORK=.tmp/w FAKE_LOG=$scratch/fake.log bin/j2g-edge verify --jvm 2>&1); st=$?
if [ "$st" = 1 ] && ! grep -q 'tracked' <<< "$out"; then ok "work under .tmp accepted"; else bad "work .tmp/w: status $st: $out"; fi
# report 050: another checkout nested under .tmp/ (a worktree, the clean run's clone), and one outside
n=$t/.tmp/worktrees/other; mkdir -p "$n/jdk"; echo OTHER > "$n/jdk/edge.edn"
(cd "$n" && git init -q . && git add -A && git -c user.name=t -c user.email=t@t commit -q -m t) || bad "git init nested"
o=$scratch/outside; mkdir -p "$o/jdk"; echo OTHER > "$o/jdk/edge.edn"
(cd "$o" && git init -q . && git add -A && git -c user.name=t -c user.email=t@t commit -q -m t) || bad "git init outside"
for w in .tmp/worktrees/other/jdk "$n/jdk/newdir" "$o/jdk"; do
  out=$(cd "$t" && J2G_EDGE_WORK=$w FAKE_LOG=$scratch/fake.log bin/j2g-edge verify --jvm 2>&1); st=$?
  if [ "$st" = 2 ] && [ "$(cat "$n/jdk/edge.edn")" = OTHER ] && [ "$(cat "$o/jdk/edge.edn")" = OTHER ] && [ ! -e "$n/jdk/newdir" ] && [ ! -e "$n/jdk/.lock" ] && [ ! -e "$o/jdk/.lock" ]; then ok "work $w in another checkout refused"
  else bad "another checkout, work $w: status $st: $out"; fi
done
out=$(cd "$t" && J2G_EDGE_WORK=.tmp/worktrees/plain FAKE_LOG=$scratch/fake.log bin/j2g-edge verify --jvm 2>&1); st=$?
if [ "$st" = 1 ]; then ok "work under .tmp/worktrees (no repo of its own) accepted"; else bad "work .tmp/worktrees/plain: status $st: $out"; fi

# report 055, finding 4: a tree without .git under another checkout, work among the outer's tracked files
o=$scratch/outer; mkdir -p "$o/jdk" "$o/.tmp/arch/bin/lib"
echo edge > "$o/jdk/edge.edn"; echo '.tmp/' > "$o/.gitignore"
(cd "$o" && git init -q . && git add -A && git -c user.name=t -c user.email=t@t commit -q -m t) || bad "git init outer"
cp "$t/bin/j2g-edge" "$o/.tmp/arch/bin/"; cp "$t/bin/lib/"*.bash "$o/.tmp/arch/bin/lib/"
: > "$o/.tmp/arch/VERSION" # an archive of the checkout has its VERSION (queue 638: the libraries load in a checkout or its archive)
out=$(cd "$o/.tmp/arch" && J2G_EDGE_WORK=$o/jdk FAKE_LOG=$scratch/fake.log bin/j2g-edge verify --jvm 2>&1); st=$?
if [ "$st" = 2 ] && [ "$(cat "$o/jdk/edge.edn")" = edge ] && [ -z "$(cd "$o" && git status --porcelain)" ]; then ok "an archive under another checkout: its tracked files refused"
else bad "outer checkout: status $st: $out"; fi
out=$(cd "$o/.tmp/arch" && J2G_EDGE_WORK=$o/.tmp/arch/.tmp/w FAKE_LOG=$scratch/fake.log bin/j2g-edge verify --jvm 2>&1); st=$?
if [ "$st" = 1 ] && ! grep -q "not its root" <<< "$out"; then ok "an archive under another checkout: its own .tmp accepted"; else bad "archive .tmp: status $st: $out"; fi

# a passing run's own scratch removed (until 2026-12-14 left, its fabricated jdk/bin/java a JDK's run to the step's audit)
[ "$fails" = 0 ] && [ -z "${1:-}" ] && rm -rf "$scratch"
[ "$fails" = 0 ] && echo "frozen-test: passed" || echo "frozen-test: $fails failed"
exit $((fails > 0))
