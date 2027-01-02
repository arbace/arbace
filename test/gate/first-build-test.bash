#!/bin/bash
# The first build by its key (DH4, doc/DEFINITION-HASH-SURVEY.md §8, DHS11 (a); doc/go/BUILD.md, "The first build by its key"):
# bin/arbace-go's first_key, first_host, first_cacheable and build()'s choice of the way the namespaces are compiled, the real
# script (its copy, with the builds stubbed) in a fabricated checkout under $TMPDIR/first-build-test, a fake host executable
# (it answers the id-space probe and the closure's run, logging HOST_LOADS as RT.load would) and TamaGo directory. No build.
#   the key:   a change of the namespaces the first build compiles (c2j's, a namespace of the closure's none) leaves first_key
#              as it was while gate_key moves (the control: the edit is seen); the translators' load closure (j2g, the
#              analyzer, repr/go, arbace.build.go, the host's namespaces they require), goi's table by its content, jdk/edge.edn,
#              the Java API, the embedded crops' Go forms, the runtime, the build's scripts and libraries, overlay/go, the pins,
#              the roots, the embedded resource, Go's version and the hosts' bytes move it (D1 (b), review dh4-1220's H1); a crop's
#              files move neither; the same host named by ARBACE_HOST_EXE or J2G_GO_EXE keys once, a printer of other bytes moves
#              it (L1)
#   the store: a miss builds once and keeps ARBACE_GATE_EXES/first-KEY20 (key, closure, ARCH/arbace and its SHA-256, ARCH the host's), nothing
#              left in target/arbace-go (L4); a hit builds nothing and touches the entry (L3); an entry whose executable or key
#              file is damaged is built again (verified on read); fresh builds again; a key that moved during the build, or a
#              build that loaded a namespace the closure lacks, keeps nothing and uses target/arbace-go/first-host; two misses
#              at once build once; JRT_CONV and the other first_env_vars: the store neither read nor written (M1); a store that
#              cannot be written: a warning and a build used once (L4); a bad ARBACE_FIRST_BUILD stops the script (status 2)
#   the path:  first_cacheable holds for the shipped build on a host with id spaces, not with ARBACE_FIRST_BUILD=off, for a
#              variant, with j2g arguments, or on a host without id spaces; build() takes the one-run way on a host of the
#              checkout's runtime, the first build's way on another, the first program's own prepare with off (L3)
#   the guard: host_compile_unsourced names a loaded namespace no source directory has (a stale embedded copy, M2's sibling)
#   the gate:  --gate-build refuses an ARBACE_GATE_CACHE naming a first build's directory
# Failing first: run on a script without first_key (an older copy) it fails at once, building nothing; on dh4-1220's first
# script (dff1105c1) the closure's, the edge's and the Java API's probes, L1, M1 and L4 fail.
# Usage: test/gate/first-build-test.bash [ARBACE_GO]
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
ago=${1:-$here/bin/arbace-go}
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}
mkdir -p "$TMPDIR"
# the store's executable is the host's architecture's (amd64/ or arm64/), as the tools name it (bin/lib/host.bash's arbace_host_arch)
arch=$(root=$here; . "$here/bin/lib/host.bash" && arbace_host_arch) || exit 2
T=$TMPDIR/first-build-test
rm -rf "$T"; mkdir -p "$T"
fail=0
ok() { echo "ok   $*"; }
bad() { echo "FAIL $*"; fail=1; }
grep -q '^first_key() {' "$ago" && grep -q '^first_host() {' "$ago" \
  || { bad "$ago has no first_key or first_host (DH4)"; exit 1; }
. "$here/bin/lib/core/ask.bash" # out_lacks

