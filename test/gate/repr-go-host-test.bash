#!/bin/bash
# bin/lib/repr-go-host.bash's executable to run (gate-steps-1223, host-link-1224): .tmp/repr-go-host/arbace is a hard link of the executable,
# stage 0 or a built one (bin/lib/host.bash, arbace_host_held), and a second call does nothing; another executable in its place is taken by
# the next call and leaves the running file whole; a file left by a stopped run is never written through. On small stand-ins in a made-up
# checkout, each rule with its mutant. host-seed-test.bash's 16 has the helper alone. No executable.
# Usage: test/gate/repr-go-host-test.bash [LIB]   (another host.bash to test)
set -uo pipefail
src=$(cd "$(dirname "$0")/../.." && pwd)
lib=${1:-$src/bin/lib/host.bash}
export TMPDIR=${TMPDIR:-$src/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/repr-go-host-test.XXXXXX") || exit 2; trap 'rm -rf "${t:?}"' EXIT
n=0 bad=0
ok() { n=$((n + 1)); echo "ok   $1"; }
no() { n=$((n + 1)) bad=$((bad + 1)); echo "FAIL $1"; }
is() { local w=$1; shift; if "$@"; then ok "$w"; else no "$w"; fi; }

fresh() {  # a checkout with a stage 0 and a built executable; a cmp and an ln that write down each call; $t/noln: an ln that fails
  rm -rf "$t/r" "$t/path" "$t/noln"; mkdir -p "$t/r/bin/lib" "$t/r/arbace" "$t/r/target/seed/amd64" "$t/r/target/arbace-go/amd64" "$t/path" "$t/noln"
  cp "$src"/bin/lib/{root-guard,repr-go-host}.bash "$t/r/bin/lib/"; cp "$lib" "$t/r/bin/lib/host.bash"
  echo 0 > "$t/r/VERSION" # what root-guard asks of a checkout without .git
  seed=$t/r/target/seed/amd64/arbace built=$t/r/target/arbace-go/amd64/arbace run=$t/r/.tmp/repr-go-host/arbace
  echo stage-0 > "$seed"; echo built-1 > "$built"; chmod +x "$seed" "$built"
  for c in cmp ln; do printf '#!/bin/bash\necho %s >> %q\nexec %q "$@"\n' $c "$t/calls" "$(command -v $c)" > "$t/path/$c"; done
  printf '#!/bin/bash\nexit 1\n' > "$t/noln/ln"; chmod +x "$t"/path/* "$t/noln/ln"; : > "$t/calls"
}
host() { (root=$t/r; PATH=$t/path:$PATH; REPR_GO_EXE=$1; . "$t/r/bin/lib/repr-go-host.bash" && repr_go_host_exe) > "$t/out" 2> "$t/err2"; }
new() { echo "$1" > "$t/new"; chmod +x "$t/new"; mv -f "$t/new" "$2"; } # another executable in 2's place, as bin/seed's and go build's are: another file
# the helper in one shell, whose own leftover (its PID's) is a link of stage 0, where no link can be made
left() { (root=$t/r; . "$t/r/bin/lib/host.bash"; ln "$seed" "$run.new.$BASHPID"; PATH=$t/noln:$PATH; arbace_host_link "$built" "$run") > "$t/out" 2>&1; }

checks() {
  fresh
  is "stage 0: its path printed" eval 'host "$seed" && [ "$(cat "$t/out")" = "$run" ]'
  is "stage 0: a link, no copy" [ "$seed" -ef "$run" ]
  : > "$t/calls"; is "again: nothing compared, nothing linked" eval 'host "$seed" && [ ! -s "$t/calls" ]'
  exec 7< "$run"; new stage-0b "$seed"
  is "the one that runs stays when stage 0 is replaced" grep -qx stage-0 "$run"
  is "the next call takes the new stage 0" eval 'host "$seed" && [ "$seed" -ef "$run" ]'
  is "and the file a run holds is still the old one" eval '[ "$(cat <&7)" = stage-0 ]'; exec 7<&-
  is "a built executable: a link too" eval 'host "$built" && [ "$built" -ef "$run" ]'
  new built-2 "$built"; is "the built one built again: the old one stays" grep -qx built-1 "$run"
  is "and the new one taken at the next call" eval 'host "$built" && grep -qx built-2 "$run"'
  is "a link left by a stopped run, where no link can be made: the copy not written through it" eval 'new built-3 "$built"; left && grep -qx built-3 "$run" && grep -qx stage-0b "$seed"'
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
  mutant '/"\$exe" -ef "\$2"/d' "the same file linked again"
  mutant 's/if ! ln "\$exe" "\$new"/if true/' "a copy for a link"
  mutant '0,/^  rm -f "\$new"$/{/^  rm -f "\$new"$/d}' "a leftover link written through"
  mutant 's/^  mv -f "\$new" "\$2"$/  cat "$new" > "$2"; rm -f "$new"/' "the running file written in place"
fi
echo "repr-go-host-test: $n checks, $bad failed"
[ $bad = 0 ]
