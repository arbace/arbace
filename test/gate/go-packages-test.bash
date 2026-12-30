#!/bin/bash
# The lists of Go packages closed under imports: a script that prints or copies a fixed list of arbace's Go packages
# (go/arbace/X.ae) into a module, and arbace.j2g.main's copy into the program, must name every arbace package one of them
# imports, or the module compiles nowhere ("package arbace/X is not in std") and only its own build says so, a day later
# (2026-12-22: corebound imported scm and coreflat a64i and x86i, and bin/pyi's AOT module did not compile). Read from the
# forms' :imports, without Go; a package's _test files out, as every module leaves them. ROOT: another tree (a control by hand).
# And goi's table (goi-table-1222): each arbace package that go/arbace/gotable.edn lists, and each it imports, is one that
# arbace.go.table/program-path? reads from go/, a listed one with forms in every configuration; else only a whole build's
# table step says "no forms of arbace/cix86", 22 minutes in.
# And none of those packages, which every build of an executable reads, stands in bin/lib/version.bash's arbace_crop_paths, the files every key
# leaves out: else a change of one leaves an old executable at an unchanged key (arbace/cix86, x86i and emu, 2026-12-22 to 28: out of the table since).
# And what the writer of a module (arbace.build.go) reads of go/ (leftovers-last-1222: bin/jrt test had printed no module since af3062046):
# a package has one package file, at go/PATH.ae, but for the files `beside` names; each embedded file of a package's :embed-files is where the
# writer takes it, with the digest the forms give.
# Usage: bash test/gate/go-packages-test.bash [ROOT]
set -uo pipefail -f
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
. "$root/bin/lib/core/ask.bash" # out_lacks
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
python-build|bin/lib/core/python-build|^  for p in py libm|coreread corepy pytls/**
bound-build|bin/lib/core/bound-build|^pkgs=|^for p in py expat|js/** -js/bun/** -js/page/wasm/** -js/whatwg/** pytls/**
flat-build|bin/lib/core/flat-build|^pkgs=|
shared-place|bin/lib/core/shared|^  for p in crt ci emu|
managed-build|bin/lib/core/managed-build|^pkgs=|
managed-ocaml|bin/lib/core/managed-ocaml|^  for p in libm|
managed-haskell|bin/lib/core/managed-haskell|^  for p in hs |
ocaml-build|bin/lib/core/ocaml-build|^for p in oi |coreocaml
haskell-build|bin/lib/core/haskell-build|^rt_pkgs=|coreread corehs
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
bin/lib/core/corejrt-build coreread and corejrt beside the whole program'"'"'s module
bin/lib/core/js-build coreread and corejs beside the whole print of jsi'"'"'s packages
bin/lib/core/js-bun-build coreread and corejs beside the whole print of jsi'"'"'s packages
bin/lib/core/js-shim-build coreread and corejs beside the whole print of jsi'"'"'s packages
bin/lib/core/managed-compile coreread and coremanaged into si'"'"'s AOT module
bin/lib/core/wasm-build coreread and corewasm beside the whole print of wai'"'"'s packages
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
out=$(imports corebound; imp[corebound]+=" scm"; closed control corebound coreflat coreread ci crt)
[ "$out" = "FAIL: control: not in its list: scm (of corebound)" ] && echo "ok:   control: an import outside the list is named" || bad "the control: $out"

# goi_table TABLE.ae GOTABLE.edn VERSION.bash: the faults of goi's list, a line each, and last the count of the packages read
goi_table() {
  local names listed outs p q f l w plain crops; local -A seen=()
  # program-path?'s strings, after its argument vector (the doc string before it): one that ends in / is a prefix
  names=$(sed -n '/^(defn-* program-path?/,/^$/p' "$1" | sed '1,/^  \[^String p\]/d; s/;.*//' | grep -oE '"arbace[A-Za-z0-9_/]*"' | tr -d '"')
  listed=$(sed 's/;.*//' "$2" | tr '\n' ' ' | grep -oE '^[^:]*:packages +\[[^]]*\]' | grep -oE '"arbace[A-Za-z0-9_/]*"' | tr -d '"')
  outs=$(sed 's/;.*//' "$2" | tr '\n' ' ' | grep -oE ':packages-out-in +\{("[a-z0-9/]+" +\{("[^"]*" +"[^"]*" *)*\} *)*\}' | grep -oE '"arbace/[A-Za-z0-9_/]*" +"[^"]*"')
  [ -n "$names" ] && [ -n "$listed" ] || { echo "program-path? of $1 or :packages of $2 not found: they moved, this check with them"; return; }
  crops=$(env -i PATH="$PATH" bash -c '. "$1"; printf "%s\n" "${arbace_crop_paths[@]}"' _ "$3")
  grep -qx 'go/arbace/a64i\.ae' <<< "$crops" || { echo "arbace_crop_paths of $3 not found: it moved, this check with it"; return; }
  # the file, or one in the directory, of package $1 by a pattern of the list (find -path's: * takes a / too)
  unkeyed() { local x; while IFS= read -r x; do [[ go/$1.ae == $x || go/$1/x.ae == $x ]] && return; done <<< "$crops"; return 1; }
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
      l=$(dirname "$f")/$l.ae; [ -f "$l" ] && out_lacks '"//go:build ' -- head -c 4000 "$l" && { plain=1; break; }
    done
    [ -n "$plain" ] || echo "$p is listed and has no file that every configuration has"
  done
  set -- $listed
  while [ $# -gt 0 ]; do
    p=$1; shift; [ -z "${seen[$p]:-}" ] || continue; seen[$p]=1
    named "$p" || echo "program-path? does not name $p"
    ! unkeyed "$p" || echo "arbace_crop_paths leaves $p out of every key, and the builds read it"
    [ "$p" = arbace ] || { imports "${p#arbace/}"; for q in ${imp[${p#arbace/}]}; do set -- "$@" "arbace/$q"; done; }
  done
  echo "${#seen[@]} packages"
}
T=$root/arbace/go/table.ae G=$root/go/arbace/gotable.edn V=$root/bin/lib/version.bash
out=$(goi_table "$T" "$G" "$V")
if [[ $out =~ ^[0-9]+\ packages$ ]]; then echo "ok:   goi's table: $out listed or imported, each read from go/ and in the keys, the listed in every configuration"
else while IFS= read -r l; do [[ $l =~ ^[0-9]+\ packages$ ]] || bad "goi's table: ${l:-it said nothing}"; done <<< "$out"; fi
# the controls: program-path? without arbace/libm, a listed package without forms, one left out with no reason; and
# arbace_crop_paths with libm and, only imported, coreflat
sed '/^      (contains?/,/} p)$/s| "arbace/libm"||' "$T" > "$d/table.ae"
sed 's|:packages \["arbace" |&"arbace/nosuch" |; s|^ :exclude-in |:packages-out-in {"tamago" {"arbace/libm" ""}} &|' "$G" > "$d/gotable.edn"
sed "s|^arbace_crop_paths=(|&go/arbace/libm.ae 'go/arbace/coreflat/*'|" "$V" > "$d/version.bash"
out=$(goi_table "$d/table.ae" "$d/gotable.edn" "$V")
[ "$(sed '$d' <<< "$out")" = "arbace/libm is in :packages-out-in with no reason
arbace/nosuch is listed and has no file that every configuration has
program-path? does not name arbace/nosuch
program-path? does not name arbace/libm" ] && echo "ok:   controls: goi's table: an unnamed package, one without forms and one out for no reason are named" || bad "goi's table's controls: $out"
out=$(goi_table "$T" "$G" "$d/version.bash" | LC_ALL=C sort)
[ "$(grep -v ' packages$' <<< "$out")" = "arbace_crop_paths leaves arbace/coreflat out of every key, and the builds read it
arbace_crop_paths leaves arbace/libm out of every key, and the builds read it" ] && echo "ok:   control: a listed package and one only imported are named when no key holds them" || bad "the keys' control: $out"

# a package file of another package than its place's, with the reason it is one (the writer leaves it out of a module)
beside='
go/arbace/hscompiled.ae one file more of arbace/hs, printed by bin/lib/core/managed-haskell into its own copy of hsi'"'"'s packages
'
# module_reads ROOT BESIDE: the faults of ROOT/go's package files, a line each, and last their counts
module_reads() {
  local f p at h src np=0 ne=0 left
  while IFS=$'\t' read -r f p; do
    np=$((np + 1))
    if [ "$f" = "go/$p.ae" ]; then :
    elif [ ! -f "$1/go/$p.ae" ]; then echo "$f is the package file of $p, whose place is go/$p.ae"
    elif ! grep -q "^$f ." <<< "$2"; then echo "$f is a second package file of $p, beside go/$p.ae"; fi
  done < <(cd "$1" && find go/arbace.ae go/arbace -name '*.ae' -print0 2> /dev/null | LC_ALL=C sort -z | xargs -0 awk '/^\(go\/package/ { on = 1 }
    on && match($0, /:path "[^"]*"/) { print FILENAME "\t" substr($0, RSTART + 7, RLENGTH - 8); on = 0; nextfile }')
  while read -r f _; do [ -z "$f" ] || [ -f "$1/$f" ] || echo "$f, named as a file beside a package, is no file"; done <<< "$2"
  while IFS= read -r f; do
    while read -r at h src; do
      ne=$((ne + 1)); p=${f%.ae}/$at; [ -f "$1/$p" ] || [ -z "$src" ] || p=$src
      if [ ! -f "$1/$p" ]; then echo "$f embeds $at: no file $p"
      elif [ "$h" != "$(sha256sum < "$1/$p" | cut -d' ' -f1)" ]; then echo "$f embeds $at: $p has not the digest the forms give"; fi
    done < <(grep -oE ':(test-)?embed-files \[(\["[^]]*\] *)*\]' "$1/$f" | grep -oE '\["[^]]*\]' | tr -d '[]"')
  done < <(cd "$1" && grep -srlE --include='*.ae' '^ *:(test-)?embed-files \[' go/arbace.ae go/arbace | LC_ALL=C sort)
  echo "$np package files, $ne embedded files"
}
out=$(module_reads "$root" "$beside")
if [[ $out =~ ^[1-9][0-9]*\ package\ files,\ [1-9][0-9]*\ embedded\ files$ ]]; then echo "ok:   the writer's reads: $out, each in its place"
else while IFS= read -r l; do [[ $l =~ ^[0-9]+\ package\ files,\ [0-9]+\ embedded ]] || bad "the writer's reads: $l"; done <<< "$out"; [[ $out == *$'\n'* ]] || bad "the writer's reads: $out"; fi
# the control: a tree of its own, each fault once
c=$d/tree; mkdir -p "$c/go/arbace/p" "$c/js"; echo x > "$c/js/x.ts"; echo y > "$c/go/arbace/p/y.txt"; hx=$(sha256sum < "$c/js/x.ts" | cut -d' ' -f1)
printf '(go/package p\n  :path "arbace/p"\n  :embed-files [["lib/x.ts" "%s" "js/x.ts"] ["lost.ts" "%s"] ["y.txt" "%s"]])\n' "$hx" "$hx" "$hx" > "$c/go/arbace/p.ae"
printf '(go/package p\n  :path "arbace/p")\n' | tee "$c/go/arbace/p2.ae" > "$c/go/arbace/p3.ae"; printf '(go/package q\n  :path "arbace/q")\n' > "$c/go/arbace/r.ae"
out=$(module_reads "$c" "go/arbace/p3.ae stated")
[ "$out" = "go/arbace/p2.ae is a second package file of arbace/p, beside go/arbace/p.ae
go/arbace/r.ae is the package file of arbace/q, whose place is go/arbace/q.ae
go/arbace/p.ae embeds lost.ts: no file go/arbace/p/lost.ts
go/arbace/p.ae embeds y.txt: go/arbace/p/y.txt has not the digest the forms give
4 package files, 3 embedded files" ] && echo "ok:   control: a second package file, one out of its place, an embedded file that is none and another's digest are named" || bad "the writer's reads' control: $out"
if [ $fails = 0 ]; then echo "go-packages-test: $n lists closed under imports"; else echo "FAIL: go-packages-test, $fails failures"; exit 1; fi