r=$T/tree
mkdir -p "$r/bin" "$r/seed" "$r/.tmp" "$r/.git" "$T/goroot/bin" # (.git: queue 638, the libraries load in a checkout)
cp -r "$here/bin/lib" "$r/bin/lib"
cp "$ago" "$r/bin/arbace-go"
for f in j2g repr-go build-go jrt seed goi; do echo "# $f" > "$r/bin/$f"; chmod +x "$r/bin/$f"; done
mkdir -p "$T/ovl/runtime" "$T/ovl/reflect"; echo "echo $T/ovl/overlay.json" >> "$r/bin/jrt" # (bin/jrt overlay's answer: build() lists what is beside it)
echo pin > "$r/seed/arbace-seed-go.tar.xz.sha256"; echo pin > "$r/seed/goroot.sha256"
# one file at each path the cases edit
for f in arbace/walk.ae arbace/c2j/emit.ae arbace/j2g/main.ae arbace/j2g/dyn.ae arbace/classes/analyze.ae arbace/repr/go/print.ae \
         arbace/build/go.ae arbace/core.ae arbace/go/table.ae arbace/java/api/Clojure.ae arbace/lang/RT.ae arbace/lang/go/ns/core.ae \
         arbace/repr/js.ae go/arbace/jrt/x.ae go/arbace/js/x.ae go/arbace/py/x.ae jdk/forms/x.ae jdk/edge.edn jdk/provenance.edn \
         jdk/javac/forms/x.ae overlay/jdk/x.ae overlay/go/x.go x509roots/roots.ae scheme/psyntax/psyntax.pp.ae tamago/goroot/x.ae \
         tools/godump/x.go test/java-fixtures/forms/x.ae; do
  mkdir -p "$r/$(dirname "$f")"; echo "; $f" > "$r/$f"
done
echo go1.27.1 > "$T/goroot/VERSION"
# goi's table: its generator's product, made from arbace/go/table.ae here
cat > "$r/bin/goi" <<'EOS'
#!/bin/bash
# goi (stub): table --out DIR
[ "$1" = table ] && [ "$2" = --out ] || exit 1
mkdir -p "$3/go/arbace" && cp arbace/go/table.ae "$3/go/arbace/gotable.ae" && echo table-key > "$3/key"
EOS
chmod +x "$r/bin/goi"
# the host: answers first_cacheable's question (id spaces) as HOST_IDS says; the closure's run (require ...) logs HOST_LOADS to
# ARBACE_LOADED_LOG, as RT.load does (arbace/gone: a namespace of the host's own that the checkout has no source of)
cat > "$T/host" <<'EOS'
#!/bin/bash
case "$*" in
  *ID_SPACE*) printf '%s' "${HOST_IDS:-true}" ;;
  *"(require n)"*) [ -n "${ARBACE_LOADED_LOG:-}" ] || exit 1
                   printf '%s\n' ${HOST_LOADS:-arbace/j2g/main arbace/classes/analyze arbace/repr/go/print arbace/build/go arbace/core arbace/gone} >> "$ARBACE_LOADED_LOG" ;;
  *) exit 1 ;;
esac
EOS
chmod +x "$T/host"
export ARBACE_GOROOT=$T/goroot ARBACE_GATE_EXES=$T/exes J2G_GO_EXE=$T/host ARBACE_HOST_EXE=$T/host
unset ARBACE_GATE_CACHE ARBACE_FIRST_BUILD REPR_GO_EXE JRT_CONV J2G_SOURCES J2G_MISSING J2G_DEFAULT_SUID J2G_SPLIT J2G_SPLIT_BYTES \
      J2G_SPLIT_PKG_BYTES J2G_SPLIT_SHARD_METHODS ARBACE_PATH ARBACE_PATH_FIRST ARBACE_NO_AOT
export ARBACE_FIRST_BUILD=cache # the default is off until DH4's owed proofs pass (checked below, "the default")
fkey() { (cd "$r" && "$r/bin/arbace-go" --first-key 2>"$T/key.err"); }
gkey() { (cd "$r" && "$r/bin/arbace-go" --gate-key 2>"$T/key.err"); }

