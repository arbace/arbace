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
mkdir -p "$r/bin" "$r/seed" "$r/arbace" "$r/go" "$r/overlay" "$r/jdk" "$r/x509roots" "$r/test/java-fixtures" \
  "$r/tamago/goroot" "$r/tools/godump" "$r/scheme/psyntax" "$T/goroot/bin" "$T/goroot/src/runtime" "$r/.tmp" "$r/.git" # (.git: queue 638, the libraries load in a checkout)
cp -r "$here/bin/lib" "$r/bin/lib"
cp "$here/bin/arbace-go" "$r/bin/"
for f in j2g repr-go build-go jrt seed goi; do : > "$r/bin/$f"; done
: > "$r/seed/arbace-seed-go.tar.xz.sha256"
: > "$r/scheme/psyntax/psyntax.pp.ae" # (the program's embedded resource gate_key hashes, bin/lib/version.bash's arbace_embedded_resources)
echo go1.27.1 > "$T/goroot/VERSION"; echo 'package runtime' > "$T/goroot/src/runtime/x.go"
# (the toolchain a miss requires, seed-audit-1223: the fabricated one pinned)
echo "$(root=$r bash -c ". '$r/bin/lib/seed-go.bash'; seed_go_goroot_hash '$T/goroot'")  go1.27.1" > "$r/seed/goroot.sha256"
printf '#!/bin/sh\n' > "$T/goroot/bin/go"; chmod +x "$T/goroot/bin/go"
# (the store the toolchain's own executables are recorded in, never the main checkout's)
export ARBACE_GOROOT=$T/goroot ARBACE_GATE_EXES=$T/exes ARBACE_SEED_CACHE=$T/seeds
unset ARBACE_GATE_CACHE
# (the host a miss builds on, its digest beside it)
exes_write() { root=$r bash -c '. "$root/bin/lib/seed-go.bash"; seed_go_exes_write "$@"' m "$@"; }
mkdir -p "$T/host/amd64"; echo host > "$T/host/amd64/arbace"; chmod +x "$T/host/amd64/arbace"; exes_write "$T/host" x amd64/arbace
export ARBACE_HOST_EXE=$T/host/amd64/arbace
mkdir -p "$ARBACE_GATE_EXES"
KEY=$("$r/bin/arbace-go" --gate-key 2>"$T/key.err")
[ ${#KEY} = 64 ] && ok "--gate-key prints a 64-character key" || { bad "no key: $KEY $(cat "$T/key.err")"; exit 1; }
K20=${KEY:0:20}
mkdir_exe() { mkdir -p "$1/amd64"; printf '#!/bin/bash\n' > "$1/amd64/arbace"; cp "$1/amd64/arbace" "$1/amd64/arbace-tests"; chmod +x "$1/amd64/arbace" "$1/amd64/arbace-tests"; echo "$2" > "$1/key"; exes_write "$1" "$2" amd64/arbace amd64/arbace-tests; }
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
build() { [ -z "${STUB_EDIT:-}" ] || echo "; edited" >> "$root/arbace/during.ae"; [ -z "${BUILD_LOG:-}" ] || echo b >> "$BUILD_LOG"; sleep "${BUILD_SLEEP:-0}"; mkdir -p "$dir/amd64/x" "$dir/aot" "$dir/j2g" "$dir/j2g-tests"; rm -f "$dir/j2g-tests/edge-asked.edn"; [ -z "${STUB_NO_AOT:-}" ] || rm -rf "$dir/aot"; echo new > "$dir/amd64/arbace"; echo new > "$dir/amd64/arbace-tests"; chmod +x "$dir/amd64/arbace" "$dir/amd64/arbace-tests"; : > "$dir/aot.key"; : > "$dir/aot.runtime"; [ -n "${STUB_NO_ASKED:-}" ] || echo "{}" > "$dir/j2g-tests/edge-asked.edn"; }\
build_tests() { :; }\
arbace_version() { ls "$cache/amd64" > "'"$T"'/during.ls" 2>&1; ls "$cache" >> "'"$T"'/during.ls" 2>&1; echo version; }' "$r/bin/arbace-go"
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
run; [ "$(status)" = 0 ] && [ "$(cat "$ARBACE_GATE_EXES/$K20/key")" = "$KEY" ] && ok "the same build with none of them: kept" || bad "the plain build: $(tail -2 "$T/out")"

{ [ "$(sed -n 1p "$ARBACE_GATE_EXES/$K20/exes.sha256")" = "of $KEY" ] && [ "$(sed -n 2p "$ARBACE_GATE_EXES/$K20/exes.sha256")" = "$(sha256sum < "$ARBACE_GATE_EXES/$K20/amd64/arbace" | cut -c1-64) 4 amd64/arbace" ]; } \
  && ok "a build is kept with its executables' digests" || bad "exes.sha256: $(cat "$ARBACE_GATE_EXES/$K20/exes.sha256" 2>&1)"
run; grep -q 'the cached executables' "$T/out" && ok "... and is a hit" || bad "no hit: $(head -2 "$T/out")"
echo cuT > "$ARBACE_GATE_EXES/$K20/amd64/arbace"; run
[ "$(status)" = 0 ] && grep -q 'not taken' "$T/out" && [ "$(cat "$ARBACE_GATE_EXES/$K20/amd64/arbace")" = new ] && ok "a damaged build at the key: built again, said" || bad "a damaged build: status $(status): $(head -3 "$T/out")"
rm -rf "${ARBACE_GATE_EXES:?}/$K20"; sed -i 's/^[0-9a-f]\{8\}/00000000/' "$T/host/exes.sha256"
run; notkept "a damaged host" "its host is damaged"
exes_write "$T/host" x amd64/arbace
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
