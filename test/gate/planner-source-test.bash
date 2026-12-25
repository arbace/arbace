#!/bin/bash
# The planner follows `source` (planner-source-1224; test/gate/sourced.ae; decided as recommended, not the user's ruling): a
# step's key holds what its scripts source, transitively. On a made-up checkout, a step declaring bin/s alone, which sources
# one, which sources two, which sources three:
#   1. a byte of three, the chain's end, moves the key, and --why names it; a byte of a library nobody sources does not
#   2. a library sourced through ${BASH_SOURCE%/*}, $(dirname ...), a variable and a loop over names is in the key
#   3. a `source` whose path the text does not give refuses the plan by script, argument and step; listed in
#      test/gate/source-judged.edn it passes, and what the list says it sources is in the key
# About a minute, no build.
# needs: exe (an Arbace executable: bin/gate-tests passes it as ARBACE_HOST_EXE)
set -uo pipefail
here=$(cd "$(dirname "$0")/../.." && pwd)
export ARBACE_HOST_EXE=${ARBACE_HOST_EXE:-$here/target/seed/amd64/arbace}
[ -x "$ARBACE_HOST_EXE" ] || { echo "planner-source-test: no executable $ARBACE_HOST_EXE" >&2; exit 2; }
root=$here; . "$here/bin/lib/tmpdir.bash"; . "$here/bin/lib/tools.bash"
t=$(mktemp -d "$TMPDIR/planner-source-test.XXXXXX"); trap 'rm -rf "${t:?}"' EXIT
bad=0 n=0
ok() { n=$((n + 1)); echo "ok   $*"; }
no() { n=$((n + 1)); bad=$((bad + 1)); echo "FAIL $*"; }

r=$t/root; mkdir -p "$r/test/gate" "$r/bin/lib/d"
echo 1 > "$r/test/gate/epoch"
printf '%s\n' '#!/bin/bash' '. "$root/bin/lib/one.bash"' > "$r/bin/s"
printf '%s\n' '# . "$root/bin/lib/never.bash"' 'source "$root/bin/lib/two.bash" || exit 1' > "$r/bin/lib/one.bash"
printf '%s\n' 'x=1; . "$root/bin/lib/three.bash"' > "$r/bin/lib/two.bash"
for f in three never beside dir var la lb judged; do echo "# $f" > "$r/bin/lib/$f.bash"; done
echo '{:steps [{:name s1 :mem-gib 1 :phase :essential :cmd "bin/s" :inputs ["bin/s"]}]}' > "$r/test/gate/steps.edn"
export GATE_STEPS=$r/test/gate/steps.edn GATE_CANARY=0; unset GATE_LOADS GATE_CROP_DEFER GATE_CLEAN_INNER
store=$t/store; mkdir -p "$store"
# plan DIR: the plan of the made-up checkout as it stands, in DIR
plan() { local d=$1; rm -rf "$d"; mkdir -p "$d"
  (cd "$r" && find . -type f -printf '%P\n' | LC_ALL=C sort | xargs -d '\n' sha256sum) > "$d/files.sha256"; : > "$d/ancestors.txt"
  echo '{}' > "$d/hosts.edn"
  (cd "$here" && arbace_tool -p "$here/test" -m gate.plan plan "$r" "$d" "$store" essential) > "$d.out" 2>&1; }
key() { awk -F'\t' '$1 == "s1" {print $3}' "$1/plan.tsv"; }
held() { /bin/grep -q "^file [0-9a-f]* bin/lib/$2$" "$1/plan/s1.inputs"; }

# 1
plan "$t/p0" || no "the first plan: $(head -5 "$t/p0.out")"
k0=$(key "$t/p0")
held "$t/p0" one.bash && held "$t/p0" two.bash && held "$t/p0" three.bash && ! held "$t/p0" never.bash \
  && ok "a chain of three is in the key, a comment's source is not" || no "the chain: $(/bin/grep '^file' "$t/p0/plan/s1.inputs" | cut -c71- | tr '\n' ' ')"