# ---- the key
F0=$(fkey); G0=$(gkey)
[[ $F0 =~ ^[0-9a-f]{64}$ ]] && ok "--first-key prints a 64-character key" || { bad "no key: $F0 $(cat "$T/key.err")"; exit 1; }
[ "$(fkey)" = "$F0" ] && ok "the key is stable" || bad "the key differs on a second computation"
# edit FILE, compute both keys, restore
probe() { local f=$1 k g; cp "$r/$f" "$T/saved"; echo ";; probe" >> "$r/$f"; k=$(fkey); g=$(gkey); cp "$T/saved" "$r/$f"; echo "$k $g"; }
# the namespaces the first build compiles (none of the closure's), j2g's namespaces it does not load (arbace/j2g/dyn.ae, not in
# HOST_LOADS), the test build's fixtures, javac's forms
for f in arbace/walk.ae arbace/c2j/emit.ae arbace/j2g/dyn.ae test/java-fixtures/forms/x.ae; do
  read -r k g <<< "$(probe "$f")"
  [ "$k" = "$F0" ] && [ "$g" != "$G0" ] && ok "$f: first_key unchanged, gate_key moved" \
    || bad "$f: first_key ${k:0:12} (was ${F0:0:12}), gate_key ${g:0:12} (was ${G0:0:12})"
done
# D1 (b): the translators' closure (j2g, the analyzer, repr/go, the build's printer, the host's namespaces they load), goi's
# table, the edge, the Java API, the embedded crops' Go forms (the program carries them)
for f in arbace/j2g/main.ae arbace/classes/analyze.ae arbace/repr/go/print.ae arbace/build/go.ae arbace/core.ae arbace/go/table.ae \
         jdk/edge.edn arbace/java/api/Clojure.ae go/arbace/py/x.ae \
         arbace/lang/RT.ae arbace/lang/go/ns/core.ae go/arbace/jrt/x.ae jdk/forms/x.ae overlay/jdk/x.ae overlay/go/x.go x509roots/roots.ae \
         scheme/psyntax/psyntax.pp.ae tamago/goroot/x.ae tools/godump/x.go bin/lib/program.bash bin/lib/go-build.bash bin/j2g bin/build-go \
         bin/repr-go bin/jrt bin/goi bin/seed seed/arbace-seed-go.tar.xz.sha256 seed/goroot.sha256; do
  read -r k g <<< "$(probe "$f")"
  [ "$k" != "$F0" ] && ok "$f: first_key moved" || bad "$f: first_key unchanged"
done
for f in arbace/repr/js.ae go/arbace/js/x.ae jdk/javac/forms/x.ae jdk/provenance.edn; do
  read -r k g <<< "$(probe "$f")"
  [ "$k" = "$F0" ] && [ "$g" = "$G0" ] && ok "$f (a crop's, javac's tool's or the forms' provenance): neither key moved" || bad "$f (a crop's): first ${k:0:12}, gate ${g:0:12}"
done
# a host-only namespace of the closure that the checkout comes to have: its source hashed
echo "; arbace/gone.ae" > "$r/arbace/gone.ae"
[ "$(fkey)" != "$F0" ] && ok "a closure's namespace the checkout comes to have (host-only before): first_key moved" || bad "arbace/gone.ae: first_key unchanged"
rm -f "$r/arbace/gone.ae"
# a closure that grows (the checkout's j2g requires one more namespace)
[ "$(HOST_LOADS="arbace/j2g/main arbace/j2g/dyn arbace/classes/analyze arbace/repr/go/print arbace/build/go arbace/core arbace/gone" fkey)" != "$F0" ] \
  && ok "a closure with one more namespace: first_key moved" || bad "a grown closure: first_key unchanged"
cp "$T/host" "$T/host.saved"; echo "# other bytes" >> "$T/host"
[ "$(fkey)" != "$F0" ] && ok "the host's bytes: first_key moved" || bad "the host's bytes: first_key unchanged"
cp "$T/host.saved" "$T/host"
# L1: one host by its bytes, whichever variable names it; a printer of other bytes moves the key, a copy of the host does not
[ "$(env -u ARBACE_HOST_EXE J2G_GO_EXE="$T/host" REPR_GO_EXE="$T/host" bash -c "cd '$r' && bin/arbace-go --first-key" 2>"$T/key.err")" = "$F0" ] \
  && ok "L1: J2G_GO_EXE alone (ARBACE_HOST_EXE unset) keys as ARBACE_HOST_EXE" || bad "L1: the same host keys twice"
