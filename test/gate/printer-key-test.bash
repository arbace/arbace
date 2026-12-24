#!/bin/bash
# The Go printer in the keys of what is built from printed forms (memo-sweep-2-1224). mliri's, jsi's, the Bun driver's, the shim's,
# wai's, oi's and hsi's drivers were kept by their forms and Go's VERSION alone: after a change of repr/go's printer the driver an
# older printer had printed was kept and judged as today's; si's, rv64i's and repr/asm's named the printer, not the build that
# prints a module (arbace/build). bin/lib/repr-go-host.bash's repr_go_printer_key is that part of a key now, one place for all:
#   1. it covers what the printer loads: every file of the checkout in the loaded closure of arbace.repr.go.print and
#      arbace.build.go (bin/lib/core/ns-closure) is one of those it hashes;
#   2. each key function, taken from its script and run over a planted checkout, moves with a byte of the printer and of
#      the build, and stays when a file outside changes; hsi's, a statement of build_hsi, the same;
#   3. no script of bin/ prints Go forms and keeps what it built with no word of the printer: each names repr_go_printer_key,
#      arbace/repr/go or the printer's closure, or is listed here with why not. A script with no such word is the planted control.
# needs: exe (an Arbace executable: bin/gate-tests passes it as ARBACE_HOST_EXE)
# gate-tests: light (the essential step gate-tests-light, not gate-tests)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export ARBACE_HOST_EXE=${ARBACE_HOST_EXE:-$here/target/seed/amd64/arbace}
[ -x "$ARBACE_HOST_EXE" ] || { echo "printer-key-test: no executable $ARBACE_HOST_EXE" >&2; exit 2; }
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/printer-key-test.XXXXXX"); trap 'rm -rf "${t:?}"' EXIT
n=0 fail=0
ok() { n=$((n + 1)); echo "ok   $1"; }
no() { n=$((n + 1)); fail=1; echo "FAIL $1"; }
fn() { sed -n "/^$1() {/,/^}/p" "$2" | sed '/^[a-z_]*() {.*}$/q'; }

# 1: the closure
. "$here/bin/lib/core/ns-closure"
hashed=$(cd "$here" && find arbace/repr/go.ae arbace/repr/go arbace/build -type f | LC_ALL=C sort)
# (less what the executable has loaded before it requires anything: its own arbace.core, arbace.string, ...)
loaded=$(LC_ALL=C comm -13 <(ns_closure_files "$ARBACE_HOST_EXE" "$here" arbace.core) <(ns_closure_files "$ARBACE_HOST_EXE" "$here" arbace.repr.go.print arbace.build.go))
out=$(LC_ALL=C comm -13 <(echo "$hashed") <(echo "$loaded"))
if grep -qx arbace/build/go.ae <<< "$loaded" && grep -qx arbace/repr/go/print.ae <<< "$loaded" && [ -z "$out" ]; then
  ok "the printer's and the build's loaded closure ($(wc -l <<< "$loaded") files) is hashed"
else no "loaded and not hashed: ${out:-the closure itself could not be read}"; fi

# 2: the key functions over a planted checkout
root=$t/root goroot=$t/goroot; mkdir -p "$goroot"; echo go1.27.1 > "$goroot/VERSION"; export ARBACE_GOROOT=$goroot
plant() { local f; for f; do mkdir -p "$root/$(dirname "$f")"; echo "$f" > "$root/$f"; done; }
plant arbace/repr/go.ae arbace/repr/go/print.ae arbace/build/go.ae bin/build-go bin/repr-scheme bin/lib/build-go/a.bash VERSION \
  arbace/python/aot.ae go/arbace/js.ae go/arbace/oi.ae go/arbace/wai.ae go/arbace/scm.ae go/arbace/hs.ae go/arbace/mliri.ae elsewhere/a.ae
cp "$here/bin/lib/repr-go-host.bash" "$here/bin/lib/root-guard.bash" "$root/bin/lib/"
jscorp_goroot() { echo "$goroot"; }
bun_sqlite_links=go/arbace/js.ae bun_tls_links=go/arbace/js.ae srcs=("$root/go/arbace/scm.ae") pf=()
hsi_key() { local key pgo=none; eval "$(sed -n '/^  key=\$( { find "\$root\/go\/arbace\/hs"/,/sha256sum | cut -c1-64)$/p' "$here/bin/hsi")"; echo "$key"; }
light() { light_digest "$root/go/arbace/scm.ae"; }
while read -r f file; do
  case $f in hsi_key) ;; light) eval "$(fn light_digest "$here/$file")" ;; *) eval "$(fn "$f" "$here/$file")" ;; esac
  k=$("$f" 2> "$t/err") bad=
  [ ${#k} -ge 16 ] || { no "$file $f: no key ($k)"; continue; }
  for p in arbace/repr/go.ae arbace/repr/go/print.ae arbace/build/go.ae; do
    echo x >> "$root/$p"; k1=$("$f" 2> "$t/err"); [ "$k1" != "$k" ] || bad+=" $p"; k=$k1
  done
  echo x >> "$root/elsewhere/a.ae"; [ "$("$f" 2> "$t/err")" = "$k" ] || bad+=" (a file outside moves it)"
  [ -z "$bad" ] && ok "$file: $f moves with the printer" || no "$file: $f does not move with$bad"
done <<'X'
mliri_key bin/lib/repr-mlir/eval.bash
jsi_key bin/lib/repr-js/build.bash
bun_key bin/lib/jsi/bun.bash
shim_key bin/lib/jsi/shim.bash
srcs_key bin/wai
forms_key bin/oi
hsi_key bin/hsi
si_key bin/si
digest bin/rv64i
light bin/repr-asm
aot_gen bin/pyi
X

# 3: every script that prints Go forms
exempt() {
  case $1 in
    # printed again by every run, nothing kept from one to the next
    bin/lib/core/bound-diff|bin/lib/core/managed-python|bin/lib/core/managed-wasm|bin/lib/core/managed-js) ;;
    bin/lib/jsi/idl.bash|bin/lib/jsi/lower.bash|bin/lib/ci/cinterp-check|bin/lib/box-overlay.bash|bin/x509roots-vendor) ;;
    # the print is only read back for the node program's text, which its key has
    bin/lib/jsi/ccomp.bash) ;;
    *) return 1 ;;
  esac
}
prints='(repr-go|build-go)"? +(print|--print-only)'
unkeyed() { # DIR: its scripts that print Go forms with no word of the printer
  (cd "$1" && grep -rlE "$prints" bin | while read -r f; do
     code=$(grep -vE '^[[:space:]]*#' "$f") # (no pipe into grep -q: under pipefail its early end fails the first grep)
     grep -qE "$prints" <<< "$code" || continue
     grep -qE 'repr_go_printer_key|arbace/repr/go|ns_closure_(key|files)' <<< "$code" || echo "$f"; done)
}
for f in $(unkeyed "$here"); do exempt "$f" && continue; no "$f prints Go forms and names no printer: repr_go_printer_key in its key, or a line in this test with why not"; done
mkdir -p "$t/planted/bin"; printf '"$root/bin/repr-go" print a.ae out # arbace/x\n' > "$t/planted/bin/x"
[ "$(unkeyed "$t/planted")" = bin/x ] && ok "a script that prints with no key is found (the control)" || no "a script that prints with no key is not found"

echo "printer-key-test: $n checks, $([ $fail = 0 ] && echo "all ok" || echo "FAILED")"
exit $fail
