#!/bin/bash
# bin/jrt build and test, whole: the packages whose module is not go/'s alone (module_left_out) are taken out by name and every other one
# stays; one that the module lacks is an error, and --package refuses one with where it is built. The two functions cut out of bin/jrt's
# text, over a made-up module (no Go, no executable, a second); and the list against go/'s forms: each names a package there, and no other
# package imports one of the module's own that go/ and x509roots/ do not hold. Usage: test/gate/jrt-packages-test.bash [JRT-SCRIPT]
set -u
here=$(cd "$(dirname "$0")/../.." && pwd)
jrt=${1:-$here/bin/jrt}
mkdir -p "${TMPDIR:-$here/.tmp/tmp}"
t=$(mktemp -d "${TMPDIR:-$here/.tmp/tmp}/jrt-packages.XXXXXX") || exit 2
trap 'rm -rf "${t:?}"' EXIT
bad=0
ok() { echo "ok   $*"; }
no() { bad=$((bad + 1)); echo "FAIL $*"; }
sed -n '/^module_left_out=(/,/)$/p; /^leave_out() {/,/^}/p; /^targets() {/,/^}/p' "$jrt" > "$t/fns"
grep -q '^leave_out() {' "$t/fns" || { echo "FAIL bin/jrt takes no package out of its module by name"; exit 1; }
[ "$(grep -c '^ *else print_module\|; else print_module "\$mod"; leave_out "\$mod/mod" || exit 1; fi$' "$jrt")" = 2 ] && ok "build and test both call it" || no "build and test do not both call leave_out"
run() { ( set -euo pipefail; pkgs=(); prog=; . "$t/fns"; "$@" ) > "$t/out" 2>&1; st=$?; }
left=$(. "$t/fns"; printf '%s\n' "${module_left_out[@]%%:*}")
module() { rm -rf "$t/mod"; local p; for p in jrt jsi jsi/bun/sub goi $left; do mkdir -p "$t/mod/$p"; echo "package x" > "$t/mod/$p/a.go"; done; }

module; run leave_out "$t/mod"
have=$(cd "$t/mod" && find . -name '*.go' | LC_ALL=C sort | tr '\n' ' ')
[ $st = 0 ] && [ "$have" = "./goi/a.go ./jrt/a.go ./jsi/a.go ./jsi/bun/sub/a.go " ] && ok "left out: $(echo $left); a package above one and one below it stay" || no "status $st, the module holds $have $(cat "$t/out")"
[ "$(grep -c '^== left out: .*: .*bin/' "$t/out")" = "$(wc -w <<< "$left" | tr -d ' ')" ] && ok "each is said, with where it is built" || no "said: $(cat "$t/out")"
module; rm -rf "$t/mod/corejrt"; run leave_out "$t/mod"
[ $st != 0 ] && grep -q 'corejrt is left out by name' "$t/out" && ok "one that the module lacks is an error" || no "a stale list: status $st $(cat "$t/out")"
one() { pkgs=("$1"); shift; "$@"; }
module; run one jrt leave_out "$t/mod"; [ $st = 0 ] && [ -f "$t/mod/corejrt/a.go" ] && ok "--package's own list is left as it is" || no "--package: status $st"
for p in $left; do
  run one "./$p" targets; w=$(sed -n "s|^bin/jrt: --package ./$p: .*: \\(bin/[^ ]*\\).*|\\1|p" "$t/out")
  [ $st = 2 ] && [ -n "$w" ] && [ -f "$here/$w" ] && ok "--package $p is refused, its place $w" || no "--package $p: status $st $(cat "$t/out")"
done
run one jsi targets; [ $st = 0 ] && [ "$(tr '\n' ' ' < "$t/out")" = "-p 1 ./jsi " ] && ok "--package jsi is taken" || no "--package jsi: $st $(cat "$t/out")"

# the forms: every package of go/arbace is built from go/ and x509roots/ alone, but those of the list and the programs under cmd/
for p in $left; do [ -f "$here/go/arbace/$p.ae" ] || no "no package go/arbace/$p.ae"; done
(cd "$here/go" && find arbace -name '*.ae' | sed 's/\.ae$//'; cd "$here/x509roots/go" && find arbace -name '*.ae' | sed 's/\.ae$//') | LC_ALL=C sort > "$t/held"
grep -roE '\[[A-Za-z0-9_.]+ "arbace/[A-Za-z0-9_/]+"' "$here/go/arbace" --include='*.ae' | sed -E "s|^$here/go/arbace/([^:]*):.* \"(.*)\"|\1 \2|" | LC_ALL=C sort -u > "$t/imports"
[ "$(wc -l < "$t/imports")" -gt 100 ] || no "only $(wc -l < "$t/imports") imports found: this test reads the forms wrongly"
while read -r f q; do
  grep -qxF "$q" "$t/held" && continue
  case $f in cmd/*) continue ;; esac
  for p in $left; do case $f in "$p"/*|"$p.ae") continue 2 ;; esac; done
  no "go/arbace/$f imports $q, which neither go/ nor x509roots/ holds: its package belongs in module_left_out"
done < "$t/imports"
echo "jrt-packages-test: $bad failed"
[ $bad = 0 ]
