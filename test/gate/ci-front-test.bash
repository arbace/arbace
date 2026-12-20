#!/bin/bash
# Which arbace/c `bin/ci nodes` runs (bin/lib/ci/front.bash's ci_front_say, after-tag item 137): a plain `bin/ci nodes` ran the
# tools' host's embedded arbace/c, not the checkout's, without a word when the host does not reload it (RT.toolSource of an older
# seed's stage 0). The function probes the host with a scratch arbace/c.ae on ARBACE_PATH and says one line on stderr.
#  1. the real host (ARBACE_HOST_EXE, stage 0): one line on stderr, "the checkout's" or "the host's embedded copy", whichever the
#     host does; status 0; stdout empty; the scratch directory removed
#  2. a stand-in host that ignores ARBACE_PATH (what an older stage 0 does with arbace/c): "the host's embedded copy, not the checkout's",
#     naming the host and the checkout's path and saying a change there is not what runs
#  3. a stand-in host that loads the path's namespace: "the checkout's"
#  4. a stand-in host that fails or prints something else, and no host at all: "not known", status 0, one line
#  5. bin/ci's nodes branch sources the library and calls ci_front_say before the run (a static check; negative control: the same
#     check on bin/ci with the call removed fails)
# FRONT_LIB: another front.bash, to see the cases fail before the fix. Seconds, no build. Usage: test/gate/ci-front-test.bash
# needs: exe (stage 0)
set -u
here=$(cd "$(dirname "$0")/../.." && pwd)
: "${ARBACE_HOST_EXE:?set ARBACE_HOST_EXE to stage 0 (a tool must not build one here)}"
export TMPDIR=${TMPDIR:-$here/.tmp/tmp}; mkdir -p "$TMPDIR"
t=$(mktemp -d "$TMPDIR/ci-front-test.XXXXXX") || exit 2
[ -n "${KEEP:-}" ] || trap 'rm -rf "$t"' EXIT
n=0 bad=0
ok() { n=$((n + 1)); echo "ok   $*"; }
no() { n=$((n + 1)); bad=$((bad + 1)); echo "FAIL $*"; }
lib=${FRONT_LIB:-$here/bin/lib/ci/front.bash}
# say NAME HOSTEXE: the function's stderr in NAME.err, its stdout in NAME.out, its status in NAME.rc
say() { ( root=$here TMPDIR=$t/tmp-$1; mkdir -p "$TMPDIR"; export ARBACE_HOST_EXE=$2
          . "$lib" 2>/dev/null || exit 9; ci_front_say; echo $? > "$t/$1.rc" ) 2> "$t/$1.err" > "$t/$1.out"; }
one() { [ "$(wc -l < "$t/$1.err")" = 1 ]; }
printf '#!/bin/bash\necho :embedded\n' > "$t/embedded-host"
printf '#!/bin/bash\n[ -n "${ARBACE_PATH:-}" ] && echo :checkout || echo :embedded\n' > "$t/path-host"
printf '#!/bin/bash\necho boom >&2; exit 3\n' > "$t/bad-host"
chmod +x "$t/embedded-host" "$t/path-host" "$t/bad-host"

( ulimit -v $((8 << 20)); GOMEMLIMIT=6GiB; export GOMEMLIMIT; say real "$ARBACE_HOST_EXE" )
if one real && grep -qE "^ci: arbace/c: (the checkout's|the host's embedded copy)" "$t/real.err" && [ "$(cat "$t/real.rc" 2>&1)" = 0 ] \
   && [ ! -s "$t/real.out" ] && [ -z "$(ls -A "$t/tmp-real" 2>/dev/null)" ]; then ok "1. the real host: one line ($(cut -c1-60 "$t/real.err")...), status 0, no scratch left"
else no "1. the real host: rc $(cat "$t/real.rc" 2>&1), stderr: $(head -3 "$t/real.err"), left: $(ls -A "$t/tmp-real" 2>&1)"; fi
say emb "$t/embedded-host"
if one emb && grep -q "the host's embedded copy, not the checkout's ($here/arbace/c): $t/embedded-host does not reload it, so a change there is not what runs here" "$t/emb.err"; then
  ok "2. a host that ignores the path: says the embedded copy runs, naming the host and the checkout's arbace/c"
else no "2. embedded host: $(head -3 "$t/emb.err")"; fi
say pth "$t/path-host"
if one pth && grep -q "^ci: arbace/c: the checkout's ($here/arbace/c;" "$t/pth.err"; then ok "3. a host that loads the path: says the checkout's"
else no "3. path host: $(head -3 "$t/pth.err")"; fi
say bad "$t/bad-host"; say nohost "$t/does-not-exist"
if one bad && grep -q "not known" "$t/bad.err" && [ "$(cat "$t/bad.rc")" = 0 ] && one nohost && grep -q "not known" "$t/nohost.err" && [ "$(cat "$t/nohost.rc")" = 0 ]; then
  ok "4. a failing host and a missing one: not known, one line each, status 0"
else no "4. bad: $(head -2 "$t/bad.err"); none: $(head -2 "$t/nohost.err")"; fi
wired() { awk '/^  nodes\)/ {f=1} f && /front\.bash/ {s=1} f && /ci_front_say/ {c=1} f && /ci_musl_hold/ {exit} END {exit !(s && c)}' "$1"; }
grep -v 'ci_front_say' "$here/bin/ci" > "$t/ci-without"
if wired "$here/bin/ci" && ! wired "$t/ci-without"; then ok "5. bin/ci's nodes branch sources front.bash and calls ci_front_say before the run (control: without the call, the check fails)"
else no "5. bin/ci's wiring: with $(wired "$here/bin/ci" && echo ok || echo missing), without $(wired "$t/ci-without" && echo found || echo missing)"; fi
echo "ci-front-test: $((n - bad)) of $n"
[ $bad = 0 ]
