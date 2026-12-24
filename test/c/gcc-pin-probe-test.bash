#!/bin/bash
# Queue 759 (754's audit finding; CLAUDE.md: host toolchains run only in the oracle tier, at their pins): bin/lib/repr-c/gcc-pin.bash
# never runs a gcc to learn its version. Before 759 its gcc_pin_at ran `gcc -dumpfullversion` and `g++ -dumpfullversion` (the
# PATH's) wherever GCC's tree was not taken: in bin/gate's start, and in every script that sources the library (bin/ci, so
# hsi-essential, hsi-check, haskell-lib-check and core-haskell-run-sample through bin/hsi's and bin/repr-haskell's bin/ci).
# Stand-ins gcc, g++, cc and c++ first on PATH record each run; no leg below may run one:
#   1-3  the library as bin/gate (gcc_pin_env), as bin/ci, bin/cppi, bin/rsi, bin/rust-front and bin/repr-c (gcc_pin_path) and
#        as bin/repr-c gcc which (gcc_pin_have, gcc_pin_why) load it, the tree absent: the oracle absent;
#   4    bin/ci itself (its usage: every library it sources, no stage-0 run), when LIB is the checkout's;
#   5-6  the oracle tier (gcc_pin_env --oracle, bin/gate --oracle's and bin/oracle-records'): the host's gcc and g++ named by the
#        apk that installed them (a database of the test's own, ARBACE_APK_DB, that says the stand-ins are 15.2.0-r9), and absent
#        when that apk is another version;
#   7    a taken tree (a tree of the test's own: its marker, its key, wrappers that are stand-ins): named and first on PATH.
# Usage: test/c/gcc-pin-probe-test.bash [LIB]; LIB (default the checkout's bin/lib/repr-c/gcc-pin.bash) is sourced from where it is,
# with LIB/../../root-guard.bash beside it (an old copy: DIR/repr-c/gcc-pin.bash with bin/lib/root-guard.bash as DIR/root-guard.bash).
# Builds and runs nothing else; in gate-tests by test/gate/elsewhere.txt. Exit 0 when every leg holds, 1 with each failure named.
set -uo pipefail
root=$(cd "$(dirname "$0")/../.." && pwd)
. "$root/bin/lib/tmpdir.bash"
lib=$(cd "$(dirname "${1:-$root/bin/lib/repr-c/gcc-pin.bash}")" && pwd)/$(basename "${1:-gcc-pin.bash}")
[ -f "$lib" ] || { echo "gcc-pin-probe-test: no $lib" >&2; exit 2; }
w=$root/.tmp/gcc-pin-probe-test; rm -rf "$w"; mkdir -p "$w/standin"
log=$w/ran.log; : > "$log"
for t in gcc g++ cc c++; do
  printf '#!/bin/sh\necho "$0 $*" >> %s\necho 15.2.0\n' "'$log'" > "$w/standin/$t"; chmod +x "$w/standin/$t"
done
bad=0
fail() { echo "FAIL: $*"; bad=1; }
# leg NAME EXPECT -- CMD...: CMD under the stand-ins' PATH, the oracle's variables unset, GCC's home absent unless the leg sets it;
# its last stdout line must be EXPECT, and no stand-in may have run
leg() {
  local name=$1 want=$2 got n0 n1; shift 3
  n0=$(wc -l < "$log")
  got=$(env -u ARBACE_GCC -u ARBACE_GXX -u ARBACE_GCC_BIN -u ARBACE_GXX_BIN -u ARBACE_GCC_ROOT ARBACE_GCC_HOME="${HOME_GCC:-$w/no-tree}" \
        PATH="$w/standin:$PATH" root="$root" lib="$lib" "$@" 2>"$w/$name.err" | tail -1)
  n1=$(wc -l < "$log")
  if [ "$n1" != "$n0" ]; then fail "$name: ran $(sed -n "$((n0+1)),\$p" "$log" | tr '\n' ';')"; else echo "ok: $name: no gcc ran"; fi
  [ "$want" = - ] || [ "$got" = "$want" ] || fail "$name: got '$got', not '$want'"
}
absent=gcc-not-at-the-pin
leg 1-gate-env "$absent $absent" -- bash -c '. "$lib" && gcc_pin_env && echo "$ARBACE_GCC $ARBACE_GXX"'
leg 2-script-path "$absent $absent" -- bash -c '. "$lib" && gcc_pin_path && echo "$ARBACE_GCC $ARBACE_GXX"'
leg 3-have-why "absent" -- bash -c '. "$lib" && { gcc_pin_have && echo have || { gcc_pin_why >&2; echo absent; }; }'
if [ "$lib" -ef "$root/bin/lib/repr-c/gcc-pin.bash" ]; then
  leg 4-bin-ci - -- bash -c 'ulimit -v 4194304; "$root/bin/ci" >/dev/null 2>&1; echo done'
else echo "skip: 4-bin-ci (LIB is not the checkout's, bin/ci sources the checkout's)"; fi

# the oracle tier: the apk database of the test's own (apk's installed format: P:, V:, F: the directory, R: its files)
db() { printf 'P:gcc\nV:%s\nF:%s\nR:gcc\nR:cc\n\nP:g++\nV:%s\nF:%s\nR:g++\nR:c++\n\n' "$1" "${w#/}/standin" "$1" "${w#/}/standin" > "$w/installed"; }
db 15.2.0-r9
ARBACE_APK_DB=$w/installed leg 5-oracle-host "$w/standin/gcc $w/standin/g++" -- bash -c '. "$lib" && gcc_pin_env --oracle && echo "$ARBACE_GCC $ARBACE_GXX"'
db 15.1.0-r0
ARBACE_APK_DB=$w/installed leg 6-oracle-other "$absent $absent" -- bash -c '. "$lib" && gcc_pin_env --oracle && echo "$ARBACE_GCC $ARBACE_GXX"'

# a taken tree: the marker apk_pin_fresh reads, the wrappers' key gcc_pin_taken reads, stand-ins as its wrappers
t=$w/tree; mkdir -p "$t/bin" "$t/path"
for n in gcc g++ cc c++; do cp "$w/standin/$n" "$t/bin/$n"; ln -s "../bin/$n" "$t/path/$n"; done
( . "$lib" && ARBACE_GCC_HOME=$t && export ARBACE_GCC_HOME && apk_pin_key "$gcc_pin_file" > "$t/root.extracted" && gcc_pin_wkey > "$t/bin.key" )
HOME_GCC=$t leg 7-tree "$t/bin/gcc $t/bin/g++ $t/path" -- bash -c '. "$lib" && gcc_pin_path && echo "$ARBACE_GCC $ARBACE_GXX ${PATH%%:*}"'

if [ "$bad" = 0 ]; then echo "gcc-pin-probe-test: ok ($lib)"; rm -rf "$w"; else echo "gcc-pin-probe-test: FAIL ($lib; $w kept)"; fi
exit "$bad"
