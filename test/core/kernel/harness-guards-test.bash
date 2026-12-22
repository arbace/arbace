#!/bin/bash
# The run harnesses' guards (queue 730, after 724's `cp -r /.`): a path the harness clears or writes, built from an argument or
# the environment, is refused before anything is removed. Each case runs a copy of bin/ in a scratch tree under .tmp/ (its
# own root, so its own .tmp/core-kernel), with a sentinel directory where the unchecked name would lead; the sentinel must
# survive and the refusal must say why. Then the controls: the same case on a copy whose guard line (the one marked
# "queue 730") is dropped must lose the sentinel (inside the scratch tree), or the case proves nothing.
#   scheme    bin/core-kernel scheme --corpus ../x: $work/scheme/../x is $work/x (bin/lib/core/scheme's rm before 730)
#   go-idiom  GO_IDIOM_PKG=../keep: $mod/progs/../keep is the module's keep/ (stub go and gofmt, GO_IDIOM_MODULE a scratch
#             module). A bare .. is no test: rm refuses a path whose last part is .. (the sweep's "a value .." was harmless)
# Seconds, no executable of the checkout's; nothing outside the scratch tree is read for writing.
# Usage: test/core/kernel/harness-guards-test.bash
set -uo pipefail
here=$(cd "$(dirname "$0")/../../.." && pwd)
[ -n "$here" ] && [ -f "$here/VERSION" ] || { echo "harness-guards-test: no checkout found from $0" >&2; exit 2; }
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}
mkdir -p "$TMPDIR"
T=$here/.tmp/harness-guards-test
case $T in "$here"/.tmp/?*) ;; *) echo "harness-guards-test: the scratch tree $T is not under $here/.tmp" >&2; exit 2 ;; esac
rm -rf "$T"; mkdir -p "$T"
fail=0
ok() { echo "ok   $*"; }
bad() { echo "FAIL $*"; fail=1; }

# tree NAME: a scratch checkout $T/NAME (bin/ copied, VERSION for the root guard), its path printed
tree() {
  local t=$T/$1
  mkdir -p "$t"; cp -r "$here/bin" "$t/"; : > "$t/VERSION"; mkdir -p "$t/.tmp/tmp"
  printf '%s\n' "$t"
}
# unguard FILE: FILE's guards dropped (each a comment line marked "queue 730" and the line after it)
unguard() { awk '/queue 730/ { skip = 1; next } skip { skip = 0; next } 1' "$1" > "$1.new" && cat "$1.new" > "$1" && rm "$1.new"; }

# scheme TREE: --corpus ../x with si's light driver stubbed (the guard-less code reaches the rm only past that check)
scheme() {
  local t=$1
  # $work/scheme as any earlier run leaves it: the path scheme/../x resolves only through it
  mkdir -p "$t/.tmp/si" "$t/.tmp/core-kernel/x" "$t/.tmp/core-kernel/scheme"
  printf '#!/bin/sh\nexit 1\n' > "$t/.tmp/si/si-light"; chmod +x "$t/.tmp/si/si-light"; : > "$t/.tmp/si/psyntax.pp.ss"
  echo keep > "$t/.tmp/core-kernel/x/sentinel"
  (cd "$t" && TMPDIR=$t/.tmp/tmp bin/core-kernel scheme --corpus ../x) > "$t/out" 2>&1; echo $? > "$t/rc"
}
t=$(tree scheme); scheme "$t"
if [ -f "$t/.tmp/core-kernel/x/sentinel" ] && [ "$(cat "$t/rc")" = 2 ] && grep -q 'no corpus \.\./x' "$t/out"; then
  ok "scheme --corpus ../x refused (status 2), \$work/x kept: $(head -1 "$t/out")"
else bad "scheme --corpus ../x: status $(cat "$t/rc"), sentinel $([ -f "$t/.tmp/core-kernel/x/sentinel" ] && echo kept || echo GONE): $(head -2 "$t/out")"; fi
t=$(tree scheme-control); unguard "$t/bin/lib/core/scheme"; scheme "$t"
if [ ! -e "$t/.tmp/core-kernel/x/sentinel" ]; then ok "control: without the guard, --corpus ../x removes \$work/x (the scratch tree's)"
else bad "control: without the guard the sentinel survived (status $(cat "$t/rc")): the case proves nothing"; fi

# idiom TREE: GO_IDIOM_PKG=../keep on an empty directory, the module a scratch one holding keep/sentinel
idiom() {
  local t=$1 g=$1/goroot
  mkdir -p "$g/bin" "$t/mod/progs" "$t/mod/keep" "$t/src"; echo keep > "$t/mod/keep/sentinel"   # progs/ as a measured module has it
  printf '#!/bin/sh\nexit 0\n' > "$g/bin/go"; cp "$g/bin/go" "$g/bin/gofmt"; chmod +x "$g/bin/go" "$g/bin/gofmt"
  (cd "$t" && TMPDIR=$t/.tmp/tmp ARBACE_GOROOT=$g GO_IDIOM_MODULE=$t/mod GO_IDIOM_PKG=../keep bin/lib/core/go-idiom "$t/src") > "$t/out" 2>&1
  echo $? > "$t/rc"
}
t=$(tree idiom); idiom "$t"
if [ -f "$t/mod/keep/sentinel" ] && [ "$(cat "$t/rc")" = 2 ] && grep -q 'GO_IDIOM_PKG=\.\./keep is no package name' "$t/out"; then
  ok "go-idiom GO_IDIOM_PKG=../keep refused (status 2), the module's keep/ kept: $(head -1 "$t/out")"
else bad "go-idiom GO_IDIOM_PKG=../keep: status $(cat "$t/rc"), sentinel $([ -f "$t/mod/keep/sentinel" ] && echo kept || echo GONE): $(head -2 "$t/out")"; fi
t=$(tree idiom-control); unguard "$t/bin/lib/core/go-idiom"; idiom "$t"
if [ ! -e "$t/mod/keep/sentinel" ]; then ok "control: without the guard, GO_IDIOM_PKG=../keep removes the module's keep/ (the scratch tree's)"
else bad "control: without the guard the sentinel survived (status $(cat "$t/rc")): the case proves nothing"; fi

[ $fail = 0 ] && { rm -rf "$T"; echo "harness-guards-test: ok"; } || echo "harness-guards-test: FAIL ($T kept)"
exit $fail
