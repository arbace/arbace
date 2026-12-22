#!/bin/bash
# The lists of Go packages closed under imports: a script that prints or copies a fixed list of arbace's Go packages
# (go/arbace/X.ae) into a module, and arbace.j2g.main's copy into the program, must name every arbace package one of them
# imports, or the module compiles nowhere ("package arbace/X is not in std") and only its own build says so, a day later
# (2026-12-22: corebound imported scm and coreflat a64i and x86i, and bin/pyi's AOT module did not compile). Read from the
# forms' :imports, without Go; a package's _test files out, as every module leaves them. ROOT: another tree (a control by hand).
# Usage: bash test/gate/go-packages-test.bash [ROOT]
set -uo pipefail -f
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
root=${1:-$root}
d=$(mktemp -d "$TMPDIR/go-packages.XXXXXX"); trap 'rm -rf "${d:?}"' EXIT
fails=0; n=0
bad() { echo "FAIL: $1"; fails=$((fails + 1)); }

# MODULE | FILE | the list's line, an extended regular expression (one line, or several) | packages the module has beside the list,
# DIR/** for DIR and every package below it, -DIR/** without them, =X a stand-in the script writes (its imports not read)
table='
pyi AOT module|bin/pyi|^    for p in ci crt clib .*; do$|py libm expat pyexpat pyssl pytls/** x509roots/fallback/bundle
pyi AOT module key|bin/pyi|^ +go/arbace/ci\.ae go/arbace/ci .*pyi/clib/aot_text|py libm expat pyexpat clib/** pytls/** x509roots/fallback/bundle
pyi runtime print|bin/pyi|^  for p in ci crt clib .*; do$|py libm expat pyexpat clib/ctypestest pyctypes pyssl pytls/** x509roots/fallback/bundle
pyi goi from source|bin/pyi|^  local ps=\(|^  .*exe_lists.*\|\| ps\+=\(|clib/** pyctypes pytls/**
the program (arbace.j2g.main)|arbace/j2g/main.ae|^ +_ \(doseq \[pk \["crt"|^ +"clib" "clib/ctypestest"|^ +"clib/bzip2" "clib/xz"|clib/** pytls/** goi jrt repr/** x509roots/fallback/bundle
python-build|bin/lib/core/python-build|^  for p in py libm|corepy pytls/**
bound-build|bin/lib/core/bound-build|^pkgs=|^for p in py expat|js/** -js/bun/** -js/page/wasm/** -js/whatwg/** pytls/**
flat-build|bin/lib/core/flat-build|^pkgs=|
shared-place|bin/lib/core/shared|^  for p in crt ci emu|
managed-build|bin/lib/core/managed-build|^pkgs=|
managed-ocaml|bin/lib/core/managed-ocaml|^  for p in libm|
managed-haskell|bin/lib/core/managed-haskell|^  for p in hs |
ocaml-build|bin/lib/core/ocaml-build|^for p in oi |coreocaml
haskell-build|bin/lib/core/haskell-build|^rt_pkgs=|corehs
cirun-build|bin/lib/ci/cirun-build|^  for p in crt ci|
cinterp-check|bin/lib/ci/cinterp-check|^for p in crt ci|=jrt
oi AOT module|bin/oi|^    for p in oicapi ci crt libm; do$|oi
hsi runtime|bin/hsi|^RT_PKGS=|^  local pk="\$RT_PKGS|
si natives|bin/si|^    for p in scm scminterp|=jrt
si fma|bin/si|^  for p in scm libm|
'
# a script that prints a package of go/arbace and is no row, with the reason
other='
bin/goi goi'"'"'s own table and tests, a file at a time
bin/lib/core/corejrt-build corejrt beside the whole program'"'"'s module
bin/lib/core/js-build corejs beside the whole print of jsi'"'"'s packages
bin/lib/core/js-bun-build corejs beside the whole print of jsi'"'"'s packages
bin/lib/core/js-shim-build corejs beside the whole print of jsi'"'"'s packages
bin/lib/core/managed-compile coremanaged into si'"'"'s AOT module
bin/lib/core/wasm-build corewasm beside the whole print of wai'"'"'s packages
bin/lib/jsi/idl.bash one package, generated, compared
bin/lib/jsi/lower.bash the lowering'"'"'s packages alone, run by its own check
bin/pyi-clib one library'"'"'s node program
'

# below DIR: DIR and every package below it
below() { (cd "$root/go/arbace" && { [ ! -f "$1.ae" ] || echo "$1"; find "$1" -name '*.ae' 2>/dev/null; }) | sed 's/\.ae$//' | while read -r p; do
  [ -d "$root/go/arbace/$p" ] && [ -f "$root/go/arbace/$p.ae" ] && echo "$p"; done; }
# imports X: imp[X], the arbace packages the package X's files import (its own directory's, not its subpackages' descriptors, no test)
declare -A imp
imports() {
  local f fs=()
  [ -z "${imp[$1]+x}" ] || return 0
  while IFS= read -r f; do case $f in *_test.ae) ;; *) [ -d "${f%.ae}" ] || fs+=("$f") ;; esac; done < <(find "$root/go/arbace/$1" -maxdepth 1 -name '*.ae' 2> /dev/null)
  imp[$1]=$([ ${#fs[@]} = 0 ] || grep -ohE '\[[^][" ]+ "arbace/[A-Za-z0-9_/]+"\]' "${fs[@]}" | sed 's/.*"arbace\/\(.*\)"\]/\1/' | LC_ALL=C sort -u | tr '\n' ' ')
}
# closed NAME PKG...: each import of a package of the list in it
closed() {
  local nm=$1 p q miss=; local -A have=(); shift
  for p in "$@"; do have[${p#=}]=1; done
  for p in "$@"; do
    case $p in =*) continue ;; esac
    imports "$p"; for q in ${imp[$p]}; do [ -n "${have[$q]:-}" ] || miss+=" $q (of $p)"; done
  done
  n=$((n + 1))
  if [ -z "$miss" ]; then echo "ok:   $nm: ${#have[@]} packages, closed under imports"; else bad "$nm: not in its list:$miss"; fi
}
# listed FILE RE...: the packages of the lines RE of FILE (a word that names a file go/arbace/WORD.ae), each RE on some line
listed() {
  local f=$1 re w; shift
  for re in "$@"; do
    grep -E -- "$re" "$root/$f" > "$d/lines" || { echo "!$re"; continue; }
    for w in $(tr -c 'A-Za-z0-9_/.\n-' ' ' < "$d/lines"); do w=${w#go/arbace/}; w=${w%.ae}; [ -f "$root/go/arbace/$w.ae" ] && echo "$w"; done
  done
}
while IFS= read -r row; do
  [ -n "$row" ] || continue
  # the regular expressions hold no " |" of their own: the fields between the file and the last are the lines
  IFS='|' read -ra fs <<< "$(sed 's/\\|\\|/\x01/g' <<< "$row")|"
  last=$((${#fs[@]} - 1)); res=()
  for ((i = 2; i < last; i++)); do [ -z "${fs[i]}" ] || res+=("$(sed 's/\x01/\\|\\|/g' <<< "${fs[i]}")"); done
  ps=$(listed "${fs[1]}" "${res[@]}")
  if grep -q '^!' <<< "$ps"; then bad "${fs[0]}: no line of ${fs[1]} matches $(grep '^!' <<< "$ps" | tr '\n' ' '): the list moved, its row here with it"; continue; fi
  for x in ${fs[last]}; do
    case $x in
      -*) ps=$(grep -vxE "${x:1:${#x}-4}(/.*)?" <<< "$ps") ;;
      */\*\*) ps+=$'\n'$(below "${x%/\*\*}") ;;
      *) ps+=$'\n'$x ;;
    esac
  done
  closed "${fs[0]}" $ps
done <<< "$table"

# every script that prints a package of go/arbace is a row, or named with its reason
for f in $(cd "$root" && grep -rlE 'repr-go"? print.*go/arbace/' bin | LC_ALL=C sort); do
  if grep -qF "|$f|" <<< "$table" || grep -q "^$f " <<< "$other"; then :
  else bad "$f prints packages of go/arbace and is no row of this test"; fi
done
# the control: corebound importing si's machine again
out=$(imports corebound; imp[corebound]+=" scm"; closed control corebound coreflat ci crt)
[ "$out" = "FAIL: control: not in its list: scm (of corebound)" ] && echo "ok:   control: an import outside the list is named" || bad "the control: $out"
if [ $fails = 0 ]; then echo "go-packages-test: $n lists closed under imports"; else echo "FAIL: go-packages-test, $fails failures"; exit 1; fi
