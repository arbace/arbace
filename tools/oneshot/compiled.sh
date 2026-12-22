#!/bin/bash
# oneshot-1222's measurement (doc/core/SPEC.md §32.5): what a one-shot capture costs compiled under :frames, against what §32.5's route on iter.Pull
# could cost at best (direct/main.go), Go's own switch (gofib), Scheme's call/cc (cc.sps) and OCaml's effects on oi's fibers (gen.ml).
#   compiled.sh build [ocaml]   the programs into .tmp/oneshot (after bin/si aot-module; ocaml: also gen.ml, which builds oi's library)
#   compiled.sh run [R]         the least wall of R runs each, interleaved, nanoseconds a round trip; the memory a suspended generator
#   compiled.sh census UNIT.core...   census.ae: what the units' captures are proved to be
set -euo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd); here=$root/tools/oneshot out=$root/.tmp/oneshot
. "$root/bin/lib/tmpdir.bash"; . "$root/bin/lib/host.bash"
goroot=${ARBACE_GOROOT:-/root/tamago-go}; mkdir -p "$out/units"
go_prog() { # NAME: tools/oneshot/NAME/main.go
  mkdir -p "$out/$1-mod"; cp "$here/$1/main.go" "$out/$1-mod/"; printf 'module %s\n\ngo 1.27\n' "$1" > "$out/$1-mod/go.mod"
  (cd "$out/$1-mod" && env GOROOT="$goroot" GOTOOLCHAIN=local GOPROXY=off GOENV=off CGO_ENABLED=0 GOCACHE="$out/gocache" "$goroot/bin/go" build -p 2 -trimpath -o "../$1" .)
}
unit() { # NAME ARG...: gen-core.py's unit for the compiled driver: no probe-measure there; its %yield, called once from another closure, used a
  # second time, since the walk refuses that shape by name (managedc.ae's :inline); compiled as c-NAME
  local n=$1; shift
  python3 "$here/gen-core.py" "$@" | sed -e 's/"probe-measure" 0 0 "n"/"cpu-time" 0 0 "n"/' -e 's/:next-id [0-9]*/:next-id 9100/' \
    -e 's/^      (op \[%glc\] place\.cell \[\] /      (op [%yc] place.cell [%yield] :id 9001)\n&/' > "$out/units/$n.core"
  "$root/bin/lib/core/managed-compile" -o "$out/c-$n" "$out/units/$n.core"
}
case ${1:-} in
  build)
    go_prog gofib; go_prog direct
    for d in 0 20 100; do unit "sw$d" switch 1000000 --depth $d; done; unit enter enter 1000000
    "$root/bin/lib/core/managed-compile" --lib "$root/scheme/lib" -o "$out/c-cc" "$here/cc.sps"
    [ "${2:-}" != ocaml ] || "$root/bin/lib/core/managed-ocaml" -o "$out/c-ml" "$here/gen.ml" ;;
  run)
    r=${2:-5}; : > "$out/times"; export GOMAXPROCS=2 GOMEMLIMIT=2GiB
    t() { local n=$1; shift; (ulimit -v $((8 << 20)); timeout 120 "$@") | awk -v n="$n" '$1 == "T" { print n "\t" $2 * 1000 / $4 }' >> "$out/times"; }
    echo "load $(cut -d' ' -f1-3 /proc/loadavg)"
    for _ in $(seq "$r"); do
      for d in 0 20 100; do
        t "frames depth $d" "$out/c-sw$d"; t "model depth $d" "$out/direct" switch 1000000 $d
        [ ! -x "$out/c-ml" ] || t "ocaml depth $d" "$out/c-ml" switch 1 200000 $d
      done
      t "frames enter" "$out/c-enter"; t "model enter" "$out/direct" enter 1000000; [ ! -x "$out/c-ml" ] || t "ocaml enter" "$out/c-ml" enter 1 200000 0
      "$out/c-cc" | awk '{ print "scheme " $1 "\t" $2 * 1000 / $4 }' >> "$out/times"
      for m in pull oichan; do "$out/gofib" -mode $m -op switch -m 2000000 | sed -n "s/.*ns_rt=\([0-9.]*\).*/go $m\t\1/p" >> "$out/times"; done
    done
    awk -F'\t' '!($1 in m) { o[++n] = $1 } !($1 in m) || $2 < m[$1] { m[$1] = $2 } END { for (i = 1; i <= n; i++) printf "%-18s %6.0f ns\n", o[i], m[o[i]] }' "$out/times"
    for d in 0 20; do echo "model depth $d: $("$out/direct" mem 20000 $d | cut -d' ' -f2) B a suspended generator"; done
    echo "load $(cut -d' ' -f1-3 /proc/loadavg)" ;;
  census) shift; ARBACE_PATH=$here:$root "$(arbace_host_exe)" -m census "$@" 2> >(grep -v 'Reflection warning\|recur arg for primitive\|Auto-boxing' >&2) ;;
  *) sed -n 's/^#   //p' "$0" >&2; exit 2 ;;
esac
