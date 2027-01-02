#!/bin/bash
# bin/arbace-go --gate-build, the real script (not an extracted function) under its own set -uo pipefail,
# in a fabricated checkout under $TMPDIR/gate-build-test with a fake TamaGo directory: a hit at the key
# (also --check-cached) succeeds; a miss never removes the directory of another key, javac's tool's or the
# executables' root (GTS121); a failed build leaves the directory it was to replace (GTS126). No build.
# Usage: test/gate/gate-build-test.bash
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}
mkdir -p "$TMPDIR"
T=$TMPDIR/gate-build-test
rm -rf "$T"; mkdir -p "$T"
fail=0
ok() { echo "ok   $*"; }
bad() { echo "FAIL $*"; fail=1; }

r=$T/tree
# (every directory and file the keys hash: one that is missing is no key, fail-open-keys-test)
mkdir -p "$r/bin" "$r/seed" "$r/arbace/lang" "$r/go" "$r/overlay/jdk" "$r/jdk" "$r/x509roots" "$r/test/java-fixtures" "$r/tools/covsubset/hook" \
  "$r/tamago/goroot" "$r/tools/godump" "$r/scheme/psyntax" "$T/goroot/bin" "$T/goroot/src/runtime" "$r/.tmp" "$r/.git" # (.git: queue 638, the libraries load in a checkout)
