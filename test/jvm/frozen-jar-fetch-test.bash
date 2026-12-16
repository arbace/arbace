#!/bin/bash
# The frozen jar fetched from its places (queue 656; bin/lib/crops/frozen-jar.bash, test/oracle/frozen-jar.url): on a fabricated
# checkout (the resolver and what it sources copied into a scratch repository, a linked worktree of it the checkout, a fake jar
# and its pin), with file:// places and scratch bare repositories as the mirror, no network, no push, no JVM. Seconds.
#   1. fetched from a URL place into the main checkout's .tmp/oracle-frozen/NAME (not the worktree's), the temporary name gone, the
#      bytes the pin's; found there the next time with ARBACE_SEED_OFFLINE=1 (no fetch);
#   2. a wrong URL first, then the right one: falls through; a mirror line naming a missing branch first: falls through;
#   3. a mirror copy with a changed byte first: discarded, the next place's taken; only changed copies: refused, nothing cached;
#   4. ARBACE_SEED_OFFLINE=1 with nothing here: refused (status 1), the message naming the switch, nothing fetched;
#   5. FROZEN_JAR naming a missing file: refused, never fetched; a cached copy that is not the pin's: refused (status 2), not replaced;
#   6. mirror: the jar committed on the orphan branch frozen-jars of the cache's mirror.git (no --push), then fetched from that
#      repository by another cache; a github.com mirror refused; published: passes with the mirror and a URL, fails on a mirror that
#      lacks it and on a URL serving other bytes;
#   7. no java executed by 1-4 (strace -f -e trace=execve, when strace is here and this process is not traced already);
#   0. the negative control: a copy of the resolver whose pin check is disabled takes the changed copy of case 3, and this test's
#      judge (the cached bytes against the pin) must fail it.
# Usage: test/jvm/frozen-jar-fetch-test.bash
set -uo pipefail
src=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$src/.tmp/tmp}; mkdir -p "$TMPDIR"
T=$(mktemp -d "$TMPDIR/frozen-jar-fetch-test.XXXXXX") || exit 2
[ -n "${KEEP:-}" ] || trap 'git -C "$T/main" worktree remove --force "$W" > /dev/null 2>&1; rm -rf "$T"' EXIT
unset FROZEN_JAR ARBACE_FROZEN_JAR_URLS ARBACE_FROZEN_JAR_CACHE ARBACE_FROZEN_JAR_MIRROR ARBACE_SEED_OFFLINE
n=0 bad=0
ok() { n=$((n + 1)); echo "ok   $*"; }
no() { n=$((n + 1)); bad=$((bad + 1)); echo "FAIL $*"; }
gitc() { git -c user.name=t -c user.email=t@t -c init.defaultBranch=main "$@"; }