cp "$T/host" "$T/host-copy"
[ "$(REPR_GO_EXE="$T/host-copy" fkey)" = "$F0" ] && ok "L1: a printer of the host's bytes (another path): first_key unchanged" \
  || bad "L1: a copy of the host as the printer moved the key"
echo "# other bytes" >> "$T/host-copy"
[ "$(REPR_GO_EXE="$T/host-copy" fkey)" != "$F0" ] && ok "a printer of other bytes (REPR_GO_EXE): first_key moved" \
  || bad "REPR_GO_EXE of other bytes: first_key unchanged"
echo go1.27.2 > "$T/goroot/VERSION"
[ "$(fkey)" != "$F0" ] && ok "Go's version: first_key moved" || bad "Go's version: first_key unchanged"
echo go1.27.1 > "$T/goroot/VERSION"
[ "$(fkey)" = "$F0" ] && ok "every probe restored: the key as at the start" || bad "the key did not come back"
K20=${F0:0:20}

# ---- the store: the builds stubbed (functions defined before the script's dispatch), first_host and first_cacheable
# called through two test entries
sed -i '/^case \${1:-} in$/i\
if [ "${1:-}" = --test-first-host ]; then\
build() { [ -n "${first_only:-}" ] || { echo "not a first build" >&2; return 1; }; [ -z "${BUILD_LOG:-}" ] || echo b >> "$BUILD_LOG"; [ -z "${ARBACE_LOADED_LOG:-}" ] || printf "%s\\n" arbace/j2g/main arbace/core ${EXTRA_LOAD:-} >> "$ARBACE_LOADED_LOG"; sleep "${BUILD_SLEEP:-0}"; [ -z "${CHANGE_DURING:-}" ] || echo ";; during" >> "$root/arbace/lang/RT.ae"; mkdir -p "$dir/$arches"; echo "first $(date +%s%N)" > "$dir/$arches/arbace"; chmod +x "$dir/$arches/arbace"; }\
first_exe=; first_host "$J2G_GO_EXE"; st=$?; echo "first_exe=$first_exe"; exit $st; fi\
if [ "${1:-}" = --test-first-cacheable ]; then variant=${TEST_VARIANT:-}; j2g_args=(${TEST_J2G_ARGS:-}); first_cacheable "$J2G_GO_EXE"; exit $?; fi\
if [ "${1:-}" = --test-build-path ]; then\
gocache_trim() { :; }; build_go_print_cache_trim() { :; }; image() { :; }; aot_key_write() { :; }; refused_stops() { :; }\
host_compiles() { [ "${HOST_SAME:-}" = 1 ]; }; host_compile() { echo "host_compile $1" >> "$PATH_LOG"; mkdir -p "$2"; }\
first_host() { echo first_host >> "$PATH_LOG"; first_exe=$dir/first-stub; }; prepare() { echo prepare >> "$PATH_LOG"; return 1; }\
arches=amd64 build; exit 0; fi' "$r/bin/arbace-go"
F0=$(fkey); K20=${F0:0:20} # the script is another file now
S=$ARBACE_GATE_EXES/first-$K20
run() { (cd "$r" && "$r/bin/arbace-go" --test-first-host > "$T/out" 2>&1; echo $? > "$T/status"); }
builds() { [ -f "$T/builds" ] && wc -l < "$T/builds" || echo 0; }
export BUILD_LOG=$T/builds

run
if [ "$(cat "$T/status")" = 0 ] && [ "$(builds)" = 1 ] && [ "$(cat "$S/key")" = "$F0" ] && [ -x "$S/$arch/arbace" ] \
   && [ "$(sha256sum < "$S/$arch/arbace" | cut -c1-64)" = "$(cat "$S/$arch/arbace.sha256")" ] && grep -qx "first_exe=$S/$arch/arbace" "$T/out" \
   && out_lacks '\.tmp\.' -- ls "$ARBACE_GATE_EXES"; then ok "a miss built once and kept first-KEY20 (key, executable, its SHA-256)"
