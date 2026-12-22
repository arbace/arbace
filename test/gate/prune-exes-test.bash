#!/bin/bash
# bin/gate --prune's executables loop (the real gate_prune): the leftovers of a miss (KEY20.tmp.PID,
# KEY20.old.PID) are removed when an hour old and do not count among the newest 3 directories kept
# (review 048, N5); the first builds (DH4) a kind of their own. Usage: test/gate/prune-exes-test.bash
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
T=$TMPDIR/prune-exes-test
rm -rf "$T"; mkdir -p "$T/store" "$T/exes"
fail=0
ok() { echo "ok   $*"; }
bad() { echo "FAIL $*"; fail=1; }
now=$(date +%s)
mk() { mkdir -p "$T/exes/$1"; touch -d "@$(( now - $2 ))" "$T/exes/$1"; }
# four directories two days old to five days old; two leftovers newer than all, two hours old
mk aaaaaaaaaaaaaaaaaaaa 172800; mk bbbbbbbbbbbbbbbbbbbb 200000; mk cccccccccccccccccccc 250000; mk dddddddddddddddddddd 300000
mk aaaaaaaaaaaaaaaaaaaa.tmp.111 7200; mk bbbbbbbbbbbbbbbbbbbb.old.222 7200
mk cccccccccccccccccccc.tmp.333 60   # a minute old: a build under way, kept
# the checkout's scripts, but no cache of the table (GATE_CACHES=none): gate_prune's caches_prune would prune the real
# checkout's .tmp and Go's cache (review 419, I2)
root=$here store=$T/store exes=$T/exes
export GATE_CACHES=none
( . "$here/bin/lib/gate-run.bash"; gate_prune ) > "$T/out" 2>&1
left=$(ls "$T/exes" | tr '\n' ' ')
for d in aaaaaaaaaaaaaaaaaaaa bbbbbbbbbbbbbbbbbbbb cccccccccccccccccccc; do
  [ -d "$T/exes/$d" ] && ok "$d kept (among the newest 3 real directories)" || bad "$d removed; left: $left"
done
[ ! -d "$T/exes/dddddddddddddddddddd" ] && ok "the fourth real directory pruned" || bad "the fourth real directory kept; left: $left"
[ ! -e "$T/exes/aaaaaaaaaaaaaaaaaaaa.tmp.111" ] && [ ! -e "$T/exes/bbbbbbbbbbbbbbbbbbbb.old.222" ] && ok "two-hour-old leftovers removed" || bad "leftovers kept; left: $left"
[ -d "$T/exes/cccccccccccccccccccc.tmp.333" ] && ok "a minute-old copy kept (a build under way)" || bad "a build under way removed"

# --dry-run: each leftover listed once, nothing removed (review 051, D)
mk eeeeeeeeeeeeeeeeeeee.tmp.444 7200
( . "$here/bin/lib/gate-run.bash"; gate_prune --dry-run ) > "$T/dry" 2>&1
n=$(grep -c 'eeeeeeeeeeeeeeeeeeee.tmp.444' "$T/dry")
[ "$n" = 1 ] && [ -d "$T/exes/eeeeeeeeeeeeeeeeeeee.tmp.444" ] && ok "a dry run lists a leftover once and keeps it" || bad "a dry run listed it $n times ($(ls "$T/exes" | tr '\n' ' '))"
# the first builds (DH4, bin/arbace-go's first_host: ARBACE_GATE_EXES/first-KEY20) are a kind of their own: the newest 3 kept
# apart from the gate's (four first builds newer than every gate directory do not push a gate directory out), the fourth removed
rm -rf "$T/exes"/*
mk aaaaaaaaaaaaaaaaaaaa 172800; mk bbbbbbbbbbbbbbbbbbbb 200000; mk cccccccccccccccccccc 250000
mk first-11111111111111111111 90000; mk first-22222222222222222222 95000; mk first-33333333333333333333 100000; mk first-44444444444444444444 110000
( . "$here/bin/lib/gate-run.bash"; gate_prune ) > "$T/out" 2>&1
left=$(ls "$T/exes" | tr '\n' ' ')
[ -d "$T/exes/aaaaaaaaaaaaaaaaaaaa" ] && [ -d "$T/exes/bbbbbbbbbbbbbbbbbbbb" ] && [ -d "$T/exes/cccccccccccccccccccc" ] \
  && ok "the gate's 3 kept beside 4 newer first builds" || bad "a gate directory pruned for the first builds; left: $left"
[ -d "$T/exes/first-11111111111111111111" ] && [ -d "$T/exes/first-22222222222222222222" ] && [ -d "$T/exes/first-33333333333333333333" ] \
  && [ ! -d "$T/exes/first-44444444444444444444" ] && ok "the first builds: the newest 3 kept, the fourth pruned" || bad "the first builds; left: $left"
exit $fail