# the fabricated main checkout and its linked worktree W (the checkout under test: crop_main is M)
M=$T/main W=$T/main/.tmp/worktrees/w NAME=arbace-for-java-26-v4.jar
mkdir -p "$M/bin/lib/crops" "$M/test/oracle"
cp "$src/bin/lib/root-guard.bash" "$src/bin/lib/gate-cache.bash" "$M/bin/lib/"
cp "$src/bin/lib/crops/frozen-jar.bash" "$src/bin/lib/crops/take.bash" "$M/bin/lib/crops/"
printf '.tmp/\n' > "$M/.gitignore"
head -c 4096 /dev/urandom > "$T/good.jar"; cp "$T/good.jar" "$T/changed.jar"; printf 'x' | dd of="$T/changed.jar" bs=1 seek=100 conv=notrunc 2>/dev/null
sha=$(sha256sum < "$T/good.jar" | cut -c1-64); id=${sha:0:8}
[ "$(sha256sum < "$T/changed.jar" | cut -c1-64)" != "$sha" ] || { echo "FAIL the changed copy is the pin's"; exit 1; }
echo "$sha  $NAME" > "$M/test/oracle/frozen-jar.sha256"
mkdir -p "$T/rel/frozen-jar-$id" "$T/bad/frozen-jar-$id"
cp "$T/good.jar" "$T/rel/frozen-jar-$id/$NAME"; cp "$T/changed.jar" "$T/bad/frozen-jar-$id/$NAME"
good=file://$T/rel/frozen-jar-$id/$NAME badu=file://$T/bad/frozen-jar-$id/$NAME missing=file://$T/none/frozen-jar-$id/$NAME
mline="mirror mac frozen-jars arbace-for-java-26-v4/$sha.jar"
printf '# the places\n%s\n%s\n' "$mline" "$good" > "$M/test/oracle/frozen-jar.url"
(cd "$M" && gitc init -q && gitc add -A && gitc commit -qm one) || { echo "FAIL git"; exit 1; }
mkdir -p "$M/.tmp/worktrees"; gitc -C "$M" worktree add -q --detach "$W" > /dev/null 2>&1 || { echo "FAIL worktree"; exit 1; }
# the mirrors: one holding the changed copy, one holding the jar, one with no branch
mkmirror() { # DIR FILE
  git init -q --bare "$1"
  local b t; b=$(git -C "$1" hash-object -w "$2")
  t=$(printf '100644 blob %s\t%s\n' "$b" "$sha.jar" | git -C "$1" mktree)
  t=$(printf '040000 tree %s\tarbace-for-java-26-v4\n' "$t" | git -C "$1" mktree)
  git -C "$1" update-ref refs/heads/frozen-jars "$(gitc -C "$1" commit-tree "$t" -m jar)"
}
mkmirror "$T/badmirror.git" "$T/changed.jar"; mkmirror "$T/goodmirror.git" "$T/good.jar"; git init -q --bare "$T/empty.git"

lib=$W/bin/lib/crops/frozen-jar.bash
# res [ENV...] -- FN ARGS: the resolver's FN run in W, stdout in $T/out, stderr in $T/err, status in $st
res() {
  local envs=()
  while [ "$1" != -- ]; do envs+=("$1"); shift; done; shift
  st=0; (cd "$W" && env "${envs[@]}" TMPDIR="$T/tmp" bash -c 'root=$1; shift; . "$root/bin/lib/crops/frozen-jar.bash" || exit 9; "$@"' _ "$W" "$@") \
    > "$T/out" 2> "$T/err" || st=$?
}
mkdir -p "$T/tmp"
urls() { { echo "# the places"; for l in "$@"; do echo "$l"; done; } > "$T/places.url"; }
cache=$M/.tmp/oracle-frozen
# judge: the cached file is the pin's bytes (the test's own judge, which the negative control must fail)
judge() { [ -f "$1" ] && [ "$(sha256sum < "$1" | cut -c1-64)" = "$sha" ]; }
reset() { rm -rf "$cache" "$W/.tmp/oracle-frozen" "$T/c2"; }

# 0. the negative control: the pin check disabled, the changed copy taken; the judge must fail it
sed 's/if \[ "\$got" = "\$want" \]; then$/if true; then/' "$lib" > "$T/sabotaged.bash"
grep -q 'if true; then' "$T/sabotaged.bash" || no "control: the sabotage found nothing to disable"
cp "$lib" "$T/lib.orig"; cp "$T/sabotaged.bash" "$lib"
reset; urls "$badu" "$good"
res ARBACE_FROZEN_JAR_URLS="$T/places.url" ARBACE_FROZEN_JAR_MIRROR="$T/empty.git" -- crop_frozen_jar
cp "$T/lib.orig" "$lib"
if [ $st = 0 ] && ! judge "$cache/$NAME"; then ok "control: a resolver that keeps a changed byte is caught by the judge"
else no "control: the sabotaged resolver's changed copy passed the judge (status $st)"; fi

# 1. fetched from a URL place (the mirror line first: its remote has no branch, falls through), into the main checkout's cache
reset
# a process already traced (bin/gate --audit runs the step under strace) cannot be traced again: case 7 skipped there, as
# without strace (GG5's third clean run, 2026-12-16: strace refused, cases 1, 2, 5 and 7 failed)
tracer=$(sed -n 's/^TracerPid:[[:space:]]*//p' /proc/self/status)
st=0; if command -v strace > /dev/null && [ "${tracer:-0}" = 0 ]; then trace=(strace -f -qq -e trace=execve -o "$T/execve.log"); else trace=(); fi
(cd "$W" && TMPDIR="$T/tmp" ARBACE_FROZEN_JAR_MIRROR="$T/empty.git" "${trace[@]}" bash -c 'root=$1; . "$root/bin/lib/crops/frozen-jar.bash" && crop_frozen_jar' _ "$W") > "$T/out" 2> "$T/err" || st=$?
if [ $st = 0 ] && [ "$(cat "$T/out")" = "$cache/$NAME" ] && judge "$cache/$NAME" && [ ! -e "$W/.tmp/oracle-frozen/$NAME" ] \
   && [ -z "$(ls "$cache" | grep '\.part\.')" ] && grep -q "fetched from $good into $cache/$NAME" "$T/err"
