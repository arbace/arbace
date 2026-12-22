#!/bin/bash
# test/java/core-read-test.bash [ROOT]: review 776's M1 and M2 (queue 738's native read at the core level, bin/java-check's
# JAVA_CHECK_CORE_READ): the read's key moves with the tools' host executable's content and the platform's class files' (not
# their paths), and with a test's frameworks' source trees (fw_key); and --record at the core level refuses
# a native read. ROOT holds bin/ and test/ (default the checkout this script is in). Runs no test: bin/java-check
# --core-read-key over a fabricated host and platform, fw_key extracted by sed (not retyped), and the --record guard with an
# executable that is a stub (the guard refuses before any run). PASS/FAIL, exit 0/1.
set -u
R=${1:-$(cd "$(dirname "$0")/../.." && pwd)}
TMPDIR=${TMPDIR:-$R/.tmp/tmp}; mkdir -p "$TMPDIR"
T=$TMPDIR/core-read.$$
mkdir -p "$T"; trap 'rm -rf "$T"' EXIT
fails=0 n=0
ok() { n=$((n + 1)); echo "ok   $1"; }
bad() { n=$((n + 1)); echo "FAIL $1"; fails=$((fails + 1)); }

# the key over a host and a platform of our own
printf '#!/bin/sh\nexit 0\n' > "$T/host"; chmod +x "$T/host"
mkdir -p "$T/plat/m.one/p" "$T/plat2"
printf 'class bytes one' > "$T/plat/m.one/p/A.class"; printf 'not a class' > "$T/plat/m.one/p/notes.txt"
key() { ARBACE_HOST_EXE=$T/host REPR_JAVA_PLATFORM=$1 "$R/bin/java-check" --core-read-key 2> "$T/err"; }
k0=$(key "$T/plat") || bad "the key: $(head -1 "$T/err")"
k1=$(key "$T/plat")
[ -n "$k0" ] && [ "$k0" = "$k1" ] && ok "the key is stable: $k0" || bad "the key twice: '$k0', '$k1'"
printf 'class bytes two' > "$T/plat/m.one/p/A.class"
k2=$(key "$T/plat")
[ "$k2" != "$k0" ] && ok "a changed platform class file moves the key (the same path)" || bad "a changed class file: the key stayed $k2"
printf 'class bytes one' > "$T/plat/m.one/p/A.class"
printf 'other notes' > "$T/plat/m.one/p/notes.txt"
k3=$(key "$T/plat")
[ "$k3" = "$k0" ] && ok "a file not a class file leaves it" || bad "a non-class file moved the key: $k3"
cp -r "$T/plat/m.one" "$T/plat2/"; ln -s "$T/plat2/m.one" "$T/plat3"; mkdir -p "$T/linked"; ln -s "$T/plat2/m.one" "$T/linked/m.one"
k4=$(key "$T/linked")
[ "$k4" = "$k0" ] && ok "a tree of links to the same files: the same key (content, not path)" || bad "a linked tree: $k4, not $k0"
printf '#!/bin/sh\nexit 1\n' > "$T/host"
k5=$(key "$T/plat")
[ "$k5" != "$k0" ] && ok "a changed host executable moves the key" || bad "a changed host: the key stayed $k5"
k6=$(ARBACE_HOST_EXE=$T/host REPR_JAVA_PLATFORM= "$R/bin/java-check" --core-read-key 2> /dev/null)
case $k6 in *" platform pack") ok "no platform: the pack ($k6)" ;; *) bad "no platform: '$k6'" ;; esac
ARBACE_HOST_EXE=$T/host REPR_JAVA_PLATFORM=$T/none "$R/bin/java-check" --core-read-key > /dev/null 2>&1 \
  && bad "a missing platform directory gave a key" || ok "a missing platform directory refused"

# fw_key: a world's source tree by content (extracted by sed, not retyped), over a root of our own
sed -n '/^fw_key() {$/,/^}$/p' "$R/bin/java-check" > "$T/fns.bash"; . "$T/fns.bash"
root=$T/froot; mkdir -p "$root/test/java/frameworks" "$root/.tmp/java-frameworks/src/testng/org"
cp "$R/test/java/frameworks/frameworks.edn" "$root/test/java/frameworks/"
printf 'class T {}' > "$root/.tmp/java-frameworks/src/testng/org/T.java"
f0=$(fw_key testng); f1=$(fw_key testng)
printf '%s\n' "$f0" | grep -q '{:id "testng"' && [ "$f0" = "$f1" ] && ok "fw_key testng: its entry and its tree, stable" || bad "fw_key testng: '$f0'"
printf 'class T { int x; }' > "$root/.tmp/java-frameworks/src/testng/org/T.java"
f2=$(fw_key testng)
[ "$f2" != "$f0" ] && ok "a changed framework source moves fw_key" || bad "a changed framework source: fw_key stayed"
printf '%s\n' "$(fw_key junit5)" | grep -q '{:id "testng"' && bad "fw_key junit5 holds testng's entry" || ok "fw_key junit5: its own entry only"
root=$R

# M2: --record at the core level with a native read refused before any run (status 2, the reason named). Run on a scratch
# root (review 776's follow-up: a java-check without the guard wrote the checkout's check-core.edn): bin/java-check copied,
# test/java's records copied, every other entry a link to ROOT's, so whatever the script writes under its root lands in the
# scratch; ROOT's records hashed before and after, and restored if they changed
S=$T/root; mkdir -p "$S/bin" "$S/test/java"
for e in "$R"/*; do b=${e##*/}; case $b in bin|test) ;; *) [ -e "$e" ] && ln -s "$e" "$S/$b" ;; esac; done
for e in "$R"/bin/*; do [ "${e##*/}" = java-check ] || ln -s "$e" "$S/bin/${e##*/}"; done
cp "$R/bin/java-check" "$S/bin/java-check"
for e in "$R"/test/*; do [ "${e##*/}" = java ] || ln -s "$e" "$S/test/${e##*/}"; done
for e in "$R"/test/java/*; do case ${e##*/} in *.edn) cp "$e" "$S/test/java/" ;; *) ln -s "$e" "$S/test/java/${e##*/}" ;; esac; done
[ -e "$R/VERSION" ] || : > "$S/VERSION"
recs() { (cd "$R/test/java" && sha256sum ./*.edn); }
recs > "$T/recs.before"; mkdir -p "$T/recs"; cp "$R"/test/java/*.edn "$T/recs/"
mkdir -p "$T/work"
out=$(JAVA_CHECK_WORK=$T/work JAVA_CHECK_EXE=$T/host JAVA_CHECK_CORE_READ=native timeout 600 \
      "$S/bin/java-check" --levels core --record 2>&1); st=$?
if [ "$st" = 2 ] && printf '%s\n' "$out" | grep -q 'JAVA_CHECK_CORE_READ=native: the native read.s forms are never recorded'; then
  ok "--record with JAVA_CHECK_CORE_READ refused (status 2)"
else bad "--record with JAVA_CHECK_CORE_READ: status $st, $(printf '%s\n' "$out" | tail -1)"; fi
if cmp -s "$T/recs.before" <(recs); then ok "ROOT's records untouched"
else bad "ROOT's records changed (restored): $(diff "$T/recs.before" <(recs) | grep '^>' | tr '\n' ' ')"; cp "$T"/recs/*.edn "$R/test/java/"; fi
cmp -s "$R/test/java/check-core.edn" "$S/test/java/check-core.edn" \
  || echo "note the scratch's check-core.edn was written (a script without the guard ran on): ROOT's was not"

echo "core-read-test: $n checks, $fails failed"
[ "$fails" = 0 ]
