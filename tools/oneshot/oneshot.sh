#!/bin/bash
# Queue 704's probes (doc/core/SPEC.md §19.3: a goroutine hand-off against iter.Pull's switch, and a suspended fiber's memory,
# on the core's evaluator against oi's effects and si's heap frames; the report: the queue's reports/704-one-shot-measurement.md).
#
#   tools/oneshot/oneshot.sh build     the probes built into .tmp/oneshot: gofib (Go alone: a channel hand-off, oi's hand-off
#                                      with its lock, iter.Pull), probe (tools/managedrun's and si's light driver's main with a
#                                      measure, over the packages bin/core-kernel managed-build prints), Gen.ae (gen.ml typed and
#                                      translated by Arbace's typer for oi); bin/si light, bin/oi build and bin/oi stdlib first
#   tools/oneshot/oneshot.sh run [OUT]  every experiment (switch at GOMAXPROCS 2, then 1 and 4; rr at 1, 1k, 10k, 100k live
#                                      fibers; mem at 1k, 10k, 100k, depth 0, and 1k, 10k at depth 20; enter), 5 interleaved
#                                      runs of each timing (3 of each memory), into OUT (default .tmp/oneshot/runs), then
#                                      analyze.py's tables
#   tools/oneshot/oneshot.sh retain [M]  queue 711's retention check (704-4, retain.py): one generator resumed M times (default
#                                      1,000,000) keeps the live heap flat on the heap route, the coroutines, si, and gen.sps
#                                      lowered onto the core; the negative control (a used :one continuation's frames kept)
#                                      must retain. Needs build's probe; lowers gen.sps (si's --aot-dump, the core's lowering)
#   tools/oneshot/oneshot.sh pool      queue 711's pool check (704-3): gen-core.py pool on the coroutines, pooled and not
#                                      (PROBE_CONTROL=no-pool), each 1, 3, 0 and the trap of a continuation whose coroutine has
#                                      ended; the negative control (pool-share: the pooled worker's next region given the last
#                                      region's coroutine) must not trap so
#
# Each run under taskset -c ${ONESHOT_CPUS:-0-3}, an 8 GiB address-space limit and GOMEMLIMIT 6GiB (run.py). Light: no stage-0
# build; the experiments take about 30 minutes on the Mac's VM (4 vCPUs). ONESHOT_OI, ONESHOT_OILIB name another oi and its library.
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
here=$root/tools/oneshot
out=$root/.tmp/oneshot
goroot=${ARBACE_GOROOT:-/root/tamago-go}
mkdir -p "$out"
cpus=${ONESHOT_CPUS:-0-3}

build() {
  "$root/bin/core-kernel" managed-build --ensure
  "$root/bin/si" light
  if [ -z "${ONESHOT_OI:-}" ]; then "$root/bin/oi" build; "$root/bin/oi" stdlib > "$out/oi-stdlib.log"; fi
  local m=$out/mod
  rm -rf "$m"; mkdir -p "$m/probe" "$out/gofib-mod"
  cp -r "$root/.tmp/core-managed/go/scm" "$root/.tmp/core-managed/go/coremanaged" "$root/.tmp/core-managed/go/go.mod" "$m/"
  cp "$here/probe/main.go" "$m/probe/main.go"
  cp "$here/gofib/main.go" "$out/gofib-mod/main.go"
  printf 'module gofib\n\ngo 1.27\n' > "$out/gofib-mod/go.mod"
  (cd "$m" && CGO_ENABLED=0 GOFLAGS=-mod=mod GOCACHE=$out/gocache GOMAXPROCS=2 taskset -c "$cpus" "$goroot/bin/go" build -p 2 -trimpath -o "$out/probe" ./probe)
  (cd "$out/gofib-mod" && CGO_ENABLED=0 GOFLAGS=-mod=mod GOCACHE=$out/gocache GOMAXPROCS=2 taskset -c "$cpus" "$goroot/bin/go" build -p 2 -trimpath -o "$out/gofib" .)
  # gen.ml typed and translated as bin/oi run-native does (bin/lib/oi/typer.bash's typer_ns, the native library's interfaces)
  . "$root/bin/lib/host.bash"
  local exe stdlib=${ONESHOT_OISTDLIB:-$root/.tmp/oi/stdlib-native-build}
  exe=$(arbace_host_exe)
  (cd "$here" && ARBACE_PATH="$root" GOMEMLIMIT=1500MiB GOMAXPROCS=2 taskset -c "$cpus" "$exe" -m arbace.repr.ocaml.typer lambda --simplify \
     --stdlib "$stdlib" --file gen.ml gen.ml) > "$out/Gen.ae"
  rm -rf "$out/units"
  echo "built $out/probe, $out/gofib, $out/Gen.ae"
}