then ok "1: fetched from the URL into the main checkout's .tmp/oracle-frozen, the pin's bytes, no temporary left ($(grep -c . "$T/err") stderr lines)"
else no "1: status $st, out $(cat "$T/out"), err $(tr '\n' ' ' < "$T/err")"; fi
grep -q 'no branch frozen-jars' "$T/err" && ok "2: the mirror without the branch first: fell through" || no "2: the mirror's failure not reported: $(tr '\n' ' ' < "$T/err")"
res ARBACE_SEED_OFFLINE=1 -- crop_frozen_jar
[ $st = 0 ] && [ "$(cat "$T/out")" = "$cache/$NAME" ] && ok "1: found in the cache the next time, offline" || no "1: offline with the cache: status $st $(cat "$T/err")"

# 2. a wrong URL first, then the right one
reset; urls "$missing" "$good"
res ARBACE_FROZEN_JAR_URLS="$T/places.url" -- crop_frozen_jar
[ $st = 0 ] && judge "$cache/$NAME" && grep -q "$missing" "$T/err" && ok "2: a wrong URL first, then the right one: fell through" \
  || no "2: status $st, err $(tr '\n' ' ' < "$T/err")"

# 3. a mirror copy with a changed byte first: discarded, the next place used; only changed copies: refused, nothing cached
reset; urls "$mline" "$good"
res ARBACE_FROZEN_JAR_URLS="$T/places.url" ARBACE_FROZEN_JAR_MIRROR="$T/badmirror.git" -- crop_frozen_jar
[ $st = 0 ] && judge "$cache/$NAME" && grep -q "^frozen jar: $mline: SHA-256 .*not the pin's: discarded" "$T/err" \
  && ok "3: the mirror's changed byte refused, the URL's taken" || no "3: status $st, err $(tr '\n' ' ' < "$T/err")"
reset; urls "$mline" "$badu"
res ARBACE_FROZEN_JAR_URLS="$T/places.url" ARBACE_FROZEN_JAR_MIRROR="$T/badmirror.git" -- crop_frozen_jar
[ $st = 1 ] && [ ! -e "$cache/$NAME" ] && [ -z "$(ls "$cache" 2>/dev/null | grep '\.part\.')" ] && grep -q 'refused: .*in none of its places' "$T/err" \
  && ok "3: only changed copies: refused, nothing cached" || no "3: only changed: status $st, err $(tr '\n' ' ' < "$T/err")"

# 4. offline with nothing here
reset; urls "$good"
res ARBACE_FROZEN_JAR_URLS="$T/places.url" ARBACE_SEED_OFFLINE=1 -- crop_frozen_jar
[ $st = 1 ] && [ ! -e "$cache/$NAME" ] && grep -q 'ARBACE_SEED_OFFLINE=1 fetches nothing' "$T/err" \
  && ok "4: offline: refused, naming ARBACE_SEED_OFFLINE=1" || no "4: status $st, err $(tr '\n' ' ' < "$T/err")"
res ARBACE_FROZEN_JAR_URLS="$T/places.url" -- crop_frozen_jar --no-fetch
[ $st = 1 ] && [ ! -e "$cache/$NAME" ] && grep -q 'is not on this host' "$T/err" && ok "4: --no-fetch: absent, nothing fetched" || no "4: --no-fetch: status $st"

