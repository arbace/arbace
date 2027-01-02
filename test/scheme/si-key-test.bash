#!/bin/bash
# bin/si's si_key against what the light driver reads (queue 749, the third after-tag rehearsal's item 3): si_key keys the light
# driver's build (queue 723), so a change of a file the driver is built from must change it, else bin/si light keeps a stale
# driver. Since queue 675 (fma-scm-1216) si_print_build links the libm port go/arbace/libm (scm's transcendentals) and
# go1.27.1's math/cmplx vendored, go/arbace/gomath with gomath/cmplx; the key covered neither. The controls, on a copy of the
# key's inputs (copies, not hard links: a link moves the ctime of the file of the checkout, which the gate reads as a change while a step runs): a file changed under go/arbace/scm,
# go/arbace/libm, libm.ae, go/arbace/gomath and gomath/cmplx must each change the key (gomath's skipped where the tree has none
# yet), and a file added outside every input (the negative control) must not. Seconds, no executable, no build.
# Usage: test/scheme/si-key-test.bash
set -uo pipefail
src=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$src/.tmp/tmp}; mkdir -p "$TMPDIR"
w=$(mktemp -d "$TMPDIR/si-key-test.XXXXXX")
trap 'rm -rf "$w"' EXIT
fail=0
ok() { echo "ok   $*"; }
bad() { echo "FAIL $*"; fail=1; }
# si_key as bin/si defines it, from its line `si_key() {` to the first `}` at a line's start
awk '/^si_key\(\) \{/ { p = 1 } p { print } p && /^\}/ { exit }' "$src/bin/si" > "$w/si_key.bash"
grep -q '^si_key() {' "$w/si_key.bash" || { echo "si-key-test: no si_key in bin/si" >&2; exit 2; }
# the copy: every input the key could read, and the driver's packages
r=$w/root
for p in go/arbace/scm.ae go/arbace/scm go/arbace/libm.ae go/arbace/libm go/arbace/gomath.ae go/arbace/gomath test/scheme/si-driver \
         scheme/psyntax/psyntax.pp.ae arbace/repr/go.ae arbace/repr/go arbace/repr/scheme.ae arbace/repr/scheme bin/lib/build-go arbace/build \
         bin/build-go bin/repr-scheme bin/lib/repr-go-host.bash bin/lib/root-guard.bash; do
  [ -e "$src/$p" ] || continue
  mkdir -p "$r/$(dirname "$p")"; cp -a "$src/$p" "$r/$p"
done
echo v > "$r/VERSION" # a checkout, for the root guard
mkdir -p "$w/goroot"; echo go1.27.1 > "$w/goroot/VERSION"
key() { (root=$r ARBACE_GOROOT=$w/goroot; . "$w/si_key.bash"; si_key); }
# edit FILE: FILE (under the copy) replaced by a new file with a line more
edit() { local f=$r/$1; cp "$f" "$f.new"; echo ";; si-key-test" >> "$f.new"; mv -f "$f.new" "$f"; }
k0=$(key)
[ ${#k0} = 64 ] || { echo "si-key-test: no key ($k0)" >&2; exit 2; }
# control NAME PATH: a file of PATH (a file, or the first of a directory's in sorted order) changed must change the key
control() {
  local f
  if [ ! -e "$r/$2" ]; then echo "not judged: si-key-path: $1: no $2 in this tree"; return; fi
  if [ -d "$r/$2" ]; then f=$(cd "$r" && find "$2" -type f -name '*.ae' | LC_ALL=C sort | head -1); else f=$2; fi
  [ -n "$f" ] || { bad "$1: no file under $2"; return; }
  edit "$f"
  local k; k=$(key)
  if [ "$k" != "$k0" ]; then ok "$1: $f changed, the key changed"; else bad "$1: $f changed, the key did not (a stale light driver)"; fi
  k0=$k
}
control scm go/arbace/scm
control "the printer" arbace/repr/go
control "the build" arbace/build
control libm go/arbace/libm
control libm.ae go/arbace/libm.ae
control gomath go/arbace/gomath.ae
control gomath/cmplx go/arbace/gomath/cmplx
# the negative control: a file outside every input leaves the key
mkdir -p "$r/go/arbace/si-key-test"; echo ";; outside" > "$r/go/arbace/si-key-test/x.ae"
if [ "$(key)" = "$k0" ]; then ok "negative control: a file outside the inputs leaves the key"; else bad "negative control: a file outside the inputs changed the key"; fi
[ $fail = 0 ] && echo "si-key-test: ok" || echo "si-key-test: FAIL"
exit $fail