cp -r "$here/bin/lib" "$r/bin/lib"
cp "$here/bin/arbace-go" "$r/bin/"
for f in j2g repr-go build-go jrt seed goi; do : > "$r/bin/$f"; done
: > "$r/seed/arbace-seed-go.tar.xz.sha256"
: > "$r/tools/covsubset/hook/cover.go"
: > "$r/scheme/psyntax/psyntax.pp.ae" # (the program's embedded resource gate_key hashes, bin/lib/version.bash's arbace_embedded_resources)
echo go1.27.1 > "$T/goroot/VERSION"; echo 'package runtime' > "$T/goroot/src/runtime/x.go"
# (the toolchain a miss requires, seed-audit-1223: the fabricated one pinned)
echo "$(root=$r bash -c ". '$r/bin/lib/seed-go.bash'; seed_go_goroot_hash '$T/goroot'")  go1.27.1" > "$r/seed/goroot.sha256"
printf '#!/bin/sh\n' > "$T/goroot/bin/go"; chmod +x "$T/goroot/bin/go"
# (the store the toolchain's own executables are recorded in, never the main checkout's)
export ARBACE_GOROOT=$T/goroot ARBACE_GATE_EXES=$T/exes ARBACE_SEED_CACHE=$T/seeds
# (what the gate's runner gives its steps and the written environment lets through by its list, how much is used and when: the case below
# of a build's environment looks for the names it sets itself)
unset ARBACE_GATE_CACHE ARBACE_DISK_POLICY GATE_STEP_MEM_GIB ARBACE_GOCACHE_KEEP_MIN
# (the host a miss builds on, its digest beside it)
exes_write() { root=$r bash -c '. "$root/bin/lib/seed-go.bash"; seed_go_exes_write "$@"' m "$@"; }
mkdir -p "$T/host/amd64"; echo host > "$T/host/amd64/arbace"; chmod +x "$T/host/amd64/arbace"; exes_write "$T/host" x amd64/arbace
export ARBACE_HOST_EXE=$T/host/amd64/arbace
mkdir -p "$ARBACE_GATE_EXES"
KEY=$("$r/bin/arbace-go" --gate-key 2>"$T/key.err")
[ ${#KEY} = 64 ] && ok "--gate-key prints a 64-character key" || { bad "no key: $KEY $(cat "$T/key.err")"; exit 1; }
K20=${KEY:0:20}
mkdir_exe() { mkdir -p "$1/amd64"; printf '#!/bin/bash\n' > "$1/amd64/arbace"; cp "$1/amd64/arbace" "$1/amd64/arbace-tests"; chmod +x "$1/amd64/arbace" "$1/amd64/arbace-tests"; echo "$2" > "$1/key"; exes_write "$1" "$2" $(cd "$1" && ls -dp amd64/*); }
run() { (cd "$r" && "$r/bin/arbace-go" --gate-build "$@" > "$T/out" 2>&1; echo $? > "$T/status"); }
status() { cat "$T/status"; }

# a hit at the checkout's key, as gate_env exports it and without
mkdir_exe "$ARBACE_GATE_EXES/$K20" "$KEY"
for env in "" "ARBACE_GATE_CACHE=$ARBACE_GATE_EXES/$K20"; do
  for opt in "" --check-cached; do
    ( [ -z "$env" ] || export $env; run $opt )
    if [ "$(status)" = 0 ] && grep -q "the cached executables" "$T/out"; then ok "a hit (${env:-default} ${opt:-})"
    else bad "a hit (${env:-default} ${opt:-}): status $(status): $(head -3 "$T/out")"; fi
  done
done

# seed-audit-1223: the executables' digests, written when they are made: one cut, one changed at its size, one with no digest or
# another key's is no hit (--check-cached alone here; the miss that follows builds again, below)
dg() { # dg NAME WHY: the build at the key is no hit, for WHY
  run --check-cached
  if [ "$(status)" != 0 ] && grep -q "not taken: .*$2" "$T/out"; then ok "$1: no hit"; else bad "$1: status $(status): $(head -2 "$T/out")"; fi
  mkdir_exe "$ARBACE_GATE_EXES/$K20" "$KEY"
}
echo '# more' >> "$ARBACE_GATE_EXES/$K20/amd64/arbace"; dg "a kept executable of another size" "bytes, "
printf '#!/bin/basH\n' > "$ARBACE_GATE_EXES/$K20/amd64/arbace-tests"; dg "a kept executable changed at its size" "is not the executable that was made there"
rm "$ARBACE_GATE_EXES/$K20/exes.sha256"; dg "a kept build without digests" "no exes.sha256"
sed -i '1s/.*/of another/' "$ARBACE_GATE_EXES/$K20/exes.sha256"; dg "a kept build with another key's digests" "belongs to another build"
run --check-cached; [ "$(status)" = 0 ] && ok "the sound build is a hit" || bad "the sound build: $(head -2 "$T/out")"

# a miss never removes another directory
OTHER=ffffffffffffffffffff
mkdir_exe "$ARBACE_GATE_EXES/$OTHER" "$OTHER"
mkdir_exe "$ARBACE_GATE_EXES/javac-$OTHER" "$OTHER"
for c in "$ARBACE_GATE_EXES/$OTHER" "$ARBACE_GATE_EXES/javac-$OTHER" "$ARBACE_GATE_EXES"; do
  ( export ARBACE_GATE_CACHE=$c; run )
  if [ "$(status)" != 0 ] && grep -q "not removed" "$T/out" && { [ -x "$c/amd64/arbace" ] || [ -x "$c/$K20/amd64/arbace" ]; }; then ok "a miss refused and kept $c"
  else bad "a miss removed or accepted $c (status $(status))"; fi
done

# a failed build leaves the directory it was to replace (the key file is stale), no half-made one beside it
echo stale > "$ARBACE_GATE_EXES/$K20/key"
run
if [ "$(status)" != 0 ] && grep -q "building the executables" "$T/out" && [ -x "$ARBACE_GATE_EXES/$K20/amd64/arbace" ] && ! grep -q '\.tmp\.' <<< "$(ls "$ARBACE_GATE_EXES")"; then ok "a failed build kept the old directory"
else bad "a failed build: status $(status), $(ls "$ARBACE_GATE_EXES" | tr '\n' ' ')"; fi

# a successful miss puts the new directory in place whole (GTS126): while it is made, the directory still
# holds the old one. The builds are stubbed in the tree's copy of the script (functions defined before its
# dispatch); gate_build is the real one. arbace_version is called after the copying and before the swap.
sed -i '/^case \${1:-} in$/i\
build() { env | sed -n "s/^\\([A-Za-z_][A-Za-z0-9_%]*\\)=.*/\\1/p" > "'"$T"'/build.env"; echo "$GOTMPDIR" > "'"$T"'/build.gotmpdir"; echo begin >> "'"$T"'/order"; [ -z "${STUB_EDIT:-}" ] || echo "; edited" >> "$root/arbace/during.ae"; [ -z "${BUILD_LOG:-}" ] || echo b >> "$BUILD_LOG"; sleep "${BUILD_SLEEP:-0}"; mkdir -p "$dir/amd64/x" "$dir/aot" "$dir/j2g" "$dir/j2g-tests"; rm -f "$dir/j2g-tests/edge-asked.edn"; [ -z "${STUB_NO_AOT:-}" ] || rm -rf "$dir/aot"; echo new > "$dir/amd64/arbace"; echo new > "$dir/amd64/arbace-tests"; chmod +x "$dir/amd64/arbace" "$dir/amd64/arbace-tests"; : > "$dir/aot.key"; : > "$dir/aot.runtime"; [ -n "${STUB_NO_ASKED:-}" ] || echo "{}" > "$dir/j2g-tests/edge-asked.edn"; [ ! -d "$dir/aot" ] || echo compiled > "$dir/aot/a.edn"; echo end >> "'"$T"'/order"; }\
build_tests() { :; }\
if [ "${1:-}" = --test-base ]; then program_base; exit; fi\
arbace_version() { ls "$cache/amd64" > "'"$T"'/during.ls" 2>&1; ls "$cache" >> "'"$T"'/during.ls" 2>&1; echo version; }' "$r/bin/arbace-go"
sed -i 's/^    ARBACE_COVER_CACHE ARBACE_GOCACHE_/    STUB_* BUILD_* &/' "$r/bin/arbace-go" # (the stubs' own switches, through the environment written out)
KEY=$("$r/bin/arbace-go" --gate-key 2>"$T/key.err"); K20=${KEY:0:20} # the script is another file now
mkdir_exe "$ARBACE_GATE_EXES/$K20" stale
echo old > "$ARBACE_GATE_EXES/$K20/amd64/old-marker"; echo stale > "$ARBACE_GATE_EXES/$K20/key"
run
if [ "$(status)" = 0 ] && grep -q old-marker "$T/during.ls" && ! grep -q version.edn "$T/during.ls" \
   && [ "$(cat "$ARBACE_GATE_EXES/$K20/key")" = "$KEY" ] && [ ! -e "$ARBACE_GATE_EXES/$K20/amd64/old-marker" ] \
   && [ -s "$ARBACE_GATE_EXES/$K20/amd64/j2g-tests/edge-asked.edn" ] \
   && ! grep -q '\.\(tmp\|old\)\.' <<< "$(ls "$ARBACE_GATE_EXES")"; then ok "a miss swapped the whole directory in"
else bad "a miss: status $(status); during: $(tr '\n' ' ' < "$T/during.ls"); $(tail -3 "$T/out")"; fi

# a fresh host: the executables' root does not exist yet (review 048, N1); the builds are the stubs above
( export ARBACE_GATE_EXES=$T/fresh-exes; run )
if [ "$(status)" = 0 ] && [ "$(cat "$T/fresh-exes/$K20/key" 2>&1)" = "$KEY" ]; then ok "a miss on a fresh host (no executables' root) built"
else bad "a miss on a fresh host: status $(status): $(head -2 "$T/out")"; fi

# an override naming a directory the gate did not make is refused and kept, however it is spelled (review 048, N3)
mkdir -p "$T/precious/sub" "$T/exes-parent/exes"; echo data > "$T/precious/file"; echo data > "$T/exes-parent/other"
for c in "$T/precious" "$T/exes-parent" "$T/precious/" "$T/exes-parent/exes/.."; do
  ( export ARBACE_GATE_CACHE=$c; run )
  if [ "$(status)" != 0 ] && grep -q "not removed" "$T/out" && [ -f "$T/precious/file" ] && [ -f "$T/exes-parent/other" ]; then ok "an override refused and kept: $c"
  else bad "an override accepted: $c (status $(status))"; fi
done

# two concurrent misses of one key: both succeed, one build, nothing left behind (review 048, N2)
mkdir_exe "$ARBACE_GATE_EXES/$K20" stale
rm -f "$T/builds"; leftovers() { ls -A "$ARBACE_GATE_EXES" | grep '\.\(tmp\|old\)\.' | tr '\n' ' '; }
for n in 1 2 3; do
  mkdir_exe "$ARBACE_GATE_EXES/$K20" stale; rm -f "$T/builds"
  ( cd "$r" && BUILD_LOG=$T/builds BUILD_SLEEP=0.4 "$r/bin/arbace-go" --gate-build > "$T/c1.out" 2>&1; echo $? > "$T/c1.status" ) &
  ( cd "$r" && BUILD_LOG=$T/builds BUILD_SLEEP=0.4 "$r/bin/arbace-go" --gate-build > "$T/c2.out" 2>&1; echo $? > "$T/c2.status" ) &
  wait
  if [ "$(cat "$T/c1.status") $(cat "$T/c2.status")" = "0 0" ] && [ "$(wc -l < "$T/builds")" = 1 ] && [ -z "$(leftovers)" ] \
     && [ "$(cat "$ARBACE_GATE_EXES/$K20/key")" = "$KEY" ]; then ok "two concurrent misses, round $n: both 0, one build, no leftovers"
  else bad "two concurrent misses, round $n: $(cat "$T/c1.status") $(cat "$T/c2.status"), builds $(wc -l < "$T/builds"), left: $(leftovers)"; fi
done

# a copy that fails swaps nothing in and leaves nothing (review 048, N4): the build made no aot/, or (since 2026-11-30, the
# gate build keeps the test build's questions of j2g's edge, which bin/j2g-edge verify reads) no j2g-tests/edge-asked.edn
for v in "STUB_NO_AOT aot" "STUB_NO_ASKED edge-asked.edn"; do
  set -- $v
  mkdir_exe "$ARBACE_GATE_EXES/$K20" stale; echo old > "$ARBACE_GATE_EXES/$K20/amd64/old-marker"
  ( export "$1=1"; run )
  if [ "$(status)" != 0 ] && grep -q "cannot stat .*/$2'" "$T/out" && grep -q "could not copy the build" "$T/out" \
     && [ -f "$ARBACE_GATE_EXES/$K20/amd64/old-marker" ] && [ "$(cat "$ARBACE_GATE_EXES/$K20/key")" = stale ] && [ -z "$(leftovers)" ]; then ok "a failed copy ($2 missing) kept the old directory"
  else bad "a failed copy ($2 missing): status $(status), key $(cat "$ARBACE_GATE_EXES/$K20/key"), left: $(leftovers), $(tail -2 "$T/out")"; fi
done

# the old directory that cannot be removed does not fail a swap that was made (review 048, N6)
mkdir -p "$T/shim"; printf '#!/bin/bash\ncase "$*" in *.old.*) exit 1 ;; esac\nexec /bin/rm "$@"\n' > "$T/shim/rm"; chmod +x "$T/shim/rm"
mkdir_exe "$ARBACE_GATE_EXES/$K20" stale
( export PATH=$T/shim:$PATH; run )
if [ "$(status)" = 0 ] && [ "$(cat "$ARBACE_GATE_EXES/$K20/key")" = "$KEY" ] && grep -q "could not remove" "$T/out"; then ok "an old directory that stays does not fail the swap"
else bad "an unremovable old directory: status $(status): $(tail -3 "$T/out")"; fi
rm -rf "$ARBACE_GATE_EXES"/*.old.*

# a directory holding some other tool's file named key is not a gate build (review 051, A)
mkdir -p "$T/work-a" "$T/work-b/amd64"; echo not-a-gate-key > "$T/work-a/key"; echo data > "$T/work-a/disk"
echo "$KEY" > "$T/work-b/key"; echo data > "$T/work-b/disk"   # a key, but no version.edn nor amd64/ of a build
for c in "$T/work-a" "$T/work-b"; do
  ( export ARBACE_GATE_CACHE=$c; run )
  if [ "$(status)" != 0 ] && grep -q "not removed" "$T/out" && [ -f "$c/disk" ]; then ok "a directory with a stray key file refused and kept: $c"
  else bad "a directory with a stray key file accepted: $c (status $(status))"; fi
done
# ... while a directory of a build, under another name, is still replaced
mkdir_exe "$T/legacy" "$(printf f%.0s $(seq 64))"; echo v > "$T/legacy/version.edn"; touch "$T/legacy/amd64/old-marker"
( export ARBACE_GATE_CACHE=$T/legacy; run )
if [ "$(status)" = 0 ] && [ ! -e "$T/legacy/amd64/old-marker" ] && [ "$(cat "$T/legacy/key")" = "$KEY" ]; then ok "a build's directory under another name replaced"
else bad "a legacy build directory: status $(status): $(tail -2 "$T/out")"; fi

# seed-audit-1223: what the key does not hold never reaches the shared store, each with nothing kept at the key: a source edited
# while the build ran (its control: the same build without the edit is kept, above and below), a toolchain of the same VERSION
# with other sources, a variable the build depends on; until then each was kept at the key and hit from then on
notkept() { # notkept NAME WHY: the last run failed, saying WHY, and left no directory at the key
  if [ "$(status)" != 0 ] && grep -q "$2" "$T/out" && [ ! -e "$ARBACE_GATE_EXES/$K20" ] && [ -z "$(leftovers)" ]; then ok "$1: not kept"
  else bad "$1: status $(status), at the key: $(ls "$ARBACE_GATE_EXES/$K20" 2>&1 | tr '\n' ' '): $(tail -2 "$T/out")"; fi
  rm -rf "${ARBACE_GATE_EXES:?}/$K20"
}
rm -rf "${ARBACE_GATE_EXES:?}/$K20"
( export STUB_EDIT=1; run ); rm -f "$r/arbace/during.ae"
notkept "a source edited during the build" "its inputs changed during the build"
cp -r "$T/goroot" "$T/goroot2"; echo '// patched' >> "$T/goroot2/src/runtime/x.go"
[ "$(ARBACE_GOROOT=$T/goroot2 "$r/bin/arbace-go" --gate-key)" = "$KEY" ] || bad "the patched toolchain has a key of its own: the case below shows nothing"
( export ARBACE_GOROOT=$T/goroot2; run ); notkept "another toolchain of the same VERSION" "not the pinned toolchain"
for v in ARBACE_AOT=0 ARBACE_GO_SYMBOLS=1 J2G_GO_EXE=/bin/true REPR_GO_EXE=/bin/true JRT_CONV=/x J2G_SPLIT=0; do
  ( export "$v"; run ); notkept "$v" "${v%%=*} set"
done
# the review of seed-audit-1223, item 1: each family of the build's switches, in each verb whose result is kept or vouched for,
# before anything else is done (a --fixpoint did not look at any of them)
for v in ARBACE_PATH ARBACE_PATH_FIRST ARBACE_NO_AOT ARBACE_AOT_BASE ARBACE_BUILD_CHUNKS ARBACE_C2J_CORE_TEXT ARBACE_J2G_CLASSES HOST_COMPILE_NSS HOST_COMPILE_PATH \
         PREPARE_NSS JRT_WORK J2G_SOURCES J2G_JAVA_ARGS J2G_SPLIT_CHECK REPR_GO_READER GOI_AOT_LAYOUT; do
  for verb in --gate-build --fixpoint --gate; do
    (cd "$r" && env "$v=1" bin/arbace-go $verb > "$T/out" 2>&1); st=$?
    [ $st = 2 ] && grep -q -- "$verb: $v set" "$T/out" || { bad "$verb with $v: status $st: $(head -2 "$T/out")"; continue; }
  done
done
[ "$fail" = 0 ] && ok "every switch of the build refused by --gate-build, --fixpoint and --gate"
[ ! -e "$ARBACE_GATE_EXES/$K20" ] || bad "something kept meanwhile"
# ... and what nobody listed does not reach the build: the variables of tar, xz, bash and go, a function of the caller's
( cp() { echo evil >&2; }; export -f cp; export TAR_OPTIONS=--exclude=x XZ_OPT=-0 BASH_ENV=$T/bash_env GOFIPS140=latest GOTMPDIR=$T/evil LC_ALL=C.UTF-8 SOME_SWITCH=1 J2G_FIXTURES=/x; run )
got=$(grep -vxE 'arches|HOME|PATH|PWD|OLDPWD|SHLVL|_|USER|LOGNAME|SHELL|TERM|TMPDIR|LANG|TZ|CGO_ENABLED|ARBACE_(GOROOT|GATE_EXES|SEED_CACHE|HOST_EXE)|[a-zA-Z]+_proxy|[A-Z]+_PROXY|SSL_CERT_.*|SSH_AUTH_SOCK|(ARBACE_)?HEAVY_.*|GO(CACHE|GC|MEMLIMIT|MAXPROCS|TMPDIR)' "$T/build.env" | tr '\n' ' ')
# (GOTMPDIR: bin/lib/tmpdir.bash's own, set after the caller's was dropped, so by its value)
[ "$(cat "$T/build.gotmpdir")" = "$r/.tmp/tmp" ] || got="${got}GOTMPDIR=$(cat "$T/build.gotmpdir") "
[ "$(status)" = 0 ] && [ -z "$got" ] && grep -q "caller's .*TAR_OPTIONS.* dropped" "$T/out" && ok "a build from an environment written out: none of the caller's others reach it, said" || bad "the environment: status $(status), the build saw: $got: $(head -2 "$T/out")"
rm -rf "${ARBACE_GATE_EXES:?}/$K20"
# item 4: a link among the sources is in no key
ln -s /etc/hostname "$r/arbace/link.ae"; run; rm "$r/arbace/link.ae"; notkept "a link among the sources" "arbace/link.ae is neither a file nor a directory"
# item 5: two builds in one checkout, one the gate's: one after the other, the second saying it waits
: > "$T/order"
( cd "$r" && BUILD_SLEEP=1 bin/arbace-go --gate-build > "$T/c1.out" 2>&1; echo $? > "$T/c1.status" ) &
( cd "$r" && while ! grep -q begin "$T/order"; do sleep 0.05; done; ARBACE_GO_SYMBOLS=1 bin/arbace-go --build > "$T/c2.out" 2>&1; echo $? > "$T/c2.status" ) &
wait
[ "$(cat "$T/c1.status" "$T/c2.status" | tr '\n' ' ')" = "0 0 " ] && [ "$(tr '\n' ' ' < "$T/order")" = "begin end begin end " ] && grep -q 'waiting for another build in target/arbace-go' "$T/c2.out" \
  && ok "a --build beside the gate's build waits for it" || bad "two builds at once: $(tr '\n' ' ' < "$T/order"); $(tail -2 "$T/c1.out" "$T/c2.out" | tr '\n' ' ')"
rm -rf "${ARBACE_GATE_EXES:?}/$K20"
run; [ "$(status)" = 0 ] && [ "$(cat "$ARBACE_GATE_EXES/$K20/key")" = "$KEY" ] && ok "the same build with none of them: kept" || bad "the plain build: $(tail -2 "$T/out")"

{ [ "$(sed -n 1p "$ARBACE_GATE_EXES/$K20/exes.sha256")" = "of $KEY" ] && grep -qx "$(sha256sum < "$ARBACE_GATE_EXES/$K20/amd64/arbace" | cut -c1-64) 4 amd64/arbace" "$ARBACE_GATE_EXES/$K20/exes.sha256"; } \
  && ok "a build is kept with its executables' digests" || bad "exes.sha256: $(cat "$ARBACE_GATE_EXES/$K20/exes.sha256" 2>&1)"
run; grep -q 'the cached executables' "$T/out" && ok "... and is a hit" || bad "no hit: $(head -2 "$T/out")"
# item 9: what is used beside the executables is held with them, each changed at its size, taken away or added
gk=$ARBACE_GATE_EXES/$K20
held() { # held NAME WHY CMD...: after CMD the build is no hit, for WHY; built again after
  local n=$1 why=$2; shift 2
  run --check-cached; [ "$(status)" = 0 ] || { bad "$n: no hit before"; return; }
  "$@"; run --check-cached
  [ "$(status)" != 0 ] && grep -q "not taken: .*$why" "$T/out" && ok "$n: no hit" || bad "$n: status $(status): $(head -2 "$T/out")"
  rm -rf "${gk:?}"; run
}
if [ -f "$gk/amd64/units.tsv" ]; then held "units.tsv changed" "units.tsv is not the one" sed -i 's/$/ /' "$gk/amd64/units.tsv"
else held "a units.tsv added" "does not name amd64/units.tsv" touch "$gk/amd64/units.tsv"; fi
held "a compiled namespace changed" "amd64/aot/ is not the one" sh -c "echo compileD > '$gk/amd64/aot/a.edn'"
held "a compiled namespace added" "amd64/aot/ is not the one" touch "$gk/amd64/aot/b.edn"
held "a link among the compiled namespaces" "amd64/aot/ cannot be read" ln -s a.edn "$gk/amd64/aot/c.edn"
held "aot.key changed" "amd64/aot.key" sh -c "echo x > '$gk/amd64/aot.key'"
held "edge-asked.edn changed" "amd64/j2g-tests/ is not the one" sh -c "echo '[]' > '$gk/amd64/j2g-tests/edge-asked.edn'"
held "the digests' last line gone" "exes.sha256 is cut" sed -i '$d' "$gk/exes.sha256"
held "a file's line gone, the number as it was" "is cut" sed -i '/ amd64\/aot\.key$/d' "$gk/exes.sha256"
held "a file's line gone, the number right" "does not name amd64/aot/" sh -c "n=\$(sed -n 's/^end //p' '$gk/exes.sha256'); sed -i -e '/ amd64\\/aot\\/\$/d' -e \"s/^end .*/end \$((n-1))/\" '$gk/exes.sha256'"
sed -i '2s/^[0-9a-f]\{8\}/00000000/' "$gk/exes.sha256"; printf %s "$(sed '3,$d' "$gk/exes.sha256")" > "$T/e"; cp "$T/e" "$gk/exes.sha256"
why=$(root=$r bash -c '. "$root/bin/lib/seed-go.bash"; seed_go_exes_whole "$1"' m "$gk") && bad "a list short of its last newline: its last line not read" || { case $why in *"that was made there"*) ok "a list short of its last newline: its last line read" ;; *) bad "for another reason: $why" ;; esac; }
rm -rf "${gk:?}"; run
echo cuT > "$ARBACE_GATE_EXES/$K20/amd64/arbace"; run
[ "$(status)" = 0 ] && grep -q 'not taken' "$T/out" && [ "$(cat "$ARBACE_GATE_EXES/$K20/amd64/arbace")" = new ] && ok "a damaged build at the key: built again, said" || bad "a damaged build: status $(status): $(head -3 "$T/out")"
rm -rf "${ARBACE_GATE_EXES:?}/$K20"; sed -i 's/^[0-9a-f]\{8\}/00000000/' "$T/host/exes.sha256"
run; notkept "a damaged host" "its host is damaged"
exes_write "$T/host" x amd64/arbace
# the review of 60a004b7e0: bin/lib/program.bash's program_base with no base there calls the build of whoever sourced it (bin/java-check,
# bin/jvmi and bin/lib/core/java-emit have their own; it called bin/arbace-go's dir_locked, "command not found"), and in bin/arbace-go
# that build waits for the one in target/arbace-go
base() { (cd "$r" && export ARBACE_GATE_CACHE=$T/no-build && rm -rf target/arbace-go && "$@" > "$T/out" 2>&1); }
base env root="$r" bash -c 'discard=$TMPDIR/d; dir=$root/target/arbace-go; host_arch() { echo amd64; }; build() { echo "its own build, $arches"; }
  . "$root/bin/lib/version.bash"; . "$root/bin/lib/gate-cache.bash"; . "$root/bin/lib/program.bash"; program_base'
[ $? = 0 ] && grep -qx 'its own build, amd64' "$T/out" && ok "program_base outside bin/arbace-go: the sourcing script's build" || bad "program_base outside bin/arbace-go: $(tail -2 "$T/out")"
( exec 7> "$r/.tmp/arbace-go.lock"; flock 7; base timeout 2 bin/arbace-go --test-base 7>&- ); grep -q 'waiting for another build in target/arbace-go' "$T/out" && ok "program_base in bin/arbace-go: its build waits for another" || bad "program_base in bin/arbace-go does not wait: $(tail -2 "$T/out")"
base bin/arbace-go --test-base && ok "... and builds when there is none" || bad "program_base in bin/arbace-go: $(tail -2 "$T/out")"

# the review of 60a004b7e0, item 11: stage 0 of another seed, named by a variable, builds nothing at the key of the checkout's pin
# (target/seed is that seed's, whole; ARBACE_HOST_EXE, which the key holds, is not set). Its control: the same seed by the same names
pin=$r/seed/arbace-seed-go.tar.xz.sha256; cp "$pin" "$T/pin.kept"
sha=$(printf 'b%.0s' $(seq 64)); osha=$(printf 'a%.0s' $(seq 64)); arch=$(root=$r bash -c '. "$root/bin/lib/seed-go.bash"; seed_go_host_arch')
echo "$sha  arbace-seed-go.tar.xz" > "$pin"; echo "$osha  x.tar.xz" > "$T/other.pin"; cp "$T/other.pin" "$T/other.tar.xz.sha256"; : > "$T/other.tar.xz"
stage0() { # stage0 SHA: target/seed as made from that seed
  local l; l="$1 $(sha256sum < "$r/seed/goroot.sha256" | cut -c1-64) s $T/goroot $arch"
  mkdir -p "$r/target/seed/$arch"; printf '#!/bin/bash\necho stage 0\n' > "$r/target/seed/$arch/arbace"; chmod +x "$r/target/seed/$arch/arbace"
  echo "$1" > "$r/target/seed/seed.sha256"; echo "$l" > "$r/target/seed/pins"; exes_write "$r/target/seed" "$l" "$arch/arbace"
}
( unset ARBACE_HOST_EXE; rm -rf "$r/.git"; git init -q "$r"
  KEY=$("$r/bin/arbace-go" --gate-key); K20=${KEY:0:20}; stage0 "$osha"
  for v in "ARBACE_SEED_PIN=$T/other.pin" "ARBACE_SEED_GO=$T/other.tar.xz"; do
    ( export "$v"; run ); notkept "${v%%=*} of another seed" "names another seed"
    ( export "$v"; run --cover ); notkept "${v%%=*} of another seed, --cover" "names another seed"
  done
  stage0 "$sha"; echo "$sha  y" > "$T/same.pin"; cp "$T/same.pin" "$T/same.tar.xz.sha256"; : > "$T/same.tar.xz"
  for v in "ARBACE_SEED_PIN=$T/same.pin" "ARBACE_SEED_GO=$T/same.tar.xz"; do
    ( export "$v"; run ); [ "$(status)" = 0 ] && [ "$(cat "$ARBACE_GATE_EXES/$K20/key")" = "$KEY" ] && ok "${v%%=*} of the checkout's own seed: kept" || bad "${v%%=*} of the own seed: $(tail -2 "$T/out")"
    rm -rf "${ARBACE_GATE_EXES:?}/$K20"
  done
  exit $fail ) || fail=1
cp "$T/pin.kept" "$pin"; rm -rf "$r/target/seed"
echo '# another' >> "$T/goroot/bin/go"; run; notkept "another bin/go under the same pin" "own executables changed on this host"
printf '#!/bin/sh\n' > "$T/goroot/bin/go"

# a trailing slash, or a . or .. as the last name, in ARBACE_GATE_CACHE (review 051, B)
mkdir_exe "$ARBACE_GATE_EXES/$K20" stale; echo v > "$ARBACE_GATE_EXES/$K20/version.edn"
for sfx in / //; do
  mkdir_exe "$ARBACE_GATE_EXES/$K20" stale
  ( export ARBACE_GATE_CACHE=$ARBACE_GATE_EXES/$K20$sfx; run )
  if [ "$(status)" = 0 ] && [ "$(cat "$ARBACE_GATE_EXES/$K20/key")" = "$KEY" ] && [ -z "$(leftovers)" ]; then ok "ARBACE_GATE_CACHE with trailing '$sfx' built"
  else bad "trailing '$sfx': status $(status): $(tail -2 "$T/out" | cut -c1-200)"; fi
done
rm -rf "$ARBACE_GATE_EXES/$K20"
( export ARBACE_GATE_CACHE=$ARBACE_GATE_EXES/$K20/; run )   # absent
if [ "$(status)" = 0 ] && [ "$(cat "$ARBACE_GATE_EXES/$K20/key")" = "$KEY" ]; then ok "a trailing slash on an absent directory built"
else bad "trailing slash, absent: status $(status): $(tail -2 "$T/out" | cut -c1-200)"; fi
( export ARBACE_GATE_CACHE=$ARBACE_GATE_EXES/$OTHER/.; run )
if [ "$(status)" != 0 ] && grep -q "not removed" "$T/out" && [ ! -e "$ARBACE_GATE_EXES/$OTHER/..lock" ] && [ -x "$ARBACE_GATE_EXES/$OTHER/amd64/arbace" ]; then ok "OTHER/. refused before anything is built or made"
else bad "OTHER/.: status $(status): $(tail -2 "$T/out" | cut -c1-200)"; fi

# a swap whose second rename fails puts the old directory back (review 051, C): an mv shim fails the rename of *.tmp.*
mkdir -p "$T/shimmv"; printf '#!/bin/bash\ncase "$*" in *.tmp.*) exit 1 ;; esac\nexec /bin/mv "$@"\n' > "$T/shimmv/mv"; chmod +x "$T/shimmv/mv"
mkdir_exe "$ARBACE_GATE_EXES/$K20" stale; echo v > "$ARBACE_GATE_EXES/$K20/version.edn"; echo old > "$ARBACE_GATE_EXES/$K20/amd64/old-marker"
( export PATH=$T/shimmv:$PATH; run )
if [ "$(status)" != 0 ] && [ -f "$ARBACE_GATE_EXES/$K20/amd64/old-marker" ] && [ -z "$(leftovers)" ]; then ok "a failed second rename put the old directory back"
else bad "a failed second rename: status $(status), old-marker $(ls "$ARBACE_GATE_EXES/$K20/amd64" 2>&1 | tr '\n' ' '), left: $(leftovers)"; fi
exit $fail
