#!/bin/bash
# The first build by its key (DH4, doc/DEFINITION-HASH-SURVEY.md §8, DHS11 (a); doc/go/BUILD.md, "The first build by its key"):
# bin/arbace-go's first_key, first_host and first_cacheable, the real script (its copy, with the builds stubbed) in a
# fabricated checkout under $TMPDIR/first-build-test, a fake host executable and TamaGo directory. No build.
#   the key:   a change of namespaces alone (a tool's, c2j's, j2g's, a crop's) or of j2g's edge leaves first_key as it was
#              while gate_key moves (the control: the edit is seen); the runtime (arbace/lang, jrt's Go forms, the JDK's
#              forms, overlay/jdk), the build's scripts and libraries, overlay/go, the pins, the roots, the embedded
#              resource, goi's table's inputs, Go's version and the host's bytes move it; a crop's files move neither
#   the store: a miss builds once and keeps ARBACE_GATE_EXES/first-KEY20 (key, amd64/arbace and its SHA-256); a hit builds
#              nothing; an entry whose executable or key file is damaged is built again (verified on read); fresh
#              builds again; a key that moved during the build keeps nothing and uses target/arbace-go/first-host;
#              two misses at once build once; a bad ARBACE_FIRST_BUILD stops the script (status 2)
#   the path:  first_cacheable holds for the shipped build on a host with id spaces, not with ARBACE_FIRST_BUILD=off,
#              for a variant, with j2g arguments, or on a host without id spaces
#   the gate:  --gate-build refuses an ARBACE_GATE_CACHE naming a first build's directory
# Failing first: run on a script without first_key (an older copy) it fails at once, building nothing.
# Usage: test/gate/first-build-test.bash [ARBACE_GO]
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
ago=${1:-$here/bin/arbace-go}
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}
mkdir -p "$TMPDIR"
T=$TMPDIR/first-build-test
rm -rf "$T"; mkdir -p "$T"
fail=0
ok() { echo "ok   $*"; }
bad() { echo "FAIL $*"; fail=1; }
grep -q '^first_key() {' "$ago" && grep -q '^first_host() {' "$ago" \
  || { bad "$ago has no first_key or first_host (DH4)"; exit 1; }

r=$T/tree
mkdir -p "$r/bin" "$r/seed" "$r/.tmp" "$r/.git" "$T/goroot/bin" # (.git: queue 638, the libraries load in a checkout)
cp -r "$here/bin/lib" "$r/bin/lib"
cp "$ago" "$r/bin/arbace-go"
for f in j2g repr-go build-go jrt seed goi; do echo "# $f" > "$r/bin/$f"; done
echo pin > "$r/seed/arbace-seed-go.tar.xz.sha256"; echo pin > "$r/seed/goroot.sha256"
# one file at each path the cases edit
for f in arbace/walk.ae arbace/c2j/emit.ae arbace/j2g/main.ae arbace/go/table.ae arbace/lang/RT.ae arbace/lang/go/ns/core.ae \
         arbace/repr/js.ae go/arbace/jrt/x.ae go/arbace/js/x.ae go/arbace/py/x.ae jdk/forms/x.ae jdk/edge.edn jdk/provenance.edn \
         overlay/jdk/x.ae overlay/go/x.go x509roots/roots.ae scheme/psyntax/psyntax.pp.ae tamago/goroot/x.ae tools/godump/x.go \
         test/java-fixtures/forms/x.ae; do
  mkdir -p "$r/$(dirname "$f")"; echo "; $f" > "$r/$f"
done
echo go1.27.1 > "$T/goroot/VERSION"
# the host: answers first_cacheable's question (id spaces) as HOST_IDS says
cat > "$T/host" <<'EOS'
#!/bin/bash
case "$*" in *ID_SPACE*) printf '%s' "${HOST_IDS:-true}" ;; *) exit 1 ;; esac
EOS
chmod +x "$T/host"
export ARBACE_GOROOT=$T/goroot ARBACE_GATE_EXES=$T/exes J2G_GO_EXE=$T/host
unset ARBACE_GATE_CACHE ARBACE_HOST_EXE ARBACE_FIRST_BUILD
fkey() { (cd "$r" && "$r/bin/arbace-go" --first-key 2>"$T/key.err"); }
gkey() { (cd "$r" && "$r/bin/arbace-go" --gate-key 2>"$T/key.err"); }

