#!/usr/bin/env bash
# bin/rv64i fp-check [--record]: the self-check of rv64i's floating point (doc/asm/RISCV64-SURVEY.md, "As built: RV7, floating
# point"), run as `bash test/asm/rv64i-fp/check.bash ROOT [--record]`:
#   1. the reference: test/asm/rv64i-fp/ref (fpref, plain Go, its values exact rationals and its roundings integer arithmetic)
#      built by TamaGo's go and run at the recorded seed; its vectors' digest and counts held to test/asm/rv64i-fp/results.edn
#      (--record writes them);
#   2. the check: go/arbace/rv64i's functions (fp.ae, through the interface fpexec.ae calls) over every vector, by the driver
#      test/asm/rv64i-fp/go/arbace/rv64ifp printed by repr/go with go/arbace/{crt,emu,rv64i} and built by TamaGo's go;
#   3. the controls, which must fail: one vector's expected result altered (`-control result`), one's flags (`-control flag`);
#   4. the generated programs test/asm/rv64i/fp-{arith,fma}-{s,d}, fp-cmp, fp-cvt-{int,fp}.s equal to what fpref -asm writes now;
#   5. (not with --no-programs) every test/asm/rv64i/fp-*.s built both ways by bin/rv64i eval-build (Arbace's riscv64 assembler
#      and linker), run on rv64i from its bytes (AOT) and from its forms (eval), each exit status its header's `# exit:`, and two
#      control programs made from them (one vector's expected flags altered in fp-cvt-int, one's result in fp-fma-s), which
#      must fail on both routes.
# Out of every key (test/ and go/arbace/rv64i are crop paths); light: about 15 s warm without the programs, about a minute
# with them, under 2 GiB.
set -euo pipefail
root=$1; shift
record=0
programs=1
while [ $# -gt 0 ]; do
  case $1 in
    --record) record=1 ;;
    --no-programs) programs=0 ;;
    *) echo "bin/rv64i fp-check [--record] [--no-programs]" >&2; exit 2 ;;
  esac
  shift
done
. "$root/bin/lib/core/ask.bash" # out_has
goroot=${ARBACE_GOROOT:-/root/tamago-go}
here=$root/test/asm/rv64i-fp
work=$root/.tmp/rv64i-fp
results=$here/results.edn
seed=20261207 count=400
groups="arith-s arith-d fma-s fma-d cmp cvt-int cvt-fp"
mkdir -p "$work"
export GOROOT="$goroot" GOTOOLCHAIN=local GOFLAGS= GOWORK=off GO111MODULE=on GOPROXY=off CGO_ENABLED=0 \
  GOCACHE="${RV64I_GOCACHE:-$root/.tmp/rv64i/gocache}" GOMAXPROCS=${GOMAXPROCS:-4}

# 1. the reference
rm -rf "$work/ref"; mkdir -p "$work/ref"
cp "$here/ref/main.go" "$work/ref/"; printf 'module fpref\ngo 1.27\n' > "$work/ref/go.mod"
(cd "$work/ref" && "$goroot/bin/go" build -trimpath -o "$work/fpref" .)
"$work/fpref" -seed $seed -n $count > "$work/vectors.txt"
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
met=0
if "$work/rv64ifp" < "$work/vectors.txt" > "$work/check.txt"; then
  echo "rv64i fp-check: $(tail -1 "$work/check.txt")"
  met=$(tail -1 "$work/check.txt" | awk '/^[0-9]+ vectors over [0-9]+ operations, [0-9]+ differ$/ {print $1 - $6}')
else
  head -25 "$work/check.txt"; echo "rv64i fp-check: FAILED: $(tail -1 "$work/check.txt")"; fail=1
fi

# 3. the controls
for c in result flag; do
  # (until 2027-01-01 any status but 0 was the control's success: a driver that died, or read no vector, was one too)
  st=0; "$work/rv64ifp" -control $c < "$work/vectors.txt" > "$work/control-$c.txt" || st=$?
  if [ $st = 1 ] && grep -q '^FAIL fdiv\.d rm=2 ' "$work/control-$c.txt" && out_has -E "^$total vectors over [0-9]+ operations, 1 differ\$" -- tail -1 "$work/control-$c.txt"; then
    echo "rv64i fp-check: control '$c' failed, as it must ($(tail -1 "$work/control-$c.txt"))"
  else
    echo "rv64i fp-check: FAILED: the control '$c' (one fdiv.d vector altered): status $st, not by that one vector: $(tail -1 "$work/control-$c.txt")"; fail=1
  fi
done

