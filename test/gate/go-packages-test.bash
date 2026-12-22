#!/bin/bash
# The lists of Go packages closed under imports: a script that prints or copies a fixed list of arbace's Go packages
# (go/arbace/X.ae) into a module, and arbace.j2g.main's copy into the program, must name every arbace package one of them
# imports, or the module compiles nowhere ("package arbace/X is not in std") and only its own build says so, a day later
# (2026-12-22: corebound imported scm and coreflat a64i and x86i, and bin/pyi's AOT module did not compile). Read from the
# forms' :imports, without Go; a package's _test files out, as every module leaves them. ROOT: another tree (a control by hand).
# And goi's table (goi-table-1222): each arbace package that go/arbace/gotable.edn lists, and each it imports, is one that
# arbace.go.table/program-path? reads from go/, a listed one with forms in every configuration; else only a whole build's
# table step says "no forms of arbace/cix86", 22 minutes in.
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

# goi_table TABLE.ae GOTABLE.edn: the faults of goi's list, a line each, and last the count of the packages read
goi_table() {
  local names listed outs p q f l w plain; local -A seen=()
  # program-path?'s strings, after its argument vector (the doc string before it): one that ends in / is a prefix
  names=$(sed -n '/^(defn-* program-path?/,/^$/p' "$1" | sed '1,/^  \[^String p\]/d; s/;.*//' | grep -oE '"arbace[A-Za-z0-9_/]*"' | tr -d '"')
  listed=$(sed 's/;.*//' "$2" | tr '\n' ' ' | grep -oE '^[^:]*:packages +\[[^]]*\]' | grep -oE '"arbace[A-Za-z0-9_/]*"' | tr -d '"')
  outs=$(sed 's/;.*//' "$2" | tr '\n' ' ' | grep -oE ':packages-out-in +\{("[a-z0-9/]+" +\{("[^"]*" +"[^"]*" *)*\} *)*\}' | grep -oE '"arbace/[A-Za-z0-9_/]*" +"[^"]*"')
  [ -n "$names" ] && [ -n "$listed" ] || { echo "program-path? of $1 or :packages of $2 not found: they moved, this check with them"; return; }
  named() { local x; for x in $names; do case $x in */) [[ $1 == "$x"* ]] && return ;; *) [ "$1" = "$x" ] && return ;; esac; done; return 1; }
  while read -r p w; do
    [ -n "$p" ] || continue
    p=${p//\"/}; grep -qxF "$p" <<< "$listed" || echo "$p is in :packages-out-in and not in :packages"
    [ "$w" != '""' ] || echo "$p is in :packages-out-in with no reason"
  done <<< "$outs"
  # a file without a _GOOS or _GOARCH in its name or a build line is in every configuration
  for p in $listed; do
    f=$root/go/$p.ae; plain=
    [ -f "$f" ] && for l in $(sed -n 's/^(load "\([^"]*\)").*/\1/p' "$f"); do
      [[ $l =~ _(test|linux|tamago|darwin|windows|other|unix|amd64|arm64)$ ]] && continue
      l=$(dirname "$f")/$l.ae; [ -f "$l" ] && ! head -c 4000 "$l" | grep -q '"//go:build ' && { plain=1; break; }
    done
    [ -n "$plain" ] || echo "$p is listed and has no file that every configuration has"
  done
  set -- $listed
  while [ $# -gt 0 ]; do
    p=$1; shift; [ -z "${seen[$p]:-}" ] || continue; seen[$p]=1
    named "$p" || echo "program-path? does not name $p"
    [ "$p" = arbace ] || { imports "${p#arbace/}"; for q in ${imp[${p#arbace/}]}; do set -- "$@" "arbace/$q"; done; }
  done
  echo "${#seen[@]} packages"
}
T=$root/arbace/go/table.ae G=$root/go/arbace/gotable.edn
out=$(goi_table "$T" "$G")
if [[ $out =~ ^[0-9]+\ packages$ ]]; then echo "ok:   goi's table: $out listed or imported, each read from go/, the listed in every configuration"
else while IFS= read -r l; do [[ $l =~ ^[0-9]+\ packages$ ]] || bad "goi's table: ${l:-it said nothing}"; done <<< "$out"; fi
# the controls: program-path? without arbace/cix86 (as it was), a listed package without forms, one left out with no reason
sed '/^      (contains?/,/} p)$/s| "arbace/cix86"||' "$T" > "$d/table.ae"
sed 's|:packages \["arbace" |&"arbace/nosuch" |; s|\({"arbace/cix86" "\)[^"]*"|\1"|' "$G" > "$d/gotable.edn"
out=$(goi_table "$d/table.ae" "$d/gotable.edn" )
[ "$(sed '$d' <<< "$out")" = "arbace/cix86 is in :packages-out-in with no reason
arbace/nosuch is listed and has no file that every configuration has
program-path? does not name arbace/nosuch
program-path? does not name arbace/cix86" ] && echo "ok:   controls: goi's table: an unnamed package, one without forms and one out for no reason are named" || bad "goi's table's controls: $out"
if [ $fails = 0 ]; then echo "go-packages-test: $n lists closed under imports"; else echo "FAIL: go-packages-test, $fails failures"; exit 1; fi