# ---- the key
F0=$(fkey); G0=$(gkey)
[[ $F0 =~ ^[0-9a-f]{64}$ ]] && ok "--first-key prints a 64-character key" || { bad "no key: $F0 $(cat "$T/key.err")"; exit 1; }
[ "$(fkey)" = "$F0" ] && ok "the key is stable" || bad "the key differs on a second computation"
# edit FILE, compute both keys, restore
probe() { local f=$1 k g; cp "$r/$f" "$T/saved"; echo ";; probe" >> "$r/$f"; k=$(fkey); g=$(gkey); cp "$T/saved" "$r/$f"; echo "$k $g"; }
for f in arbace/walk.ae arbace/c2j/emit.ae arbace/j2g/main.ae arbace/go/table.ae jdk/edge.edn test/java-fixtures/forms/x.ae; do
  read -r k g <<< "$(probe "$f")"
  [ "$k" = "$F0" ] && [ "$g" != "$G0" ] && ok "$f: first_key unchanged, gate_key moved" \
    || bad "$f: first_key ${k:0:12} (was ${F0:0:12}), gate_key ${g:0:12} (was ${G0:0:12})"
done
for f in arbace/lang/RT.ae arbace/lang/go/ns/core.ae go/arbace/jrt/x.ae jdk/forms/x.ae overlay/jdk/x.ae overlay/go/x.go x509roots/roots.ae \
         scheme/psyntax/psyntax.pp.ae tamago/goroot/x.ae tools/godump/x.go bin/lib/program.bash bin/lib/go-build.bash bin/j2g bin/build-go \
         bin/repr-go bin/jrt bin/goi bin/seed seed/arbace-seed-go.tar.xz.sha256 seed/goroot.sha256; do
  read -r k g <<< "$(probe "$f")"
  [ "$k" != "$F0" ] && ok "$f: first_key moved" || bad "$f: first_key unchanged"
done
for f in arbace/repr/js.ae go/arbace/js/x.ae; do
  read -r k g <<< "$(probe "$f")"
  [ "$k" = "$F0" ] && [ "$g" = "$G0" ] && ok "$f (a crop's): neither key moved" || bad "$f (a crop's): first ${k:0:12}, gate ${g:0:12}"
done
read -r k g <<< "$(probe go/arbace/py/x.ae)"
[ "$k" = "$F0" ] && [ "$g" != "$G0" ] && ok "go/arbace/py/x.ae (an embedded crop's Go forms, out of the runtime key): first_key unchanged" \
  || bad "go/arbace/py/x.ae: first ${k:0:12}, gate ${g:0:12}"
cp "$T/host" "$T/host.saved"; echo "# other bytes" >> "$T/host"
[ "$(fkey)" != "$F0" ] && ok "the host's bytes: first_key moved" || bad "the host's bytes: first_key unchanged"
cp "$T/host.saved" "$T/host"
echo go1.27.2 > "$T/goroot/VERSION"
[ "$(fkey)" != "$F0" ] && ok "Go's version: first_key moved" || bad "Go's version: first_key unchanged"
echo go1.27.1 > "$T/goroot/VERSION"
[ "$(fkey)" = "$F0" ] && ok "every probe restored: the key as at the start" || bad "the key did not come back"
K20=${F0:0:20}