# 5. FROZEN_JAR missing: never fetched; a cached copy not the pin's: refused, kept
reset
res ARBACE_FROZEN_JAR_URLS="$T/places.url" FROZEN_JAR="$T/no-such.jar" -- crop_frozen_jar
[ $st = 1 ] && [ ! -e "$cache/$NAME" ] && ok "5: FROZEN_JAR missing: refused, nothing fetched" || no "5: FROZEN_JAR: status $st"
mkdir -p "$cache"; cp "$T/changed.jar" "$cache/$NAME"
res ARBACE_FROZEN_JAR_URLS="$T/places.url" -- crop_frozen_jar
[ $st = 2 ] && cmp -s "$cache/$NAME" "$T/changed.jar" && ok "5: a stale cached copy: refused (status 2), not replaced" || no "5: stale: status $st"

# 6. mirror (no push), fetched back from the cache's mirror.git; a GitHub mirror refused; published
reset; urls "$mline" "$good"
res ARBACE_FROZEN_JAR_URLS="$T/places.url" ARBACE_FROZEN_JAR_MIRROR="$T/empty.git" -- crop_frozen_jar_mirror
[ $st = 0 ] && [ "$(git -C "$cache/mirror.git" cat-file blob "frozen-jars:arbace-for-java-26-v4/$sha.jar" | sha256sum | cut -c1-64)" = "$sha" ] \
  && grep -q 'the push (--push runs it)' "$T/out" && ok "6: mirror: committed on frozen-jars in the cache's mirror.git, the push printed, not run" \
  || no "6: mirror: status $st, $(tr '\n' ' ' < "$T/out") $(tr '\n' ' ' < "$T/err")"
cp -r "$cache/mirror.git" "$T/pushed.git"
urls "$mline"
res ARBACE_FROZEN_JAR_URLS="$T/places.url" ARBACE_FROZEN_JAR_MIRROR="$T/pushed.git" ARBACE_FROZEN_JAR_CACHE="$T/c2" -- crop_frozen_jar
[ $st = 0 ] && judge "$T/c2/$NAME" && ok "6: fetched back from the mirror's branch" || no "6: from the mirror: status $st $(tr '\n' ' ' < "$T/err")"
res ARBACE_FROZEN_JAR_URLS="$T/places.url" ARBACE_FROZEN_JAR_MIRROR=https://github.com/x/y.git -- crop_frozen_jar_mirror --push
[ $st != 0 ] && grep -q 'never writes to GitHub' "$T/err" && ok "6: a github.com mirror refused" || no "6: github: status $st"
urls "$mline" "$missing" "$good"
res ARBACE_FROZEN_JAR_URLS="$T/places.url" ARBACE_FROZEN_JAR_MIRROR="$T/goodmirror.git" -- crop_frozen_jar_published
[ $st = 0 ] && grep -q 'can be fetched (1 of 2 URLs)' "$T/out" && ok "6: published: the mirror and one URL" || no "6: published: status $st $(tr '\n' ' ' < "$T/out")"
res ARBACE_FROZEN_JAR_URLS="$T/places.url" ARBACE_FROZEN_JAR_MIRROR="$T/empty.git" -- crop_frozen_jar_published
[ $st = 1 ] && grep -q "^published: $mline: does not answer" "$T/out" && ok "6: published: fails on a mirror without it" || no "6: published (no mirror): status $st"
urls "$badu" "$good"
res ARBACE_FROZEN_JAR_URLS="$T/places.url" -- crop_frozen_jar_published
[ $st = 1 ] && grep -q "NOT the pin's" "$T/out" && ok "6: published: fails on a URL serving other bytes" || no "6: published (changed URL): status $st"

# 7. no java executed (case 1's trace)
if [ ${#trace[@]} = 0 ]; then if [ "${tracer:-0}" != 0 ]; then ok "7: under a tracer (pid $tracer): skipped, the audit traces the step"; else ok "7: no strace here: skipped"; fi
elif [ ! -s "$T/execve.log" ]; then no "7: no execve trace written"
elif grep -E 'execve\("[^"]*/java"' "$T/execve.log" > /dev/null; then no "7: java executed: $(grep -m1 -E 'execve\("[^"]*/java"' "$T/execve.log")"
else ok "7: no java among the $(grep -c 'execve(' "$T/execve.log") execve calls of case 1 (curl, git, sha256sum ...)"; fi

echo "frozen-jar-fetch-test: $n cases, $bad failing"
[ $bad = 0 ]
