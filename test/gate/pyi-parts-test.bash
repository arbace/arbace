#!/bin/bash
# gate-tests: light
# Parts of bin/pyi, cut out of its text and run by themselves beside stand-ins (no executable, no Python program, seconds):
#  1. runtime_from_source: which packages goi takes from the checkout, by what differs from the executable's commit (a made-up repository
#     and executable). A package that registers its modules with the runtime (pyctypes, clib's worlds, the glue of _bz2, _lzma and _zstd)
#     is never taken without go/arbace/py: beside the compiled py the compiled copy stayed the one that ran, while bin/pyi said the
#     checkout's was interpreted (2026-12-30)
#  2. check --aot: what a run that was cut off left of a program (its directory NAME.aot.cwd too) is removed, and no other program's
# Usage: test/gate/pyi-parts-test.bash [PYI-SCRIPT]
set -u
here=$(cd "$(dirname "$0")/../.." && pwd)
pyi=${1:-$here/bin/pyi}
mkdir -p "${TMPDIR:-$here/.tmp/tmp}"
t=$(mktemp -d "${TMPDIR:-$here/.tmp/tmp}/pyi-parts.XXXXXX") || exit 2
trap 'rm -rf "${t:?}"' EXIT
bad=0
ok() { echo "ok   $*"; }
no() { bad=$((bad + 1)); echo "FAIL $*"; }
cut_fn() { local f; for f; do grep -q "^$f() {" "$pyi" || { echo "FAIL bin/pyi has no $f" >&2; exit 1; }; sed -n "/^$f() {/,/^}/p" "$pyi"; done; }

# ---- 1. runtime_from_source
r=$t/repo; mkdir -p "$r"/go/arbace
for p in py libm ci crt clib pyctypes pybz2 pylzma pyzstd corebound coreflat coreread; do mkdir "$r/go/arbace/$p"; echo "($p)" > "$r/go/arbace/$p.ae"; echo 1 > "$r/go/arbace/$p/a.ae"; done
(cd "$r" && git init -q . && git add -A && git -c user.name=t -c user.email=t@t commit -qm one) > "$t/git.log" 2>&1 || { cat "$t/git.log"; exit 2; }
c=$(git -C "$r" rev-parse HEAD)
printf '#!/bin/sh\ncase $2 in *arbace.version*) echo "{:commit \\"%s\\" :dirty false}" ;; *) echo true ;; esac\n' "$c" > "$t/exe"; chmod +x "$t/exe"
{ echo 'set -euo pipefail; die() { echo "die: $*" >&2; exit 1; }'; echo "root=$r WORK=$t/work; arbace_exe() { echo $t/exe; }"
  cut_fn exe_version runtime_c_from_source runtime_clib_from_source exe_lists runtime_from_source
  echo 'runtime_from_source check; echo "$ARBACE_GOI_FROM_SOURCE"'; } > "$t/rfs"
glue=arbace/pybz2,arbace/pylzma,arbace/pyzstd
clib=arbace/clib,arbace/clib/xz  # xz's node program is a package that the executable lists too (quick-start-0101): from the checkout with the rest
decides() {  # WANT PACKAGE...: with PACKAGE... changed in the checkout (sorted lists compared)
  local want=$1 p got; shift
  for p; do echo 2 > "$r/go/arbace/$p/a.ae"; done
  got=$(env -u ARBACE_GOI_FROM_SOURCE -u PYI_RUNTIME -u PYI_RUNTIME_NOTED bash "$t/rfs" 2> "$t/err" | tr ',' '\n' | LC_ALL=C sort | tr '\n' ' ')
  git -C "$r" checkout -q -- .
  want=$(tr ',' '\n' <<< "$want" | LC_ALL=C sort | tr '\n' ' ')
  [ "$got" = "$want" ] && ok "changed: ${*:-nothing}: from source: ${got% }" || no "changed: ${*:-nothing}: from source '$got', not '$want' $(head -2 "$t/err")"
}
decides ""
decides arbace/py,arbace/pyctypes,$glue pyctypes
decides arbace/py,arbace/pyctypes,$glue pybz2
decides arbace/py,arbace/pyctypes,$glue coreflat
decides arbace/py,$clib,arbace/pyctypes,$glue clib
decides arbace/py,arbace/pyctypes,$glue py
decides arbace/py,arbace/libm,arbace/pyctypes,$glue libm
decides arbace/py,arbace/ci,$clib,arbace/pyctypes,$glue ci
decides arbace/py,arbace/crt,arbace/ci,$clib,arbace/pyctypes,$glue crt

# ---- 2. check --aot on programs whose compile ends in a record (no executable is run), their directory holding what a cut-off run left
{ echo 'set -euo pipefail; die() { echo "die: $*" >&2; exit 1; }'; echo "root=$t AOT=$t/aot caller_pwd=$t"
  cut_fn cmd_check_aot
  cat <<'P'
aot_file() { echo "$root/$1"; }; aot_module() { :; }; aot_cache_trim() { :; }; outcome() { echo "0 x y"; }
aot_compile() { echo out > "$3.cout"; : > "$3.cerr"; echo 0 > "$3.crc"; }
aot_judge() { echo "judged $1"; }
cmd_check_aot --no-pyi --only a.py
P
} > "$t/aot.sh"
: > "$t/a.py"; mkdir -p "$t/aot/bin" "$t/aot/check/a.py.aot.cwd/sub" "$t/aot/check/b.py.aot.cwd"; echo old > "$t/aot/check/a.py.aot.stats"; echo old > "$t/aot/check/b.py.aot.out"
st=0; bash "$t/aot.sh" > "$t/out" 2>&1 || st=$?
[ $st = 0 ] && grep -q '^judged ' "$t/out" && ok "check --aot goes on past a directory that a cut-off run left" || no "check --aot: status $st: $(tail -2 "$t/out")"
[ ! -e "$t/aot/check/a.py.aot.cwd" ] && [ ! -e "$t/aot/check/a.py.aot.stats" ] && ok "the program's own left files are gone" || no "left: $(ls "$t/aot/check")"
[ -d "$t/aot/check/b.py.aot.cwd" ] && [ -f "$t/aot/check/b.py.aot.out" ] && ok "another program's are kept" || no "another program's files are gone: $(ls "$t/aot/check")"

echo "pyi-parts-test: $bad failed"
[ $bad = 0 ]
