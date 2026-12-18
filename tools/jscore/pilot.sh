#!/usr/bin/env bash
# EXPERIMENTAL: the JavaScript pilot of doc/core/JS-BRIEF.md (queue 758), its lowering arbace.kernel.js's since J-S1 (queue 782),
# by hand only: no check, gate step or key runs it.
#
#   tools/jscore/pilot.sh JSI-DIR WORK
#
# JSI-DIR a jsi build of bin/lib/repr-js/build.bash's (its executable JSI-DIR/jsi and its printed module JSI-DIR/print/mod);
# WORK a directory of .tmp/. The steps:
#   1. jsi's own run cases (test/js/jsi/run/*.js) lowered by jsi (`jsi lower --batch`), then onto the core and judged by
#      arbace.kernel.js (arbace/kernel/js.ae, J-S1) on the tools' host (stage 0): WORK/core/own-NAME.core, WORK/own.rows
#      (a row a unit: ID RESULT CLASS MS DETAIL);
#   2. the twin built: jsi's command as the library aotjsi (as bin/lib/jsi/aot.bash makes it) with tools/jscore/main.go, a
#      light Go build by TamaGo's go (CGO_ENABLED=0), WORK/twin/jscore;
#   3. each case run on jsi and on the twin (its unit attached from WORK/core), the output held to the case's .out, the
#      twin's `interp-static` 0 (every function on the core);
#   4. the negative controls: control.js's core unit changed (a binary operator, two operands swapped, the finally's region
#      emptied) and tail-calls.js's (:tail dropped), each run differing from the .out; one with an operation the twin does not
#      know and one whose header says strict for a sloppy run (class :key), each refused and run on jsi's machine, equal.
set -euo pipefail
root=$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)
[ $# = 2 ] || { sed -n '4,18p' "$0" | sed 's/^# \{0,1\}//' >&2; exit 2; }
jdir=$(cd "$1" && pwd); mkdir -p "$2"; work=$(cd "$2" && pwd)
jsi=$jdir/jsi; pm=$jdir/print/mod
: "${ARBACE_GOROOT:=/root/tamago-go}"
export GOMAXPROCS=${GOMAXPROCS:-4}

# 1. lower and judge
mkdir -p "$work/core"
for f in "$root"/test/js/jsi/run/*.js; do
  printf 'own-%s\tsloppy\t%s\n' "$(basename "$f" .js)" "$f"
done > "$work/own.list"
"$jsi" lower --batch "$work/own.list" --out "$work/own.prints" > "$work/own.lower"
( . "$root/bin/lib/tools.bash"
  arbace_tool -m arbace.kernel.js judge "$root" "$work/own.list" "$work/own.prints" "$work/own.rows" "$work/core" ) \
  2>&1 | grep -v 'Reflection warning\|recur arg\|Auto-boxing' || true
cat "$work/own.rows"

# 2. the twin
mod=$work/twin/mod
rm -rf "$mod"; mkdir -p "$mod/aotjsi" "$mod/jscore"
printf 'module arbace\n\ngo 1.27\n' > "$mod/go.mod"
ln -s "$pm/js" "$mod/js"
for f in "$pm"/jsi/*.go; do
  sed -e '0,/^package main$/s//package aotjsi/' -e 's/^func main() {$/func Main() {/' "$f" > "$mod/aotjsi/$(basename "$f")"
done
cp "$root/tools/jscore/main.go" "$mod/jscore/"
( cd "$mod" && ulimit -v 8388608 &&
  GOROOT=$ARBACE_GOROOT GOTOOLCHAIN=local GOFLAGS= GOWORK=off GO111MODULE=on GOPROXY=off CGO_ENABLED=0 \
  GOCACHE=${JSI_GOCACHE:-$work/gocache} "$ARBACE_GOROOT/bin/go" build -p 2 -trimpath -buildvcs=false -o "$work/twin/jscore" ./jscore/ )

# 3. the cases
rc=0
run_twin() { # SOURCE CORE OUT
  printf '%s\tscript\t%s\n' "$1" "$2" > "$3.idx"
  ( ulimit -v 4194304; JSCORE_UNITS=$3.idx "$work/twin/jscore" run --zone utc "$1" > "$3" 2> "$3.err" ) || true
}
for f in "$root"/test/js/jsi/run/*.js; do
  n=$(basename "$f" .js)
  ( ulimit -v 4194304; "$jsi" run --zone utc "$f" > "$work/jsi-$n.out" 2>/dev/null ) || true
  run_twin "$f" "$work/core/own-$n.core" "$work/twin-$n.out"
  j=$(cmp -s "$work/jsi-$n.out" "${f%.js}.out" && echo equal || echo DIFF)
  t=$(cmp -s "$work/twin-$n.out" "${f%.js}.out" && echo equal || echo DIFF)
  s=$(grep -o 'interp-static [0-9]*' "$work/twin-$n.out.err" || echo 'interp-static ?')
  printf '%s\tjsi %s\ttwin %s\t%s\n' "$n" "$j" "$t" "$s"
  [ "$t" = equal ] && [ "$s" = 'interp-static 0' ] || rc=1
done

# 4. the negative controls
c=$work/core/own-control.core; neg=$work/neg; mkdir -p "$neg"
grep -q ':op "==="} :loc \[:js 262 269\]' "$c" || { echo "pilot: control.js's unit is not the one the controls know" >&2; exit 1; }
sed 's/\(:op \)"==="\(} :loc \[:js 262 269\]\)/\1"!=="\2/' "$c" > "$neg/op.core"
sed 's/obj.send \[%23 %30\]/obj.send [%30 %23]/' "$c" > "$neg/swap.core"
awk '/:id 145$/ { skip = 1; print; next } skip && /^ *\)$/ { skip = 0 } !skip' "$c" > "$neg/finally.core"
sed 's/ :tail true//' "$work/core/own-tail-calls.core" > "$neg/tail.core"
sed 's/(op \[%0\] core.const /(op [%0] core.constant /' "$c" > "$neg/unknown.core"
sed '1s/:strictness :sloppy/:strictness :strict/' "$c" > "$neg/key.core"
for x in op swap finally tail unknown key; do
  case $x in tail) s=tail-calls ;; *) s=control ;; esac
  cmp -s "$neg/$x.core" "$work/core/own-$s.core" && { echo "pilot: control $x changed nothing" >&2; rc=1; continue; }
  run_twin "$root/test/js/jsi/run/$s.js" "$neg/$x.core" "$neg/$x.out"
  same=$(cmp -s "$neg/$x.out" "$root/test/js/jsi/run/$s.out" && echo same || echo differs)
  refused=$(grep -c 'jscore: refused' "$neg/$x.out.err" || true)
  printf 'control %s\t%s\trefused %s\n' "$x" "$same" "$refused"
  case $x in
    unknown|key) [ "$same" = same ] && [ "$refused" = 1 ] || rc=1 ;;
    *) [ "$same" = differs ] || rc=1 ;;
  esac
done
exit $rc
