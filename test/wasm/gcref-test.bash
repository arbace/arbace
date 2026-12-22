#!/bin/bash
# The fixture of after-tag item 285 (bin/lib/wai/go-run.bash's gorun_ref): gc's reference for `bin/wai go` is built for the host's
# arch, its key holds the arch (linux/amd64's stays goi's key), and an exec-format failure (status 126, the shell's "cannot execute
# binary file" / "Exec format error") is never a verdict: never cached, and a cached one is not taken. On the arm64 host 41
# linux/amd64 references had been cached as gc's status 126, so 38 of the 49 essential programs were skips.
#
# Usage: bash test/wasm/gcref-test.bash   (builds $GOROOT/test/helloworld.go with TamaGo's go, GOPROXY=off, into a store under
# $TMPDIR: never the shared one; the Go cache kept in $TMPDIR/gcref-test-gocache between runs)
#   A  a reference with gc's verdict for the host's arch; the same entry poisoned (status 126, the shell's line) is not taken
#      but rebuilt in its place
#   B  a reference for the other arch (WAI_GO_GCARCH) cannot be executed here: a fail row, nothing cached
#   C  the key holds the arch: on a host that is not amd64 the entry is not at the arch-less key (goi's), on amd64 it is
set -uo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
goroot=${ARBACE_GOROOT:-/root/tamago-go}
t=$(mktemp -d "$TMPDIR/gcref-test.XXXXXX")
main=$t/main
mkdir -p "$main/.tmp/wai-go" "$TMPDIR/gcref-test-gocache"
. "$root/bin/lib/wai/go-run.bash" || exit 1
gorun_dir=$main/.tmp/wai-go
: > "$gorun_dir/empty"
ln -s "$TMPDIR/gcref-test-gocache" "$gorun_dir/gocache-linux"
export GOPROXY=off CGO_ENABLED=0
fails=0
ok() { echo "ok: $1"; }
bad() { echo "FAIL: $1"; fails=$((fails + 1)); }
p=helloworld.go
host=$(gorun_gc_arch 2>/dev/null || echo amd64)
case $host in amd64) other=arm64 ;; *) other=amd64 ;; esac

# A
tmo= bflags=() args=() files=() why=
gorun_parse "$p" || { echo "FAIL: $p: $why"; exit 1; }
gorun_ref "$p" > "$t/a1.row"; st=$?
if [ $st = 0 ] && [ "$(cat "$ref/exit" 2>&1)" = 0 ] && [ "$(cat "$ref/golden" 2>&1)" = ok ]; then
  ok "A: gc's reference for linux/$host has a verdict (status 0, the golden .out)"
else
  bad "A: gc's reference for linux/$host: rc $st, status $(cat "$ref/exit" 2>&1), $(head -c 160 "$ref/err.raw" 2>&1; cat "$t/a1.row")"
fi
aref=$ref
if [ -d "$aref" ]; then
  echo 126 > "$aref/exit"; echo "limited: line 1: $aref.tmp.1/exe: cannot execute binary file: Exec format error" > "$aref/err.raw"
  gorun_ref "$p" > "$t/a2.row"; st=$?
  if [ $st = 0 ] && [ "$ref" = "$aref" ] && [ "$(cat "$aref/exit" 2>&1)" = 0 ]; then
    ok "A: the poisoned entry (status 126, Exec format error) is not taken: rebuilt in its place, status 0"
  else
    bad "A: the poisoned entry: rc $st, status $(cat "$ref/exit" 2>&1) at ${ref#$t/}"
  fi
fi

# B
before=$(ls "$gorun_dir/gcref" 2>/dev/null | grep -vc '\.tmp\.')
WAI_GO_GCARCH=$other gorun_ref "$p" > "$t/b.row"; st=$?
after=$(ls "$gorun_dir/gcref" 2>/dev/null | grep -vc '\.tmp\.')
n126=$(cat "$gorun_dir"/gcref/*/exit 2>/dev/null | grep -c '^126$')
if [ $st = 1 ] && grep -q 'cannot be executed here' "$t/b.row" && [ "$before" = "$after" ] && [ "$n126" = 0 ]; then
  ok "B: linux/$other's reference cannot be executed here: a fail row, nothing cached ($(cut -f3 "$t/b.row" | cut -c1-80))"
else
  bad "B: linux/$other: rc $st, entries $before -> $after, $n126 cached with status 126, row: $(cat "$t/b.row")"
fi

# C
key0=$( { cat "$goroot/VERSION"; for x in "${files[@]}"; do echo "$x"; cat "$goroot/test/$x"; done
          echo "flags:"; printf '%s\n' ${bflags[@]+"${bflags[@]}"}; echo "args:"; printf '%s\n' ${args[@]+"${args[@]}"}
          declare -f stderr_head run_env; } | sha256sum | cut -c1-24)
if [ "$host" = amd64 ]; then
  if [ "${aref##*/}" = "$key0" ]; then ok "C: on amd64 the key is goi's"; else bad "C: on amd64 the key ${aref##*/} is not goi's $key0"; fi
elif [ -n "$aref" ] && [ "${aref##*/}" != "$key0" ]; then
  ok "C: the key holds the arch: linux/$host's ${aref##*/}, not the arch-less $key0"
else
  bad "C: linux/$host's reference is at the arch-less key $key0"
fi

rm -rf "$t"
if [ $fails = 0 ]; then echo "gcref-test: all pass"; else echo "gcref-test: $fails failed"; exit 1; fi