# 4. the programs fpref writes
for g in $groups; do
  "$work/fpref" -asm $g > "$work/fp-$g.s"
  if ! cmp -s "$work/fp-$g.s" "$root/test/asm/rv64i/fp-$g.s"; then
    echo "rv64i fp-check: FAILED: test/asm/rv64i/fp-$g.s is not what fpref -asm $g writes ($work/fp-$g.s)"; fail=1
  fi
done

# 5. the programs on both routes, and their controls
if [ $programs = 1 ]; then
  pw=$work/programs; rm -rf "$pw"; mkdir -p "$pw/ctl"
  list=$pw/list.txt; : > "$list"
  for f in "$root"/test/asm/rv64i/fp-*.s; do n=${f##*/}; printf '%s\t%s\n' "${n%.s}" "$f" >> "$list"; done
  # the controls: line by vector, the first .dword of loop 12 of fp-cvt-int with its flags made 31, the first of loop 8 of
  # fp-fma-s with its result's low bit flipped
  ctl_flag() { awk 'BEGIN {l=0} /^\.Lv12:/ {l=1; print; next} l && /\.dword/ {n=split($0, a, ", "); a[5]=31; s=a[1]; for (i=2; i<=n; i++) s=s ", " a[i]; print s; l=0; next} {print}' "$1"; }
  ctl_result() { awk 'BEGIN {l=0} /^\.Lv8:/ {l=1; print; next} l && /\.dword/ {n=split($0, a, ", "); v=a[4]; d=substr(v, length(v)); x=index("0123456789abcdef", d) - 1; x=(x % 2 == 0) ? x + 1 : x - 1; a[4]=substr(v, 1, length(v) - 1) substr("0123456789abcdef", x + 1, 1); s=a[1]; for (i=2; i<=n; i++) s=s ", " a[i]; print s; l=0; next} {print}' "$1"; }
  ctl_flag "$root/test/asm/rv64i/fp-cvt-int.s" > "$pw/ctl/ctl-flag.s"
  ctl_result "$root/test/asm/rv64i/fp-fma-s.s" > "$pw/ctl/ctl-result.s"
  for c in flag result; do
    cmp -s "$pw/ctl/ctl-$c.s" "$root/test/asm/rv64i/$([ $c = flag ] && echo fp-cvt-int || echo fp-fma-s).s" &&
      { echo "rv64i fp-check: FAILED: the control program ctl-$c is its subject unchanged"; fail=1; }
    printf 'ctl-%s\t%s\n' $c "$pw/ctl/ctl-$c.s" >> "$list"
  done
  "$root/bin/rv64i" eval-build "$list" "$pw/w" > "$pw/build.log" 2>&1 || { tail -5 "$pw/build.log"; fail=1; }
  ran=0
  while IFS=$'\t' read -r n f; do
    want=$(sed -n 's/^# exit: *//p' "$f" | head -1)
    for route in aot eval; do
      if [ $route = aot ]; then
        timeout 120 "$root/bin/rv64i" run "$pw/w/$n" > "$pw/$n.$route.out" 2>&1 && st=0 || st=$?
      else
        timeout 300 "$root/bin/rv64i" run --forms "$pw/w/$n.forms" "$pw/w/$n.eval" > "$pw/$n.$route.out" 2>&1 && st=0 || st=$?
      fi
      case $n in
        ctl-*) if [ "$st" = "$want" ]; then echo "rv64i fp-check: FAILED: the control program $n passed ($route)"; fail=1; fi ;;
        *) if [ "$st" != "$want" ]; then echo "rv64i fp-check: FAILED: $n ($route) exited $st, its header says $want"; fail=1; fi
           ran=$((ran + 1)) ;;
      esac
    done
  done < "$list"
  echo "rv64i fp-check: $ran program runs (eval and AOT) by their headers' verdicts, the two control programs failing on both routes"
fi

# the record
{
  echo ";; rv64i's floating point, its self-check's record (bin/rv64i fp-check --record): test/asm/rv64i-fp/ref's vectors"
  echo ";; at the seed, their digest and count by operation; the check holds a run to them (a change to the reference is seen);"
  echo ";; :met the vectors go/arbace/rv64i's functions met (RV9: bin/reap reads it, test/reap/main.ae's :rv64i-fp)"
  echo "{:seed $seed :n $count :vectors $total :met ${met:-0}"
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
[ $fail = 0 ] && echo "rv64i fp-check: passed ($total vectors, the two controls failing, the 7 programs current$([ $programs = 1 ] && echo ", the programs on both routes"))"
exit $fail
