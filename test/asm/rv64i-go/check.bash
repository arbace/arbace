#!/usr/bin/env bash
# rv64i's Go programs (RV7, the Linux layer; doc/asm/RISCV64-SURVEY.md, "As built: RV7, the Linux layer"), a64i's go-check's shape
# (bin/repr-asm --arch arm64 a64i go-check): each test/asm/rv64i-go/NAME/main.go built for linux/riscv64 by TamaGo's go (no cgo,
# GORISCV64 its default rva20u64: RVS3 (a)'s machine) into .tmp/rv64i/go/NAME, run on rv64i to its end and judged by its own
# output, NAME/want.txt, with status 0. No riscv64 machine exists here (RVS6 (a)): want.txt is the same program's own output on
# linux/amd64, built by the same go and run on this host (--record writes it; the programs print nothing that depends on the
# architecture). The negative controls (test/asm/controls-rv64i-go.txt: ID SUBJECT REFERENCE [INJECT]) judge SUBJECT's run by
# REFERENCE's want.txt, SUBJECT run again under RV64I_LINUX_INJECT=INJECT when given; each must fail.
#   check.bash ROOT RV64I_EXE [--record] [NAME...]
set -euo pipefail
root=$1 exe=$2; shift 2
goroot=${ARBACE_GOROOT:-/root/tamago-go}
gw=$root/.tmp/rv64i/go; mkdir -p "$gw"
rec= names=()
for a in "$@"; do case $a in --record) rec=1 ;; *) names+=("$a") ;; esac; done
if [ ${#names[@]} = 0 ]; then for x in "$root"/test/asm/rv64i-go/*/; do x=${x%/}; [ -f "$x/main.go" ] && names+=("${x##*/}"); done; fi
gobuild() { # gobuild DIR NAME GOARCH OUT
  (cd "$1" && GOROOT="$goroot" GOTOOLCHAIN=local GOFLAGS= GOWORK=off GO111MODULE=on GOPROXY=off CGO_ENABLED=0 GOOS=linux GOARCH=$3 \
     GOCACHE="${RV64I_GOCACHE:-$root/.tmp/rv64i/gocache}" "$goroot/bin/go" build -trimpath -o "$4" .) > "$1/build-$3.log" 2>&1
}
bad=0 n_ok=0 ran=" "
for n in "${names[@]}"; do
  d=$root/test/asm/rv64i-go/$n; ran="$ran$n "
  [ -f "$d/main.go" ] || { echo "FAIL: rv64i go-check: no $d/main.go"; bad=1; continue; }
  rm -rf "$gw/$n"; mkdir -p "$gw/$n"; cp "$d"/*.go "$gw/$n/"; printf 'module rv64igo%s\ngo 1.27\n' "$n" > "$gw/$n/go.mod"
  if [ -n "$rec" ]; then
    gobuild "$gw/$n" "$n" amd64 "$n.amd64" || { echo "FAIL: rv64i go-check --record: $n: go build (amd64): $(head -c 300 "$gw/$n/build-amd64.log")"; bad=1; continue; }
    st=0; (cd "$gw/$n" && timeout 60 "./$n.amd64" > want.txt 2> amd64.err) || st=$?
    [ $st = 0 ] || { echo "FAIL: rv64i go-check --record: $n: its linux/amd64 run's status $st"; bad=1; continue; }
    cp "$gw/$n/want.txt" "$d/want.txt"; echo "rv64i go-check --record: $n: want.txt from its linux/amd64 run ($(wc -l < "$d/want.txt") lines)"
  fi
  [ -f "$d/want.txt" ] || { echo "FAIL: rv64i go-check: $n: no want.txt (--record)"; bad=1; continue; }
  gobuild "$gw/$n" "$n" riscv64 "$n" || { echo "FAIL: rv64i go-check: $n: go build: $(head -c 300 "$gw/$n/build-riscv64.log")"; bad=1; continue; }
  st=0; (cd "$gw/$n" && timeout "${RV64I_GO_TIMEOUT:-300}" "$exe" run --stats "./$n" > rv64i.out 2> rv64i.err) || st=$?
  if [ $st != 0 ] || ! cmp -s "$gw/$n/rv64i.out" "$d/want.txt"; then
    echo "FAIL: rv64i go-check: $n: status $st: $(head -c 300 "$gw/$n/rv64i.out") $(tail -3 "$gw/$n/rv64i.err" | tr '\n' ' ' | head -c 600)"; bad=1; continue
  fi
  n_ok=$((n_ok + 1)); echo "rv64i go-check: $n: to its end, its output as wanted ($(tail -1 "$gw/$n/rv64i.err" | sed 's/^rv64i: //'))"
done
echo "rv64i go-check: $n_ok of ${#names[@]} Go programs"
while read -r id subj ref inj; do
  case $id in ''|'#'*) continue ;; esac
  case $ran in *" $subj "*) ;; *) continue ;; esac
  [ -f "$gw/$subj/rv64i.out" ] || continue
  so=$gw/$subj/rv64i.out
  if [ -n "${inj:-}" ]; then
    so=$gw/$subj/rv64i.inject.out
    (cd "$gw/$subj" && RV64I_LINUX_INJECT=${inj#linux:} timeout "${RV64I_CONTROL_TIMEOUT:-20}" "$exe" run "./$subj" > rv64i.inject.out 2> rv64i.inject.err) || true
  fi
  if cmp -s "$so" "$root/test/asm/rv64i-go/$ref/want.txt"; then echo "FAIL: control $id: $subj's run${inj:+ under $inj} passes as $ref"; bad=1
  else echo "control $id: fails as it must ($subj's run${inj:+ under $inj} judged by $ref's output)"; fi
done < "$root/test/asm/controls-rv64i-go.txt"
# RV9+'s safety rule: a guest never runs a host binary. procs's guard mode executes a path: an x86-64 executable of the host, a #!
# script and a file of no format must each be ENOEXEC, never run (the script's
# marker file stays absent); its negative control, procs itself, a riscv64 executable, must run (its child's exit 7)
case $ran in *" procs "*)
  if [ -x "$gw/procs/procs" ]; then
    g=$gw/procs; rm -f "$g/guard-ran"; printf '#!/bin/sh\necho ran > %s/guard-ran\n' "$g" > "$g/guard.sh"; chmod +x "$g/guard.sh"
    printf 'not an executable\n' > "$g/guard.txt"; chmod +x "$g/guard.txt"
    for p in /bin/true "$g/guard.sh" "$g/guard.txt"; do
      o=$(cd "$g" && timeout 60 "$exe" run ./procs guard "$p" 2>&1) || true
      if [ "$o" = "guard: fork/exec $p: exec format error" ] && [ ! -e "$g/guard-ran" ]; then echo "rv64i go-check: safety: $p is ENOEXEC, not run"
      else echo "FAIL: rv64i go-check: safety: $p: $o"; bad=1; fi
    done
    o=$(cd "$g" && timeout 60 "$exe" run ./procs guard ./procs 2>&1) || true
    if [ "$o" = "guard: exit status 7" ]; then echo "control safety: fails as it must (./procs, a riscv64 executable, runs: $o)"
    else echo "FAIL: control safety: ./procs: $o"; bad=1; fi
  fi ;;
esac
[ $bad = 0 ] || { echo "FAIL: rv64i go-check"; exit 1; }