run() {
  local r=${1:-$out/runs}
  mkdir -p "$r"
  local py="python3 $here/run.py"
  ONESHOT_DIR=$out $py "$r/switch.jsonl" switch --reps 5 --gmp 2
  ONESHOT_DIR=$out $py "$r/switch-gmp.jsonl" switch --reps 5 --gmp 1,4 --routes go-pull,go-chan,go-oichan,cr7-coro,oi
  ONESHOT_DIR=$out $py "$r/rr.jsonl" rr --reps 5 --n 1,1000,10000,100000 --depth 0
  ONESHOT_DIR=$out $py "$r/mem-d0.jsonl" mem --reps 3 --n 1000,10000,100000 --depth 0
  ONESHOT_DIR=$out $py "$r/mem-d20.jsonl" mem --reps 3 --n 1000,10000 --depth 20
  ONESHOT_DIR=$out $py "$r/enter.jsonl" enter --reps 5 --routes go-pull,go-chan,cr7-coro,cr7-heap,oi
  python3 "$here/analyze.py" "$r" | tee "$r/tables.md"
}

retain() {
  local m=${1:-1000000} s=$out/scm
  mkdir -p "$s"
  # gen.sps dumped by si's light driver (as bin/core-kernel scheme dumps a program) and lowered onto the core (:multi captures)
  (cd "$here" && GOMAXPROCS=2 taskset -c "$cpus" "$root/.tmp/si/si-light" --pp "$root/.tmp/si/psyntax.pp.ss" --lib "$root/scheme/lib" \
     --aot-dump "$s/gen.dump" gen.sps switch 1 1 0 < /dev/null > "$s/dump.out" 2>&1)
  (. "$root/bin/lib/tools.bash"; GOMAXPROCS=2 arbace_tool -m arbace.kernel.scheme lower "$s/gen.dump") > "$s/gen.core"
  python3 "$here/retain.py" "$out" "$m"
}

pool() {
  local u=$out/units/pool.core fails=0 n=0 c got
  mkdir -p "$out/units"
  python3 "$here/gen-core.py" pool > "$u"
  for c in pooled no-pool pool-share; do
    n=$((n+1))
    got=$(cd "$out" && PROBE_CONTROL=${c#pooled} GOMEMLIMIT=1GiB taskset -c "$cpus" ./probe core --one-shot coro "$u" x 2>&1 | grep -v '^M ' | tr '\n' '|' || true)
    if [ "$got" = "1|3|0|probe: &{a one-shot continuation whose coroutine has ended (left by an escape or stopped)}|" ]; then
      if [ $c = pool-share ]; then fails=$((fails+1)); echo "   FAIL control pool-share: not found ($got)"; else echo "   ok   $c: $got"; fi
    elif [ $c = pool-share ]; then echo "   ok   control pool-share: found, $got"
    else fails=$((fails+1)); echo "   FAIL $c: $got"; fi
  done
  echo "oneshot pool: $n judged, $fails failed"
  [ $fails = 0 ]
}

case "${1:-}" in
  build) build ;;
  run) shift; run "$@" ;;
  retain) shift; retain "$@" ;;
  pool) pool ;;
  *) echo "usage: tools/oneshot/oneshot.sh build | run [OUT] | retain [M] | pool" >&2; exit 2 ;;
esac
