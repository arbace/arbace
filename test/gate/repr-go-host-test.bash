#!/bin/bash
# bin/lib/repr-go-host.bash's executable to run (gate-steps-1223): a stage 0 (CHECKOUT/target/seed/ARCH/arbace) is hard-linked into
# .tmp/repr-go-host/ and never compared again; any other executable is copied, since a build may write it in place while the copy runs; a
# file left by a stopped run is never written through. On small stand-ins in a made-up checkout, each rule with its mutant. No executable.
# Usage: test/gate/repr-go-host-test.bash [LIB]   (another repr-go-host.bash to test)
set -uo pipefail
src=$(cd "$(dirname "$0")/../.." && pwd)
lib=${1:-$src/bin/lib/repr-go-host.bash}
export TMPDIR=${TMPDIR:-$src/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/repr-go-host-test.XXXXXX") || exit 2; trap 'rm -rf "${t:?}"' EXIT
n=0 bad=0
ok() { n=$((n + 1)); echo "ok   $1"; }
no() { n=$((n + 1)) bad=$((bad + 1)); echo "FAIL $1"; }
is() { local w=$1; shift; if "$@"; then ok "$w"; else no "$w"; fi; }

fresh() {  # a checkout with a stage 0 and a built executable, and a cmp that writes down each call
  rm -rf "$t/r" "$t/path"; mkdir -p "$t/r/bin/lib" "$t/r/arbace" "$t/r/target/seed/amd64" "$t/r/target/arbace-go/amd64" "$t/path"
  cp "$src"/bin/lib/{root-guard,host}.bash "$t/r/bin/lib/"; cp "$lib" "$t/r/bin/lib/repr-go-host.bash"
  echo 0 > "$t/r/VERSION" # what root-guard asks of a checkout without .git
  seed=$t/r/target/seed/amd64/arbace built=$t/r/target/arbace-go/amd64/arbace run=$t/r/.tmp/repr-go-host/arbace
  echo stage-0 > "$seed"; echo built-1 > "$built"; chmod +x "$seed" "$built"
  printf '#!/bin/bash\necho cmp >> %q\nexec %q "$@"\n' "$t/cmps" "$(command -v cmp)" > "$t/path/cmp"; chmod +x "$t/path/cmp"; : > "$t/cmps"
}
host() { (root=$t/r; PATH=$t/path:$PATH; REPR_GO_EXE=$1; . "$t/r/bin/lib/repr-go-host.bash" && ${2:-true} && repr_go_host_exe) > "$t/out" 2> "$t/err2"; }
leave() { mkdir -p "$t/r/.tmp/repr-go-host"; ln "$seed" "$t/r/.tmp/repr-go-host/arbace.new.$$"; } # $$ is this shell's in a subshell too

checks() {
  fresh
  is "stage 0: its path printed" eval 'host "$seed" && [ "$(cat "$t/out")" = "$run" ]'
  is "stage 0: a link, no copy" [ "$seed" -ef "$run" ]
  : > "$t/cmps"; is "again: nothing compared" eval 'host "$seed" && [ ! -s "$t/cmps" ]'
  cp "$seed" "$t/new"; echo stage-0b > "$t/new"; chmod +x "$t/new"; mv -f "$t/new" "$seed"
  is "the one that runs stays when stage 0 is replaced" grep -qx stage-0 "$run"
  is "the next call takes the new stage 0" eval 'host "$seed" && [ "$seed" -ef "$run" ]'
  is "a built executable: a copy" eval 'host "$built" && grep -qx built-1 "$run" && [ ! "$built" -ef "$run" ]'
  echo built-2 > "$built"; is "the built one written in place: the copy unchanged" grep -qx built-1 "$run"
  is "and refreshed at the next call" eval 'host "$built" && grep -qx built-2 "$run"'
  is "stage 0 not written by any of it" grep -qx stage-0b "$seed"
  is "a link left by a stopped run: stage 0 not written through it" eval 'host "$built" leave; echo built-3 > "$built"; host "$built" leave && grep -qx built-3 "$run" && grep -qx stage-0b "$seed"'
  # same bytes as stage 0, another file: the old whole copy is replaced by a link
  fresh; mkdir -p "${run%/*}"; cp "$seed" "$run"; is "an old copy of stage 0 gives way to a link" eval 'host "$seed" && [ "$seed" -ef "$run" ]'
  is "nothing left beside it" [ "$(ls "${run%/*}" | grep -c 'arbace.new')" = 0 ]
  is "no such executable: refused" eval '! host "$t/none"'
}
checks
if [ $# = 0 ]; then
  whole=$lib
  mutant() {  # mutant SED-EXPR WHAT: the library changed must fail a check
    sed -E "$1" "$whole" > "$t/mutant.bash"
    if cmp -s "$whole" "$t/mutant.bash"; then no "mutant ($2): the expression changes nothing"; return; fi
    if "$0" "$t/mutant.bash" > "$t/mutant.out" 2>&1; then no "mutant survives ($2)"; else ok "mutant caught: $2 ($(grep -c '^FAIL' "$t/mutant.out") failed)"; fi
  }
  mutant '/-ef "\$dir\/arbace"/d' "the same file compared or linked again"
  mutant 's/\*\/target\/seed\/\*\/arbace\)/*)/' "a built executable linked"
  mutant '/^ *rm -f "\$new"/d' "a leftover link written through"
  mutant 's/&& ln "\$exe" "\$new"/\&\& false/' "stage 0 copied"
fi
echo "repr-go-host-test: $n checks, $bad failed"
[ $bad = 0 ]