else bad "a miss: status $(cat "$T/status"), builds $(builds), $(ls "$ARBACE_GATE_EXES" | tr '\n' ' '): $(tail -3 "$T/out")"; fi
exe0=$(cat "$S/$arch/arbace")

[ ! -e "$r/target/arbace-go/first-host" ] && [ ! -e "$r/target/arbace-go/$arch/arbace" ] && grep -qx arbace/j2g/main.ae "$S/closure" \
  && ok "L4: a kept miss leaves no executable in target/arbace-go; the entry records its closure" \
  || bad "L4: a kept miss left $(ls "$r/target/arbace-go" | tr '\n' ' ')"

touch -d '2 days ago' "$S"
run
if [ "$(cat "$T/status")" = 0 ] && [ "$(builds)" = 1 ] && grep -q "the first build: cached" "$T/out" && [ "$(cat "$S/$arch/arbace")" = "$exe0" ] \
   && grep -qx "first_exe=$S/$arch/arbace" "$T/out"; then ok "a hit built nothing and named the kept executable"
else bad "a hit: status $(cat "$T/status"), builds $(builds): $(tail -3 "$T/out")"; fi
[ $(( $(date +%s) - $(stat -c %Y "$S") )) -lt 3600 ] && ok "L3: a hit touched the entry (the prune's newest by use)" \
  || bad "L3: a hit left the entry's time $(stat -c %y "$S")"


echo "damaged" >> "$S/$arch/arbace"
run
if [ "$(cat "$T/status")" = 0 ] && [ "$(builds)" = 2 ] && grep -q "does not verify" "$T/out" \
   && [ "$(sha256sum < "$S/$arch/arbace" | cut -c1-64)" = "$(cat "$S/$arch/arbace.sha256")" ]; then ok "a damaged executable refused (its SHA-256) and built again"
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
   && out_lacks '\.tmp\.' -- ls "$ARBACE_GATE_EXES"; then ok "a key that moved during the build: nothing kept, target/arbace-go/first-host used"
else bad "a key that moved during the build: status $(cat "$T/status"), $(ls "$ARBACE_GATE_EXES" | tr '\n' ' '): $(tail -3 "$T/out")"; fi

echo ";; a runtime change" >> "$r/arbace/lang/RT.ae"
k=$(fkey); run
[ "$(cat "$T/status")" = 0 ] && [ "$(builds)" = 6 ] && [ -x "$ARBACE_GATE_EXES/first-${k:0:20}/$arch/arbace" ] && [ -x "$S/$arch/arbace" ] \
  && ok "a runtime change: a miss at its own key, the other key's entry kept" || bad "a runtime change: status $(cat "$T/status"), builds $(builds)"
cp "$T/rt.saved" "$r/arbace/lang/RT.ae"

# M1: with a variable of first_env_vars set the store is neither read nor written
exe0=$(cat "$S/$arch/arbace")
for v in JRT_CONV J2G_SOURCES J2G_DEFAULT_SUID J2G_SPLIT ARBACE_PATH ARBACE_NO_AOT; do
  n0=$(builds); ( export "$v=x"; run )
  if [ "$(cat "$T/status")" = 0 ] && [ "$(builds)" = $((n0 + 1)) ] && grep -q "neither read nor written ($v set" "$T/out" \
     && [ "$(cat "$S/$arch/arbace")" = "$exe0" ] && grep -qx "first_exe=$r/target/arbace-go/first-host" "$T/out"; then
    ok "M1: $v set: built here and used once, the entry neither read nor replaced"
  else bad "M1: $v set: status $(cat "$T/status"), builds $(builds) (was $n0): $(tail -3 "$T/out")"; fi
done

