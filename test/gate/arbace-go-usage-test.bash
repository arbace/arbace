#!/bin/bash
# bin/arbace-go's arguments judged before anything is built (leftovers-1222 row 52): --help and any option it does not know, or
# an argument its option does not take, print the header (and what was wrong) with status 2 and build nothing. Until then they
# were taken for the program's own arguments, and a missing executable was built for them, outside the heavy lock; a word after
# --build or --fixpoint was ignored and the build run. On a copy in a scratch tree whose tools fail at once: a build that is
# started shows as target/arbace-go. The control: the program's own option (-e) does start one there. Seconds, no executable.
# Usage: test/gate/arbace-go-usage-test.bash [SCRIPT]   (default the checkout's bin/arbace-go)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}
mkdir -p "$TMPDIR"
T=$(mktemp -d "$TMPDIR/arbace-go-usage-test.XXXXXX") || exit 1
trap 'rm -rf "$T"' EXIT
real=${1:-$here/bin/arbace-go}
fail=0 n=0
ok() { n=$((n + 1)); echo "ok   $*"; }
bad() { n=$((n + 1)); echo "FAIL $*"; fail=1; }
F=$T/tree
mkdir -p "$F/bin"; ln -s "$here/bin/lib" "$F/bin/lib"; cp "$real" "$F/bin/arbace-go"; git init -q "$F"
printf '#!/bin/bash\nexit 1\n' > "$F/bin/goi"; cp "$F/bin/goi" "$F/bin/j2g"; cp "$F/bin/goi" "$T/host"; chmod +x "$F/bin/goi" "$F/bin/j2g" "$T/host"
mkdir -p "$T/goroot/bin"; cp "$T/host" "$T/goroot/bin/go"
run() { # ARG...: the status in st, the output in $T/out; no build before it
  rm -rf "${F:?}/target"
  (cd "$F" && env ARBACE_HOST_EXE="$T/host" J2G_GO_EXE="$T/host" ARBACE_GOROOT="$T/goroot" ARBACE_GATE_EXES="$T/exes" bash bin/arbace-go "$@") > "$T/out" 2>&1 < /dev/null
  st=$?
}
for a in --help -h '-?' --hlep --build-all "--build --help" "--build --pg0" "--build --pgo --more" "--gate --help" "--smoke --help" "--image x" \
         "--fixpoint --help" "--fixpoint --g1" "--gate-build --help" "--gate-build --cover --chek-cached" "--build-tests --help" "--build-java --help"; do
  # shellcheck disable=SC2086 # the arguments are plain words
  run $a
  if [ $st = 2 ] && [ ! -e "$F/target" ] && grep -q '^Usage: bin/arbace-go' "$T/out"; then ok "$a: the usage, status 2, nothing built"
  else bad "$a: status $st, $([ -e "$F/target" ] && echo "a build started" || echo "nothing built"): $(tail -1 "$T/out" | cut -c1-160)"; fi
done
run -e 1
[ $st = 1 ] && [ -d "$F/target/arbace-go" ] && ok "control: -e, the program's own, starts the build of a missing executable" || bad "control: -e: status $st: $(tail -1 "$T/out" | cut -c1-160)"
run --build --pgo
[ $st = 1 ] && [ -d "$F/target/arbace-go" ] && ok "control: --build --pgo starts a build" || bad "control: --build --pgo: status $st: $(tail -1 "$T/out" | cut -c1-160)"
echo "arbace-go-usage-test: $n checks, $([ $fail = 0 ] && echo ok || echo FAIL)"
exit $fail
