#!/usr/bin/env bash
# bin/rv64i fp-check [--record]: the self-check of rv64i's floating point (doc/asm/RISCV64-SURVEY.md, "As built: RV7, floating
# point"), run as `bash test/asm/rv64i-fp/check.bash ROOT [--record]`:
#   1. the reference: test/asm/rv64i-fp/ref (fpref, plain Go, its values exact rationals and its roundings integer arithmetic)
#      built by TamaGo's go and run at the recorded seed; its vectors' digest and counts held to test/asm/rv64i-fp/results.edn
#      (--record writes them);
#   2. the check: go/arbace/rv64i's functions (fp.ae, through the interface fpexec.ae calls) over every vector, by the driver
#      test/asm/rv64i-fp/go/arbace/rv64ifp printed by repr/go with go/arbace/{crt,emu,rv64i} and built by TamaGo's go;
#   3. the controls, which must fail: one vector's expected result altered (`-control result`), one's flags (`-control flag`);
#   4. the generated programs test/asm/rv64i/fp-{arith,fma}-{s,d}, fp-cmp, fp-cvt-{int,fp}.s equal to what fpref -asm writes now.
# Out of every key (test/ and go/arbace/rv64i are crop paths); light: about 10 s warm, under 1 GiB.
set -euo pipefail
root=$1; shift
record=0
[ "${1:-}" = --record ] && { record=1; shift; }
goroot=${ARBACE_GOROOT:-/root/tamago-go}
here=$root/test/asm/rv64i-fp
work=$root/.tmp/rv64i-fp
results=$here/results.edn
seed=20261207 n=400
groups="arith-s arith-d fma-s fma-d cmp cvt-int cvt-fp"
mkdir -p "$work"
export GOROOT="$goroot" GOTOOLCHAIN=local GOFLAGS= GOWORK=off GO111MODULE=on GOPROXY=off CGO_ENABLED=0 \
  GOCACHE="${RV64I_GOCACHE:-$root/.tmp/rv64i/gocache}" GOMAXPROCS=${GOMAXPROCS:-4}

# 1. the reference
rm -rf "$work/ref"; mkdir -p "$work/ref"
cp "$here/ref/main.go" "$work/ref/"; printf 'module fpref\ngo 1.27\n' > "$work/ref/go.mod"
(cd "$work/ref" && "$goroot/bin/go" build -trimpath -o "$work/fpref" .)
"$work/fpref" -seed $seed -n $n > "$work/vectors.txt"
digest=$(sha256sum < "$work/vectors.txt" | cut -c1-64)
total=$(wc -l < "$work/vectors.txt")
counts=$(awk '{c[$1]++} END {for (k in c) print k, c[k]}' "$work/vectors.txt" | LC_ALL=C sort)
fail=0

# 2. the check, by the driver
src=$work/print-root out=$work/print
rm -rf "$src" "$out"; mkdir -p "$src/go/arbace"
ln -s "$root/go/arbace/crt.ae" "$root/go/arbace/crt" "$root/go/arbace/emu.ae" "$root/go/arbace/emu" "$root/go/arbace/rv64i.ae" \
  "$root/go/arbace/rv64i" "$here/go/arbace/rv64ifp.ae" "$here/go/arbace/rv64ifp" "$src/go/arbace/"
"$root/bin/build-go" --print-only --module arbace --work "$out" "$src" > "$work/print.log" 2>&1 ||
  { tail -5 "$work/print.log" >&2; echo "rv64i fp-check: the driver's print failed" >&2; exit 1; }
(cd "$out/mod" && "$goroot/bin/go" build -p 2 -trimpath -o "$work/rv64ifp" ./rv64ifp/)
if "$work/rv64ifp" < "$work/vectors.txt" > "$work/check.txt"; then
  echo "rv64i fp-check: $(tail -1 "$work/check.txt")"
else
  head -25 "$work/check.txt"; echo "rv64i fp-check: FAILED: $(tail -1 "$work/check.txt")"; fail=1
fi

# 3. the controls
for c in result flag; do
  if "$work/rv64ifp" -control $c < "$work/vectors.txt" > "$work/control-$c.txt"; then
    echo "rv64i fp-check: FAILED: the control '$c' passed"; fail=1
  else
    echo "rv64i fp-check: control '$c' failed, as it must ($(tail -1 "$work/control-$c.txt"))"
  fi
done

# 4. the programs fpref writes
for g in $groups; do
  "$work/fpref" -asm $g > "$work/fp-$g.s"
  if ! cmp -s "$work/fp-$g.s" "$root/test/asm/rv64i/fp-$g.s"; then
    echo "rv64i fp-check: FAILED: test/asm/rv64i/fp-$g.s is not what fpref -asm $g writes ($work/fp-$g.s)"; fail=1
  fi
done

# the record
{
  echo ";; rv64i's floating point, its self-check's record (bin/rv64i fp-check --record): test/asm/rv64i-fp/ref's vectors"
  echo ";; at the seed, their digest and count by operation; the check holds a run to them (a change to the reference is seen)"
  echo "{:seed $seed :n $n :vectors $total"
  echo " :sha256 \"$digest\""
  echo " :ops {$(echo "$counts" | awk '{printf "%s\"%s\" %s", (NR>1 ? "\n        " : ""), $1, $2}')}}"
} > "$work/results.edn"
if [ $record = 1 ]; then
  [ $fail = 0 ] || { echo "rv64i fp-check: not recorded (the check failed)"; exit 1; }
  cp "$work/results.edn" "$results"; echo "rv64i fp-check: recorded $results ($total vectors)"
elif ! cmp -s "$work/results.edn" "$results"; then
  diff "$results" "$work/results.edn" | head -10
  echo "rv64i fp-check: FAILED: the vectors differ from test/asm/rv64i-fp/results.edn (--record after a deliberate change)"; fail=1
fi
[ $fail = 0 ] && echo "rv64i fp-check: passed ($total vectors, the two controls failing, the 7 programs current)"
exit $fail