# ---- the store: the builds stubbed (functions defined before the script's dispatch), first_host and first_cacheable
# called through two test entries
sed -i '/^case \${1:-} in$/i\
build() { [ -n "${first_only:-}" ] || { echo "not a first build" >&2; return 1; }; [ -z "${BUILD_LOG:-}" ] || echo b >> "$BUILD_LOG"; sleep "${BUILD_SLEEP:-0}"; [ -z "${CHANGE_DURING:-}" ] || echo ";; during" >> "$root/arbace/lang/RT.ae"; mkdir -p "$dir/$arches"; echo "first $(date +%s%N)" > "$dir/$arches/arbace"; chmod +x "$dir/$arches/arbace"; }\
if [ "${1:-}" = --test-first-host ]; then first_exe=; first_host "$J2G_GO_EXE"; st=$?; echo "first_exe=$first_exe"; exit $st; fi\
if [ "${1:-}" = --test-first-cacheable ]; then variant=${TEST_VARIANT:-}; j2g_args=(${TEST_J2G_ARGS:-}); first_cacheable "$J2G_GO_EXE"; exit $?; fi' "$r/bin/arbace-go"
F0=$(fkey); K20=${F0:0:20} # the script is another file now
S=$ARBACE_GATE_EXES/first-$K20
run() { (cd "$r" && "$r/bin/arbace-go" --test-first-host > "$T/out" 2>&1; echo $? > "$T/status"); }
builds() { [ -f "$T/builds" ] && wc -l < "$T/builds" || echo 0; }
export BUILD_LOG=$T/builds

run
if [ "$(cat "$T/status")" = 0 ] && [ "$(builds)" = 1 ] && [ "$(cat "$S/key")" = "$F0" ] && [ -x "$S/amd64/arbace" ] \
   && [ "$(sha256sum < "$S/amd64/arbace" | cut -c1-64)" = "$(cat "$S/amd64/arbace.sha256")" ] && grep -qx "first_exe=$S/amd64/arbace" "$T/out" \
   && ! ls "$ARBACE_GATE_EXES" | grep -q '\.tmp\.'; then ok "a miss built once and kept first-KEY20 (key, executable, its SHA-256)"
else bad "a miss: status $(cat "$T/status"), builds $(builds), $(ls "$ARBACE_GATE_EXES" | tr '\n' ' '): $(tail -3 "$T/out")"; fi
exe0=$(cat "$S/amd64/arbace")

run
if [ "$(cat "$T/status")" = 0 ] && [ "$(builds)" = 1 ] && grep -q "the first build: cached" "$T/out" && [ "$(cat "$S/amd64/arbace")" = "$exe0" ] \
   && grep -qx "first_exe=$S/amd64/arbace" "$T/out"; then ok "a hit built nothing and named the kept executable"
else bad "a hit: status $(cat "$T/status"), builds $(builds): $(tail -3 "$T/out")"; fi

echo "damaged" >> "$S/amd64/arbace"
run
if [ "$(cat "$T/status")" = 0 ] && [ "$(builds)" = 2 ] && grep -q "does not verify" "$T/out" \
   && [ "$(sha256sum < "$S/amd64/arbace" | cut -c1-64)" = "$(cat "$S/amd64/arbace.sha256")" ]; then ok "a damaged executable refused (its SHA-256) and built again"
else bad "a damaged executable: status $(cat "$T/status"), builds $(builds): $(tail -3 "$T/out")"; fi

echo 0000 > "$S/key"
run
[ "$(cat "$T/status")" = 0 ] && [ "$(builds)" = 3 ] && grep -q "does not verify" "$T/out" && [ "$(cat "$S/key")" = "$F0" ] \
  && ok "a wrong key file refused and built again" || bad "a wrong key file: status $(cat "$T/status"), builds $(builds)"

( export ARBACE_FIRST_BUILD=fresh; run )
[ "$(cat "$T/status")" = 0 ] && [ "$(builds)" = 4 ] && ! grep -q cached "$T/out" && [ "$(cat "$S/key")" = "$F0" ] \
  && ok "ARBACE_FIRST_BUILD=fresh built again over a valid entry" || bad "fresh: status $(cat "$T/status"), builds $(builds)"

( export ARBACE_FIRST_BUILD=sometimes; run )
[ "$(cat "$T/status")" = 2 ] && grep -q "cache, fresh or off" "$T/out" && [ "$(builds)" = 4 ] \
  && ok "a bad ARBACE_FIRST_BUILD stops the script (status 2)" || bad "a bad ARBACE_FIRST_BUILD: status $(cat "$T/status")"