# a build that loads a namespace the key's closure lacks (a run-time require): kept nowhere
n0=$(builds); ( export EXTRA_LOAD=arbace/j2g/dyn ARBACE_FIRST_BUILD=fresh; run )
if [ "$(cat "$T/status")" = 0 ] && [ "$(builds)" = $((n0 + 1)) ] && grep -q "loaded what its key's closure lacks (arbace/j2g/dyn.ae)" "$T/out" \
   && grep -qx "first_exe=$r/target/arbace-go/first-host" "$T/out" && out_lacks '\.tmp\.' -- ls "$ARBACE_GATE_EXES"; then
  ok "a build that loaded beyond the closure (arbace/j2g/dyn): not kept, target/arbace-go/first-host used"
else bad "a load beyond the closure: status $(cat "$T/status"): $(tail -3 "$T/out")"; fi

# L4: a store that cannot be written (its directory under a file): a warning, the build goes on
: > "$T/a-file"
n0=$(builds); ( export ARBACE_GATE_EXES=$T/a-file/exes; run )
[ "$(cat "$T/status")" = 0 ] && [ "$(builds)" = $((n0 + 1)) ] && grep -q "cannot be written" "$T/out" \
  && grep -qx "first_exe=$r/target/arbace-go/first-host" "$T/out" && ok "L4: a store that cannot be written: a warning, built and used once" \
  || bad "L4: an unwritable store: status $(cat "$T/status"): $(tail -3 "$T/out")"

rm -rf "${S:?}"; rm -f "$T/builds"
( cd "$r" && BUILD_SLEEP=0.4 "$r/bin/arbace-go" --test-first-host > "$T/c1.out" 2>&1; echo $? > "$T/c1.status" ) &
( cd "$r" && BUILD_SLEEP=0.4 "$r/bin/arbace-go" --test-first-host > "$T/c2.out" 2>&1; echo $? > "$T/c2.status" ) &
wait
[ "$(cat "$T/c1.status") $(cat "$T/c2.status")" = "0 0" ] && [ "$(builds)" = 1 ] && grep -q cached "$T/c1.out" "$T/c2.out" \
  && out_lacks '\.tmp\.' -- ls "$ARBACE_GATE_EXES" && ok "two misses at once: both 0, one build, the second a hit" \
  || bad "two misses at once: $(cat "$T/c1.status") $(cat "$T/c2.status"), builds $(builds)"

# ---- the path
cac() { (cd "$r" && env "$@" "$r/bin/arbace-go" --test-first-cacheable > "$T/out" 2>&1; echo $?); }
[ "$(cac X=1)" = 0 ] && ok "first_cacheable: the shipped build on a host with id spaces" || bad "first_cacheable refused the shipped build"
[ "$(cac ARBACE_FIRST_BUILD=fresh)" = 0 ] && ok "first_cacheable: fresh" || bad "first_cacheable refused fresh"
[ "$(cac -u ARBACE_FIRST_BUILD)" = 1 ] && ok "first_cacheable: not by default (off until the owed proofs pass)" || bad "first_cacheable by default"
[ "$(cac ARBACE_FIRST_BUILD=off)" = 1 ] && ok "first_cacheable: not with ARBACE_FIRST_BUILD=off" || bad "first_cacheable with off"
[ "$(cac TEST_VARIANT=-tests)" = 1 ] && ok "first_cacheable: not for a variant" || bad "first_cacheable for a variant"
[ "$(cac TEST_J2G_ARGS='--input x')" = 1 ] && ok "first_cacheable: not with j2g's arguments" || bad "first_cacheable with j2g's arguments"
[ "$(cac HOST_IDS=false)" = 1 ] && ok "first_cacheable: not on a host without id spaces" || bad "first_cacheable on a host without id spaces"

# L3: build()'s ways, in its order: the one run on a host of the checkout's runtime (before the first build's way), the first
# build's on another, the first program's own prepare with ARBACE_FIRST_BUILD=off
bp() { rm -f "$T/path"; (cd "$r" && env PATH_LOG="$T/path" "$@" "$r/bin/arbace-go" --test-build-path > "$T/out" 2>&1); tr '\n' ' ' < "$T/path" 2>"$T/key.err"; }
p=$(bp HOST_SAME=1); [ "$p" = "host_compile $T/host " ] && ok "build(): a host of the checkout's runtime compiles the namespaces itself (no first build)" \
  || bad "build() on a host of the checkout's runtime: $p"