mkdir -p "$store/s1"; cp "$t/p0/plan/s1.inputs" "$store/s1/$(sha256sum < "$t/p0/plan/s1.inputs" | cut -c1-64).inputs"
full=$(sha256sum < "$t/p0/plan/s1.inputs" | cut -c1-64)
: > "$t/empty"; printf '{:step "s1" :key "%s" :commit "c0ffee00" :worktree "t" :date "2026-12-24T00:00:00Z" :secs 1 :log-sha256 "%s"}\n' \
  "$full" "$(sha256sum < "$t/empty" | cut -c1-64)" > "$store/s1/$full.edn"; cp "$t/empty" "$store/s1/$full.log"
echo changed >> "$r/bin/lib/never.bash"
plan "$t/p1" || no "the plan after never.bash: $(head -5 "$t/p1.out")"
[ -n "$k0" ] && [ "$(key "$t/p1")" = "$k0" ] && ok "a library nobody sources moves no key" || no "never.bash moved the key: $k0 $(key "$t/p1")"
echo changed >> "$r/bin/lib/three.bash"
plan "$t/p2" || no "the plan after three.bash: $(head -5 "$t/p2.out")"
[ -n "$k0" ] && [ -n "$(key "$t/p2")" ] && [ "$(key "$t/p2")" != "$k0" ] && ok "a change at the chain's end moves the step's key" || no "three.bash: $k0 $(key "$t/p2")"
(cd "$here" && arbace_tool -p "$here/test" -m gate.plan why "$r" "$t/p2" "$store" s1) > "$t/why" 2>&1
/bin/grep -q '^   + file [0-9a-f]* bin/lib/three.bash$' "$t/why" && ok "--why names the library that changed" || no "--why: $(tail -5 "$t/why")"

# 2
printf '%s\n' '. "${BASH_SOURCE[0]%/*}/beside.bash"' '. "$(dirname "$0")/lib/dir.bash"' 'lib=$root/bin/lib' '. "$lib/var.bash"' \
  'for x in la lb; do . "$root/bin/lib/$x.bash"; done' >> "$r/bin/s"
# (beside one of bin/s is bin/beside.bash)
echo '# beside' > "$r/bin/beside.bash"
plan "$t/p3" || no "the plan of the forms: $(head -5 "$t/p3.out")"
miss=; for f in dir var la lb; do held "$t/p3" $f.bash || miss="$miss $f"; done
/bin/grep -q '^file [0-9a-f]* bin/beside.bash$' "$t/p3/plan/s1.inputs" || miss="$miss beside"
[ -z "$miss" ] && ok "beside the script, \$(dirname), a variable and a loop over names are read" || no "not read:$miss"

# a library written out that is no file: said, with the step, and a line of its key; no plan is refused for it
printf '%s\n' '. "$root/bin/lib/gone.bash"' >> "$r/bin/lib/two.bash"
plan "$t/p6" && /bin/grep -q 'MISSING: bin/lib/gone.bash, sourced by bin/lib/two.bash, an input of s1: no such file' "$t/p6.out" \
  && /bin/grep -q '^file missing bin/lib/gone.bash$' "$t/p6/plan/s1.inputs" \
  && ok "a missing library is said with the step and keyed, not refused" || no "missing: $(head -5 "$t/p6.out")"
sed -i '/gone.bash/d' "$r/bin/lib/two.bash"

# 3
echo '. "$1"' >> "$r/bin/lib/two.bash"
if plan "$t/p4"; then no "an unreadable source planned"; else
  /bin/grep -q 'REFUSED  bin/lib/two.bash  \$1  s1$' "$t/p4.out" && ok "an unreadable source refuses the plan by script, argument and step" || no "the refusal: $(head -5 "$t/p4.out")"
fi
echo '{"bin/lib/two.bash" {"$1" ["a made-up reason" "bin/lib/judged.bash"]}}' > "$r/test/gate/source-judged.edn"
plan "$t/p5" && held "$t/p5" judged.bash && ok "judged, it passes, and what the list names is in the key" || no "judged: $(head -5 "$t/p5.out")"

[ "$bad" = 0 ] && echo "planner-source-test: $n checks, all ok" || echo "planner-source-test: $n checks, FAILED"
[ "$bad" = 0 ]
