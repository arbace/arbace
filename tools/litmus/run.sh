#!/bin/bash
# The litmus tests on this processor (atomics-order-1224 and vh-fence-1224, doc/core/BACKEND-PILOT.md §31.6): a hand run, no
# gate step, on the final proofs' arm64 list. An arm64 Linux host's: the programs run on the processor itself.
#
#   litmus.c   SB, MP, LB, IRIW and 2+2W in C, built by ci's nodes and the native executable (--isa arm64): the C orders and
#              fences, and plain volatile accesses as the controls (the test's names: litmus.c's table)
#   golit/     SB and MP in Go, built by TamaGo's gc (ARBACE_GOROOT, CGO_ENABLED=0): plain accesses, sync/atomic, and jrt's fence
#              in its old shape (an atomic Add) and its new one (an atomic Store then Load), each with LSE and with
#              GODEBUG=cpu.atomics=off (gc's LDAXR/STLXR fallback)
#
# Usage: tools/litmus/run.sh [ROUNDS]  (10^6 by default). Writes .tmp/litmus-run/: the executables, each test's line, its status.
# Each line: the test, every outcome seen with its count, the weak outcome's count, "allowed" or "forbidden" by the model; a
# forbidden one seen exits 3 and fails the run. Run it under the big lock (bin/heavy-lock, HEAVY_MEM_GIB=3: ci's nodes take
# 1.2 GB and the native build 2.7 GB; the runs a few MB, a few seconds each).
#
# Seen on an Apple arm64 host (8 cores, LSE and RCpc), 2026-12-24, 10^6 rounds each, the weak outcome's count; every forbidden
# outcome 0 in every run:
#   C, by hand before and after atomics-order-1224's a_cas cure (11:51, 12:05 UTC), and by this script (12:24): the controls SB
#   volatile 4963, 3063 and 4216; MP volatile with the data read first 75, 14 and 142; IRIW volatile 32, 132 and 140; MP volatile
#   2, 0 and 0; LB's and 2+2W's 0.
#   Go by gc, by this script (12:25), with LSE and without it: SB plain 692598 and 683193, MP plain 10565 and 1495 (the controls);
#   sb-atomic, sb-add, sb-sl, mp-add and mp-sl 0 (the Add's window without LSE does not show on this processor: the cure stands
#   on the Arm ARM's text); mp-ld 0 and 0 (allowed, not shown either).
set -uo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
cd "$root" || exit 1
[ "$(uname -s)/$(uname -m)" = Linux/aarch64 ] || { echo "tools/litmus/run.sh: an arm64 Linux host's; this one is $(uname -s)/$(uname -m)" >&2; exit 2; }
goroot=${ARBACE_GOROOT:-}
[ -n "$goroot" ] && [ -x "$goroot/bin/go" ] || { echo "tools/litmus/run.sh: ARBACE_GOROOT names no Go toolchain (TamaGo's)" >&2; exit 2; }
rounds=${1:-1000000} w=$root/.tmp/litmus-run bad=0
mkdir -p "$w"
export REPR_ASM_TABLE=${REPR_ASM_TABLE:-$root/asm/amd64/table.edn} GOMEMLIMIT=${GOMEMLIMIT:-3GiB}
# one TEST line, its status kept: 0, or 3 for a forbidden outcome seen (a count of the run's failures)
one() { local out st; out=$("$@" 2>&1); st=$?; echo "$out"; [ "$st" = 0 ] || { echo "  status $st"; bad=$((bad + 1)); }; }

date -u +%FT%TZ
if bin/ci nodes -o "$w/litmus.nodes" tools/litmus/litmus.c > "$w/nodes.log" 2>&1 &&
   bin/core-kernel native-exe build "$w/litmus.nodes" "$w/litmus" --isa arm64 > "$w/build.log" 2>&1; then
  for t in sb-vol sb-rlx sb-ra sb-sc sb-fence sb-sync sb-rmw sb-cas mp-vol mp-rlx mp-ra mp-fence mp-con mp-vol-pre mp-ra-pre \
           mp-fence-pre mp-con-pre lb-vol lb-rlx lb-ra iriw-vol iriw-acq iriw-sc w22-vol w22-rlx w22-rel w22-sc; do
    one "$w/litmus" "$t" "$rounds"
  done
else
  echo "litmus.c: not built: $(tail -1 "$w/nodes.log") $(tail -1 "$w/build.log")"; bad=$((bad + 1))
fi
if ( cd tools/litmus/golit && GOROOT=$goroot GOTOOLCHAIN=local GOFLAGS= CGO_ENABLED=0 GOCACHE=$w/gocache "$goroot/bin/go" build -o "$w/golit" . ) > "$w/golit.log" 2>&1; then
  for dbg in "" cpu.atomics=off; do
    for t in sb-plain sb-atomic sb-add sb-sl mp-plain mp-add mp-sl mp-ld; do
      echo -n "${dbg:-lse}: "; one env GODEBUG="$dbg" GOMAXPROCS="${GOMAXPROCS:-4}" "$w/golit" "$t" "$rounds"
    done
  done
else
  echo "golit: not built: $(tail -1 "$w/golit.log")"; bad=$((bad + 1))
fi
date -u +%FT%TZ
echo "litmus: $bad failed ($w)"
[ "$bad" = 0 ]
