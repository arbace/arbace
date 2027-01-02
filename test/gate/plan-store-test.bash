#!/bin/bash
# The plan's header names a pass store that is absent, unreadable or empty (after-tag item 135): on a host with no .tmp/gate-pass
# every step planned as "never passed", which read as a fact about the steps and not about the store.
# On a made-up table (one build, one check) and stores under TMPDIR, the planner on stage 0, no gate run:
#  1. a store that does not exist: the plan says once that it is absent, naming it, before the steps; the steps say "never passed"
#  2. an empty store directory: it says empty; a path that is a file: not a directory
#  3. a store holding a pass of the check: no such line, the check skipped (control: the line is no noise)
#     3b. the same without :log-sha256: no pass
#  4. an unreadable store directory (not run as root: root reads it anyway): it says unreadable
# Seconds. Usage: test/gate/plan-store-test.bash
# needs: exe (the planner on stage 0)
set -u
here=$(cd "$(dirname "$0")/../.." && pwd)
: "${ARBACE_HOST_EXE:?set ARBACE_HOST_EXE to stage 0 (a tool must not build one here)}"
mkdir -p "${TMPDIR:-$here/.tmp/tmp}"
t=$(mktemp -d "${TMPDIR:-$here/.tmp/tmp}/plan-store-test.XXXXXX") || exit 2
[ -n "${KEEP:-}" ] || trap 'chmod -R u+rwx "$t" 2>/dev/null; rm -rf "$t"' EXIT
n=0 bad=0
ok() { n=$((n + 1)); echo "ok   $*"; }
no() { n=$((n + 1)); bad=$((bad + 1)); echo "FAIL $*"; }
root=$here; . "$here/bin/lib/tools.bash"
r=$t/root; mkdir -p "$r/test/gate" "$r/bin" "$r/core"
printf '#!/bin/bash\nexit 0\n' > "$r/bin/tool"; echo 1 > "$r/test/gate/epoch"; echo c > "$r/core/z"
cat > "$r/test/gate/steps.edn" <<'EOT'
{:groups {:core ["core/" "bin/tool"]}
 :steps [{:name core1 :mem-gib 1 :phase :essential :cmd "bin/tool" :inputs [:core] :hosts [:stage0]}]}
EOT
export GATE_STEPS=$r/test/gate/steps.edn GATE_CANARY=0; unset GATE_LOADS GATE_CROP_DEFER GATE_CLEAN_INNER
plan() { local d=$1 store=$2; rm -rf "$d"; mkdir -p "$d"
  (cd "$r" && find . -type f -printf '%P\n' | LC_ALL=C sort | xargs -d '\n' sha256sum) > "$d/files.sha256"; : > "$d/ancestors.txt"
  printf '{:gate "g" :stage0 "x"}\n' > "$d/hosts.edn"
  (cd "$here" && ulimit -v $((8 << 20)) && GOMEMLIMIT=6GiB arbace_tool -p "$here/test" -m gate.plan plan "$r" "$d" "$store" essential) > "$d.out" 2>&1; }
lines() { grep -c 'pass store' "$1.out"; }

plan "$t/p1" "$t/nostore" || no "1. the plan failed: $(head -5 "$t/p1.out")"
if [ "$(lines "$t/p1")" = 1 ] && grep -qF "the pass store $t/nostore is absent: every step plans as never passed" "$t/p1.out" \
   && grep -q 'core1 .*never passed' "$t/p1.out" && grep -q '^   the pass store ' <<< "$(sed -n 2p "$t/p1.out")"; then
  ok "1. a store that does not exist: said once, right under the header, the step says never passed"
else no "1. absent: $(head -5 "$t/p1.out")"; fi
mkdir -p "$t/empty"; plan "$t/p2" "$t/empty"
grep -qF "the pass store $t/empty is empty:" "$t/p2.out" && [ "$(lines "$t/p2")" = 1 ] && ok "2a. an empty store directory: said" || no "2a. empty: $(head -4 "$t/p2.out")"
: > "$t/afile"; plan "$t/p2b" "$t/afile"
grep -qF "the pass store $t/afile is not a directory:" "$t/p2b.out" && ok "2b. a file in place of the store: said" || no "2b. file: $(head -4 "$t/p2b.out")"
# 3. a store with the check's pass at its key
mkdir -p "$t/store/core1"; plan "$t/p3a" "$t/store"
k=$(sha256sum < "$t/p3a/plan/core1.inputs" | cut -c1-64); cp "$t/p3a/plan/core1.inputs" "$t/store/core1/$k.inputs"
printf '{:step "core1" :key "%s" :commit "c0ffee00" :worktree "t" :date "2026-12-20T00:00:00Z" :secs 10 :log-sha256 "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855"}\n' "$k" > "$t/store/core1/$k.edn"; : > "$t/store/core1/$k.log"
plan "$t/p3" "$t/store"
if [ "$(lines "$t/p3")" = 0 ] && grep -q ' skip  *core1 ' "$t/p3.out"; then ok "3. a store with a pass: no such line, the check skipped"
else no "3. store present: $(head -4 "$t/p3.out")"; fi
# 3b. the same record without its log's digest (2026-12-23, the seed audit's finding 5): no pass, the check runs
sed -i 's/ :log-sha256 "[0-9a-f]*"//' "$t/store/core1/$k.edn"; plan "$t/p3b" "$t/store"
grep -q ' run  *core1 ' "$t/p3b.out" && ok "3b. a record without its log's digest: no pass, the check runs" || no "3b. no digest: $(head -4 "$t/p3b.out")"
# 4. unreadable
if [ "$(id -u)" = 0 ]; then echo "not judged: plan-store-unreadable: running as root, which reads it"
else mkdir -p "$t/locked/x"; chmod 000 "$t/locked"; plan "$t/p4" "$t/locked"
  grep -qF "the pass store $t/locked is unreadable:" "$t/p4.out" && ok "4. an unreadable store: said" || no "4. unreadable: $(head -4 "$t/p4.out")"; fi
echo "plan-store-test: $((n - bad)) of $n"
[ $bad = 0 ]