cp "$r/arbace/lang/RT.ae" "$T/rt.saved"
( export CHANGE_DURING=1 ARBACE_FIRST_BUILD=fresh; run )
k=$(fkey); cp "$T/rt.saved" "$r/arbace/lang/RT.ae"
if [ "$(cat "$T/status")" = 0 ] && [ "$(builds)" = 5 ] && grep -q "inputs changed during the build: not kept" "$T/out" \
   && grep -qx "first_exe=$r/target/arbace-go/first-host" "$T/out" && [ ! -e "$ARBACE_GATE_EXES/first-${k:0:20}" ] \
   && ! ls "$ARBACE_GATE_EXES" | grep -q '\.tmp\.'; then ok "a key that moved during the build: nothing kept, target/arbace-go/first-host used"
else bad "a key that moved during the build: status $(cat "$T/status"), $(ls "$ARBACE_GATE_EXES" | tr '\n' ' '): $(tail -3 "$T/out")"; fi

echo ";; a runtime change" >> "$r/arbace/lang/RT.ae"
k=$(fkey); run
[ "$(cat "$T/status")" = 0 ] && [ "$(builds)" = 6 ] && [ -x "$ARBACE_GATE_EXES/first-${k:0:20}/amd64/arbace" ] && [ -x "$S/amd64/arbace" ] \
  && ok "a runtime change: a miss at its own key, the other key's entry kept" || bad "a runtime change: status $(cat "$T/status"), builds $(builds)"
cp "$T/rt.saved" "$r/arbace/lang/RT.ae"

rm -rf "${S:?}"; rm -f "$T/builds"
( cd "$r" && BUILD_SLEEP=0.4 "$r/bin/arbace-go" --test-first-host > "$T/c1.out" 2>&1; echo $? > "$T/c1.status" ) &
( cd "$r" && BUILD_SLEEP=0.4 "$r/bin/arbace-go" --test-first-host > "$T/c2.out" 2>&1; echo $? > "$T/c2.status" ) &
wait
[ "$(cat "$T/c1.status") $(cat "$T/c2.status")" = "0 0" ] && [ "$(builds)" = 1 ] && grep -q cached "$T/c1.out" "$T/c2.out" \
  && ! ls "$ARBACE_GATE_EXES" | grep -q '\.tmp\.' && ok "two misses at once: both 0, one build, the second a hit" \
  || bad "two misses at once: $(cat "$T/c1.status") $(cat "$T/c2.status"), builds $(builds)"

# ---- the path
cac() { (cd "$r" && env "$@" "$r/bin/arbace-go" --test-first-cacheable > "$T/out" 2>&1; echo $?); }
[ "$(cac X=1)" = 0 ] && ok "first_cacheable: the shipped build on a host with id spaces" || bad "first_cacheable refused the shipped build"
[ "$(cac ARBACE_FIRST_BUILD=fresh)" = 0 ] && ok "first_cacheable: fresh" || bad "first_cacheable refused fresh"
[ "$(cac ARBACE_FIRST_BUILD=off)" = 1 ] && ok "first_cacheable: not with ARBACE_FIRST_BUILD=off" || bad "first_cacheable with off"
[ "$(cac TEST_VARIANT=-tests)" = 1 ] && ok "first_cacheable: not for a variant" || bad "first_cacheable for a variant"
[ "$(cac TEST_J2G_ARGS='--input x')" = 1 ] && ok "first_cacheable: not with j2g's arguments" || bad "first_cacheable with j2g's arguments"
[ "$(cac HOST_IDS=false)" = 1 ] && ok "first_cacheable: not on a host without id spaces" || bad "first_cacheable on a host without id spaces"

# ---- the gate: a first build's directory is no gate build's to replace
mkdir -p "$T/gc/amd64"
(cd "$r" && ARBACE_GATE_CACHE=$S "$r/bin/arbace-go" --gate-build > "$T/out" 2>&1; echo $? > "$T/status")
[ "$(cat "$T/status")" != 0 ] && grep -q "not removed" "$T/out" && [ -x "$S/amd64/arbace" ] \
  && ok "--gate-build refuses ARBACE_GATE_CACHE=first-KEY20 and keeps it" || bad "--gate-build with a first build's directory: status $(cat "$T/status")"

[ $fail = 0 ] && rm -rf "$T"
exit $fail