p=$(bp HOST_SAME=0); [ "$p" = "first_host host_compile $r/target/arbace-go/first-stub " ] && ok "build(): another host's runtime: the first build compiles them" \
  || bad "build() on another runtime's host: $p"
p=$(bp HOST_SAME=0 ARBACE_FIRST_BUILD=off); [ "$p" = "prepare " ] && ok "build(): ARBACE_FIRST_BUILD=off: the first program's own prepare (the build before DH4)" \
  || bad "build() with off: $p"

# ---- the guard: a namespace loaded from no source directory (the host's embedded copy)
mkdir -p "$T/src1/arbace" "$T/src2/arbace/x"; : > "$T/src1/arbace/a.ae"; : > "$T/src2/arbace/x/b.clj"
printf '%s\n' arbace/a arbace/x/b arbace/gone arbace/a > "$T/loads"
u=$(root=$r bash -c ". '$r/bin/lib/program.bash' && host_compile_unsourced '$T/loads' '$T/src1' '$T/src2'" 2>&1)
[ "$u" = arbace/gone ] && ok "host_compile_unsourced: names the namespace no source directory has" || bad "host_compile_unsourced: '$u'"

# ---- the clean run's cold comparison (bin/gate's clean_cold_compare): equal aot/ trees pass, a difference fails, others pass
gate=$(dirname "$ago")/gate
[ -f "$gate" ] || gate=$here/bin/gate
sed -n '/^clean_cold_compare() {/,/^}/p' "$gate" > "$T/ccc.bash"
if [ -s "$T/ccc.bash" ]; then
  K=0123456789abcdef0123
  for d in new kept; do mkdir -p "$T/cc/$d/$K/amd64/aot/arbace" "$T/cc/$d/first-x/amd64"; echo "(class)" > "$T/cc/$d/$K/amd64/aot/arbace/a.ae"; done
  ccc() { bash -c ". '$T/ccc.bash'; clean_cold_compare \"\$@\"" _ "$@" > "$T/ccc.out" 2>&1; echo $?; }
  [ "$(ccc "$T/cc/new/$K" "$T/cc/kept/$K" "$T/ccc.diff")" = 0 ] && grep -q "as the kept build's" "$T/ccc.out" \
    && ok "the cold comparison: equal compiled namespaces pass" || bad "the cold comparison of equal trees: $(cat "$T/ccc.out")"
  echo "(other)" > "$T/cc/kept/$K/amd64/aot/arbace/a.ae"
  [ "$(ccc "$T/cc/new/$K" "$T/cc/kept/$K" "$T/ccc.diff")" = 1 ] && grep -q "cold comparison FAILED" "$T/ccc.out" && grep -q a.ae "$T/ccc.diff" \
    && ok "the cold comparison: a difference fails and is written down" || bad "the cold comparison of different trees: $(cat "$T/ccc.out")"
  [ "$(ccc "$T/cc/new/first-x" "$T/cc/kept/first-x" "$T/ccc.diff")" = 0 ] && ok "the cold comparison: a first build's directory is not compared" \
    || bad "the cold comparison of first-x: $(cat "$T/ccc.out")"
else bad "no clean_cold_compare in $gate"; fi

# ---- the gate: a first build's directory is no gate build's to replace
mkdir -p "$T/gc/amd64"
(cd "$r" && env -u J2G_GO_EXE ARBACE_GATE_CACHE="$S" "$r/bin/arbace-go" --gate-build > "$T/out" 2>&1; echo $? > "$T/status")
[ "$(cat "$T/status")" != 0 ] && grep -q "not removed" "$T/out" && [ -x "$S/$arch/arbace" ] \
  && ok "--gate-build refuses ARBACE_GATE_CACHE=first-KEY20 and keeps it" || bad "--gate-build with a first build's directory: status $(cat "$T/status")"

[ $fail = 0 ] && rm -rf "$T"
exit $fail
