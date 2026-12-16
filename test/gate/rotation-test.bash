#!/bin/bash
# GT8.4, GT8.7 (doc/GATE-SURVEY.md, "As built: GT8.4, GT8.7 (write-ahead)"): the rotation on a made-up tree, table
# and store. The planner (test/gate/plan.ae) slices a toy corpus (a record of 40 ids, a :subset of 4), names the
# subset and the night's slice as checks of their own, keys each over its list, picks the slice by the store's runs;
# the runner (bin/lib/gate-run.bash's rotation_note) notes runs and moves a failure's files into the subset;
# gate.plan's rotation-status judges the record complete or not. Seconds, no build, no gate run.
# Usage: test/gate/rotation-test.bash
# needs: exe (the planner on stage 0)
set -u
here=$(cd "$(dirname "$0")/../.." && pwd)
: "${ARBACE_HOST_EXE:?set ARBACE_HOST_EXE to stage 0 (a tool must not build one here)}"
mkdir -p "${TMPDIR:-$here/.tmp/tmp}"
t=$(mktemp -d "${TMPDIR:-$here/.tmp/tmp}/gate-rotation-test.XXXXXX") || exit 2
[ -n "${KEEP:-}" ] || trap 'rm -rf "$t"' EXIT
n=0 bad=0
ok() { n=$((n + 1)); echo "ok   $*"; }
no() { n=$((n + 1)); bad=$((bad + 1)); echo "FAIL $*"; }
root=$here; . "$here/bin/lib/tools.bash"
# review 181, finding 2: every note in one second (date +%s frozen, as a fast run's notes are): the order of the
# runs is the store's sequence, never the clock's second
realdate=$(command -v date); mkdir -p "$t/shim"
printf '#!/bin/sh\nif [ "$1" = "+%%s" ]; then echo 1793000000; else exec %s "$@"; fi\n' "$realdate" > "$t/shim/date"; chmod +x "$t/shim/date"
PATH=$t/shim:$PATH
export GATE_NOW=1793000000 # the planner's clock (the night's choice: a slice covered within the period) the same

# the made-up tree: a record of 40 programs of corpus toy (and 3 of another), its corpora file with a :subset of 4
r=$t/root; mkdir -p "$r/test" "$r/bin"
printf '#!/bin/bash\nexit 0\n' > "$r/bin/tool"
{ echo ";; a record"; echo "["
  for i in $(seq 1 40); do echo "[\"toy/p$i.c\" :pass \"\"]"; done
  for i in 1 2 3; do echo "[\"other/q$i.c\" :pass \"\"]"; done
  echo "]"; } > "$r/test/record.edn"
cat > "$r/test/corpora.edn" <<'EOF'
{:corpora [{:id :toy :subset ["p1.c" "p2.c" "p3.c" "p4.c"]}
           {:id :whole}]}
EOF
cat > "$r/test/steps.edn" <<'EOF'
{:groups {}
 :steps
 [{:name toy :phase :full :cmd "bin/tool --corpus {part}" :inputs ["bin/tool"] :hosts []
   :parts [{:part toy} {:part whole}]
   :rotate {:only "--only {list}" :universe "test/record.edn" :subset "test/corpora.edn" :failed-re "^FAIL ([^ ]+).*$"}}
  {:name after-toy :phase :full :cmd "bin/tool" :inputs ["bin/tool"] :hosts [] :needs [toy]}]}
EOF
(cd "$r" && find . -type f -printf '%P\n' | LC_ALL=C sort | xargs -d '\n' sha256sum) > "$t/files.sha256"
cp "$t/files.sha256" "$t/files.base"
echo '{}' > "$t/hosts.edn"
# this commit's ancestors (bin/lib/gate-run.bash's plan_inputs: git rev-list HEAD): c0ffee and its parent
printf 'c0ffee\nbeef00\n' > "$t/ancestors.txt"
store=$t/store; mkdir -p "$store"
export GATE_STEPS=$r/test/steps.edn GATE_CANARY=0
plan() { # plan DIR MODE ARGS...: the planner into DIR
  local d=$1; shift; rm -rf "$d"; mkdir -p "$d"; cp "$t/files.sha256" "$t/hosts.edn" "$t/ancestors.txt" "$d/"
  (cd "$here" && arbace_tool -p "$here/test" -m gate.plan plan "$r" "$d" "$store" "$@") > "$d.out" 2>&1
}
names() { cut -f1 "$1/plan.tsv" | tr '\n' ' '; }
# failed_now: the files whose latest event in the failed file is a failure (the runner appends them in order)
failed_now() { awk -F'\t' '{ e[$3] = $4 } END { for (i in e) if (e[i] == "fail") print i }' "$store/_rotation/toy.toy.failed" 2>"$t/failed.err" | LC_ALL=C sort; }
col() { awk -F'\t' -v n="$2" -v c="$3" '$1 == n {print $c}' "$1/plan.tsv"; }

# 1. --full: whole parts, {only} gone, no list
plan "$t/full" full || no "the full plan: $(cat "$t/full.out")"
if [ "$(names "$t/full")" = "toy.toy toy.whole after-toy " ]; then ok "--full: the parts whole"; else no "--full: $(names "$t/full")"; fi
if [ "$(col "$t/full" toy.toy 20)" = "bin/tool --corpus toy" ]; then ok "--full: the command without --only"; else no "--full's command: $(col "$t/full" toy.toy 20)"; fi

# 2. the slices: a function of the name alone (SHA-256's first 8 hex digits mod 7), every file in one slice
plan "$t/n0" nightly --night 0 || no "the nightly plan: $(cat "$t/n0.out")"
s0=$(names "$t/n0")
case $s0 in "toy.toy.sub toy.toy.s0 toy.whole after-toy ") ok "--nightly, night 0, an empty store: the subset, slice s0, the part with no :subset whole" ;;
  *) no "--nightly night 0: $s0 ($(head -3 "$t/n0.out"))" ;; esac
exp0=$(for i in $(seq 5 40); do id=toy/p$i.c; h=$(printf '%s' "$id" | sha256sum | cut -c1-8); [ $(( 16#$h % 7 )) = 0 ] && echo "$id"; done | LC_ALL=C sort)
if [ "$(cat "$t/n0/rotation/toy.toy.s0.list")" = "$exp0" ] && [ -n "$exp0" ]; then ok "slice s0's list: the ids whose SHA-256 is 0 mod 7 ($(echo "$exp0" | wc -l))"; else no "slice s0's list: $(cat "$t/n0/rotation/toy.toy.s0.list")"; fi
if [ "$(cat "$t/n0/rotation/toy.toy.sub.list")" = "$(printf 'toy/p1.c\ntoy/p2.c\ntoy/p3.c\ntoy/p4.c')" ]; then ok "the subset's list: the :subset, its corpus's ids"; else no "the subset's list: $(cat "$t/n0/rotation/toy.toy.sub.list")"; fi
total=0
for k in 0 1 2 3 4 5 6; do
  plan "$t/k$k" nightly --night "$k" || no "night $k's plan"
  f=$t/k$k/rotation/toy.toy.s$k.list
  [ -f "$f" ] && total=$((total + $(wc -l < "$f")))
done
if [ "$total" = 36 ]; then ok "the seven nights' slices cover the rest, 36 files, once each"; else no "the slices cover $total of 36"; fi
if grep -q 'bin/tool --corpus toy --only "\$GATE_LIST"' "$t/n0/plan.tsv"; then ok "a rotated check's command takes \"\$GATE_LIST\""; else no "the rotated command: $(col "$t/n0" toy.toy.s0 20)"; fi
if [ "$(col "$t/n0" after-toy 6)" = "toy.toy.sub,toy.toy.s0,toy.whole" ]; then ok ":needs naming the step names its rotated checks"; else no ":needs: $(col "$t/n0" after-toy 6)"; fi

# 3. keys: over the list (a line list SHA N); the same list, the same key; another list, another key
if grep -q "^list $(sha256sum < "$t/n0/rotation/toy.toy.s0.list" | cut -c1-64) " "$t/n0/plan/toy.toy.s0.inputs"; then ok "the key's material holds the list's digest"; else no "the material: $(grep ^list "$t/n0/plan/toy.toy.s0.inputs")"; fi
plan "$t/n7" nightly --night 7
k0=$(col "$t/n0" toy.toy.s0 3)
if [ ${#k0} = 64 ] && [ "$k0" = "$(col "$t/n7" toy.toy.s0 3)" ]; then ok "night 7 is night 0's slice, at the same key"; else no "night 7's key"; fi
if [ "$(col "$t/n0" toy.toy.sub 3)" != "$(col "$t/n0" toy.toy.s0 3)" ]; then ok "the subset and the slice keyed apart"; else no "the subset's and the slice's keys equal"; fi
kw=$(col "$t/full" toy.whole 3)
if [ ${#kw} = 64 ] && [ "$kw" = "$(col "$t/n0" toy.whole 3)" ]; then ok "a part with no :subset: --nightly's key is --full's (its passes serve both)"; else no "toy.whole's keys differ"; fi

# 4. the runner: rotation_note's runs, a failure's files into the subset, a subset's pass clearing them
root=$here logs=$t/n0 commit=c0ffee dirty=false
declare -A key
. "$here/bin/lib/gate-run.bash"
key[toy.toy.s0]=$(col "$t/n0" toy.toy.s0 3) key[toy.toy.sub]=$(col "$t/n0" toy.toy.sub 3)
victim=$(head -1 "$t/n0/rotation/toy.toy.s0.list")
printf 'ci judge: ...\nFAIL %s differs\nFAIL toy/p99.c not in the list\n' "$victim" > "$t/n0/toy.toy.s0.log"
rotation_note toy.toy.s0 fail
if [ "$(failed_now)" = "$victim" ]; then ok "a slice's failure: its named file (in its list) joins the subset"; else no "the failed file: $(cat "$store/_rotation/toy.toy.failed" 2>&1)"; fi
if [ "$(cut -f3 "$store/_rotation/toy.toy.s0.runs")" = fail ]; then ok "the run noted (fail)"; else no "the runs: $(cat "$store/_rotation/toy.toy.s0.runs")"; fi
plan "$t/n1" nightly --night 1
if grep -qx "$victim" "$t/n1/rotation/toy.toy.sub.list" && ! grep -qx "$victim" "$t/n1/rotation/toy.toy.s0.list"; then ok "the failed file in the subset's list, out of its slice's"; else no "the failed file's place"; fi
case $(names "$t/n1") in *toy.toy.s0*) ok "night 1 runs s0 again: its latest run failed" ;; *) no "night 1: $(names "$t/n1")" ;; esac
logs=$t/n1; key[toy.toy.sub]=$(col "$t/n1" toy.toy.sub 3)
rotation_note toy.toy.sub pass
if [ -z "$(failed_now)" ]; then ok "the subset's pass clears the failed file"; else no "failed after the subset passed: $(cat "$store/_rotation/toy.toy.failed")"; fi

# 5. completeness (rotation-status): incomplete, then every slice passed within the period, then a stale one
status() { (cd "$here" && GATE_NOW="$1" arbace_tool -p "$here/test" -m gate.plan rotation-status "$r" "$store" --ancestors "$t/ancestors.txt") > "$t/status.out" 2>&1; }
if ! status "$(date +%s)" && grep -q '^INCOMPLETE toy.toy' "$t/status.out"; then ok "rotation-status: incomplete with slices never run"; else no "rotation-status (incomplete): $(cat "$t/status.out")"; fi
logs=$t/n0b; plan "$logs" nightly --night 0
now=$(date +%s)
for k in 0 1 2 3 4 5 6; do
  logs=$t/k$k; [ -f "$logs/rotation/toy.toy.s$k.rot" ] || continue
  plan "$logs" nightly --night "$k"  # (the plan again: the slices' lists without the failed file)
  [ -f "$logs/rotation/toy.toy.s$k.rot" ] || continue
  key[toy.toy.s$k]=$(col "$logs" toy.toy.s$k 3)
  rotation_note "toy.toy.s$k" pass
done
if status "$now" && grep -q '^complete   toy.toy' "$t/status.out"; then ok "rotation-status: complete when every slice passed with its list"; else no "rotation-status (complete): $(cat "$t/status.out")"; fi
if ! status $((now + 8 * 86400)) && grep -q 'not passed within 7 days' "$t/status.out"; then ok "rotation-status: incomplete eight days later (at any key, within the period)"; else no "rotation-status (stale): $(cat "$t/status.out")"; fi
printf '999\t%s\t%s\tfail\tc0ffee\tfalse\n' "$(date +%s)" "$victim" >> "$store/_rotation/toy.toy.failed"
if ! status "$now" && grep -q 'failed since' "$t/status.out"; then ok "rotation-status: incomplete while a file failed since"; else no "rotation-status (failed): $(cat "$t/status.out")"; fi
printf '1000\t%s\t%s\tclear\tc0ffee\tfalse\n' "$(date +%s)" "$victim" >> "$store/_rotation/toy.toy.failed"
# the oldest slice first: every slice ran, s3's run the oldest
awk -F'\t' -v OFS='\t' '{ $8 = 0; print }' "$store/_rotation/toy.toy.s3.runs" > "$t/s3.runs" && cp "$t/s3.runs" "$store/_rotation/toy.toy.s3.runs"
if [ -s "$store/_rotation/toy.toy.s3.runs" ]; then
  plan "$t/n5" nightly --night 5
  case $(names "$t/n5") in *toy.toy.s3*) ok "every slice passed: the night runs the one that ran longest ago (s3)" ;; *) no "the oldest slice: $(names "$t/n5")" ;; esac
fi

# 7. a whole part's run (--full; the clean run with GATE_CLEAN_WHOLE=1) is a run of every slice: noted as
# NAME.PART.whole with the universe as its list, completing the rotation in one night
store=$t/store2; mkdir -p "$store"
plan "$t/w" full || no "the whole plan"
if [ "$(sed -n 's/^slice\t//p' "$t/w/rotation/toy.toy.rot")" = whole ] && [ "$(wc -l < "$t/w/rotation/toy.toy.list")" = 40 ]; then ok "--full: a rotated part's run noted as whole, its list the universe (40)"; else no "the whole part's .rot: $(cat "$t/w/rotation/toy.toy.rot" 2>&1)"; fi
sed 's/^   :rotate .*}}$/}/' "$r/test/steps.edn" > "$t/steps-norot.edn"
GATE_STEPS=$t/steps-norot.edn plan "$t/wn" full
kr=$(col "$t/w" toy.toy 3)
if [ ${#kr} = 64 ] && [ "$kr" = "$(col "$t/wn" toy.toy 3)" ]; then ok "--full: the whole part's key is the one without :rotate"; else no "the whole part's key changed with :rotate: $kr $(col "$t/wn" toy.toy 3)"; fi
logs=$t/w; key[toy.toy]=$kr
rotation_note toy.toy pass
if [ -s "$store/_rotation/toy.toy.whole.runs" ] && [ ! -e "$store/_rotation/toy.toy.s0.runs" ]; then ok "the whole run noted in toy.toy.whole.runs"; else no "the whole run's note: $(ls "$store/_rotation")"; fi
if status "$(date +%s)" && grep -q '^complete   toy.toy' "$t/status.out"; then ok "rotation-status: one whole pass completes every slice"; else no "rotation-status after a whole pass: $(cat "$t/status.out")"; fi
plan "$t/w2" nightly --night 2
case $(names "$t/w2") in *toy.toy.s2*) ok "after a whole pass every slice ran at once: the night's index decides (s2)" ;; *) no "after a whole pass: $(names "$t/w2")" ;; esac
# a slice run that fails after the whole pass: its latest run fails, the rotation is incomplete again
logs=$t/w2; key[toy.toy.s2]=$(col "$t/w2" toy.toy.s2 3)
: > "$t/w2/toy.toy.s2.log"; rotation_note toy.toy.s2 fail
if ! status "$(date +%s)" && grep -q 's2 (.*fail' "$t/status.out"; then ok "a slice's failure after the whole pass: incomplete"; else no "a later slice failure: $(cat "$t/status.out")"; fi
# the whole part again: a failure names its file (into the subset), every slice's latest run a failure; then a pass clears it
logs=$t/w; printf 'FAIL toy/p20.c differs\n' > "$t/w/toy.toy.log"; rotation_note toy.toy fail
if [ "$(failed_now)" = toy/p20.c ]; then ok "a whole part's failure: its named file joins the subset"; else no "the whole failure's file: $(cat "$store/_rotation/toy.toy.failed" 2>&1)"; fi
plan "$t/w3" nightly --night 4
case $(names "$t/w3") in *toy.toy.s4*) ok "after a whole failure every slice's latest run failed: the night's index decides (s4)" ;; *) no "after a whole failure: $(names "$t/w3")" ;; esac
rotation_note toy.toy pass
if [ -z "$(failed_now)" ] && status "$(date +%s)"; then ok "the whole part's pass clears the failed file and completes the rotation"; else no "after the whole pass: $(cat "$store/_rotation/toy.toy.failed" "$t/status.out")"; fi
# the universe changed since (a program added): the whole run covered the old one, so no slice counts as run
cp "$r/test/record.edn" "$t/record.bak"
sed -i 's|^\["toy/p40.c" :pass ""\]$|&\n["toy/p41.c" :pass ""]|' "$r/test/record.edn"
if ! status "$(date +%s)" && grep -q 'never run with this list, nor the part whole with this universe' "$t/status.out"; then ok "a whole run of another universe counts for no slice"; else no "the changed universe: $(cat "$t/status.out")"; fi
cp "$t/record.bak" "$r/test/record.edn"
store=$t/store

# 8. review 181 (the user's (a)): only runs of this commit's ancestors, from clean trees, count: completeness, the
# night's slice and the failed files
store=$t/store3; mkdir -p "$store"
logs=$t/w; key[toy.toy]=$kr
commit=feedface rotation_note toy.toy pass
if ! status "$(date +%s)" && grep -q '^INCOMPLETE toy.toy' "$t/status.out"; then ok "another branch's whole pass does not complete this commit's rotation"; else no "a foreign commit's pass counted: $(cat "$t/status.out")"; fi
dirty=true rotation_note toy.toy pass
if ! status "$(date +%s)"; then ok "a dirty tree's whole pass does not count"; else no "a dirty run counted: $(cat "$t/status.out")"; fi
commit=beef00 rotation_note toy.toy pass
if status "$(date +%s)"; then ok "an ancestor's clean whole pass counts"; else no "an ancestor's pass: $(cat "$t/status.out")"; fi
# a branch's failure is not this commit's failed file; its clearing does not clear this commit's
printf 'FAIL toy/p20.c differs\n' > "$t/w/toy.toy.log"
commit=feedface rotation_note toy.toy fail
plan "$t/b1" nightly --night 1
if ! grep -qx toy/p20.c "$t/b1/rotation/toy.toy.sub.list" && status "$(date +%s)"; then ok "another branch's failure joins neither this commit's subset nor its record"; else no "a foreign failure: $(cat "$t/status.out")"; fi
case $(names "$t/b1") in *toy.toy.s1*) ok "another branch's failed run does not steer this commit's slice (night 1: s1)" ;; *) no "the slice after a foreign failure: $(names "$t/b1")" ;; esac
rotation_note toy.toy fail
commit=feedface rotation_note toy.toy pass
plan "$t/b2" nightly --night 1
if grep -qx toy/p20.c "$t/b2/rotation/toy.toy.sub.list"; then ok "this commit's failure stays in its subset after another branch's pass"; else no "a foreign pass cleared this commit's failure"; fi
store=$t/store

# review 181, finding 5: the evidence the clean record carries (rotation-status --edn)
(cd "$here" && arbace_tool -p "$here/test" -m gate.plan rotation-status "$r" "$store" --ancestors "$t/ancestors.txt" --edn "$t/rot.edn") > "$t/edn.out" 2>&1
if grep -q ':status :complete' "$t/rot.edn" && grep -q ':days 7' "$t/rot.edn" && grep -q ':part "toy.toy"' "$t/rot.edn" && grep -q '"c0ffee" true' "$t/rot.edn"; then ok "rotation-status --edn: complete, the period, each slice's covering run and its commit"; else no "the evidence: $(cat "$t/rot.edn" "$t/edn.out")"; fi
(cd "$here" && GATE_STEPS=$t/steps-norot.edn arbace_tool -p "$here/test" -m gate.plan rotation-status "$r" "$store" --ancestors "$t/ancestors.txt" --edn "$t/rot0.edn") > "$t/edn.out" 2>&1
if grep -q ':status :none' "$t/rot0.edn"; then ok "rotation-status --edn: :none when no part rotates"; else no "no part rotated: $(cat "$t/rot0.edn" "$t/edn.out")"; fi

# 9. review 181, findings 3 and 4: the night's choice. Every slice passed first (one note a night)
store=$t/store4; mkdir -p "$store"
for k in 0 1 2 3 4 5 6; do
  plan "$t/c$k" nightly --night "$k"; logs=$t/c$k
  for x in $(names "$logs"); do case $x in toy.toy.s*) key[$x]=$(col "$logs" "$x" 3); rotation_note "$x" pass; last=$x ;; esac; done
done
if status "$(date +%s)"; then ok "seven nights, one slice each: complete"; else no "seven nights: $(cat "$t/status.out")"; fi
# finding 4: a slice that fails naming no file is run again, and the rotation's slice beside it
plan "$t/c7" nightly --night 7; logs=$t/c7
s7=$(names "$logs" | grep -o 'toy\.toy\.s[0-9]' | head -1); key[$s7]=$(col "$logs" "$s7" 3)
echo 'bin/ci check: cirun build failed' > "$logs/$s7.log"; rotation_note "$s7" fail
plan "$t/c8" nightly --night 8
n8=$(names "$t/c8" | grep -o 'toy\.toy\.s[0-9]' | tr '\n' ' ')
case $n8 in "$s7 "?*) ok "a slice failing with no file named runs again, and the rotation's slice beside it ($n8)" ;; *) no "after a nameless failure: $n8" ;; esac
# finding 3: a program added to the slice that ran last: not covered with its list, it runs next, not in a week
logs=$t/c8; for x in $n8; do key[$x]=$(col "$logs" "$x" 3); rotation_note "$x" pass; last=$x; done
i=41; while :; do id=toy/p$i.c; h=$(printf '%s' "$id" | sha256sum | cut -c1-8); [ "s$(( 16#$h % 7 ))" = "${last#toy.toy.}" ] && break; i=$((i + 1)); done
cp "$r/test/record.edn" "$t/record.bak"
sed -i "s|^\[\"toy/p40.c\" :pass \"\"\]\$|&\n[\"$id\" :pass \"\"]|" "$r/test/record.edn"
plan "$t/c9" nightly --night 9
case $(names "$t/c9") in *"$last "*) ok "a slice whose list changed ($id into ${last#toy.toy.}) runs the next night" ;; *) no "after a list change in $last: $(names "$t/c9")" ;; esac
cp "$t/record.bak" "$r/test/record.edn"
store=$t/store

# 6. the clean run: the subsets alone
plan "$t/clean" full --rotation subset
if [ "$(names "$t/clean")" = "toy.toy.sub toy.whole after-toy " ]; then ok "--rotation subset (the clean run): the subset alone"; else no "the clean plan: $(names "$t/clean")"; fi

# 8. GT8, the tools' lists: a record read by an :id-re whose group 2 names the part (Java's ref: ids bare, the corpus
# on the line), :always (the controls' subjects) in the subset and every slice, :failed-as (the ids' replacement),
# a :uses of a rotated part renamed, {part} in a part's :uses, and a judge's failure noted for its producers (:judges)
r2=$t/root2; mkdir -p "$r2/test" "$r2/bin"; cp "$r/bin/tool" "$r2/bin/tool"
{ echo "["; for i in $(seq 1 30); do echo " {:id \"x$i\" :corpus :a :jdk :pass}"; done
  for i in 1 2 3; do echo " {:id \"y$i\" :corpus :b :jdk :pass}"; done; echo "]"; } > "$r2/test/rec.edn"
echo '{:corpora [{:id :a :subset ["x2" "x3"]} {:id :b}]}' > "$r2/test/corp.edn"
cat > "$r2/test/steps.edn" <<'STEPS'
{:groups {}
 :steps
 [{:name rd :phase :full :cmd "bin/tool --corpus {part}" :inputs ["bin/tool"] :hosts [] :outputs true
   :parts [{:part a} {:part b}]
   :rotate {:only "--list {list}" :universe "test/rec.edn" :id-re "^ \\{:id \"([^\"]+)\" :corpus :([a-z]+) " :subset "test/corp.edn"
            :always ["x1"] :failed-re "^DIFF (a) ([^ ]+)$" :failed-as "\\2"}}
  {:name lev :phase :full :cmd "bin/tool --corpus {part}" :inputs ["bin/tool"] :hosts [] :outputs true :uses ["rd.{part}/f"]
   :parts [{:part a} {:part b}]
   :rotate {:only "--list {list}" :universe "test/rec.edn" :id-re "^ \\{:id \"([^\"]+)\" :corpus :([a-z]+) " :subset "test/corp.edn"
            :always ["x1"] :failed-re "^nothing$"}}
  {:name jud :phase :full :cmd "bin/tool" :inputs ["bin/tool"] :hosts [] :uses ["lev/results.tsv"]
   :judges {:failed-re "^   regression: ([^ ]+) .*$"}}]}
STEPS
(cd "$r2" && find . -type f -printf '%P\n' | LC_ALL=C sort | xargs -d '\n' sha256sum) > "$t/files.sha256"
store=$t/store3; mkdir -p "$store"
plan2() { local d=$1; shift; rm -rf "$d"; mkdir -p "$d"; cp "$t/files.sha256" "$t/hosts.edn" "$d/"
  (cd "$here" && GATE_STEPS=$r2/test/steps.edn arbace_tool -p "$here/test" -m gate.plan plan "$r2" "$d" "$store" "$@") > "$d.out" 2>&1; }
plan2 "$t/i0" nightly --night 0 || no "the :id-re plan: $(cat "$t/i0.out")"
case $(names "$t/i0") in "rd.a.sub rd.a.s0 rd.b lev.a.sub lev.a.s0 lev.b jud ") ok ":id-re: part a rotated (its corpus's ids, group 2), part b (no :subset) whole" ;;
  *) no ":id-re's plan: $(names "$t/i0") ($(head -3 "$t/i0.out"))" ;; esac
if [ "$(cat "$t/i0/rotation/rd.a.sub.list" 2>&1)" = "$(printf 'x1\nx2\nx3')" ]; then ok ":id-re: bare ids; the subset = :subset + :always"; else no "the :id-re subset: $(cat "$t/i0/rotation/rd.a.sub.list" 2>&1)"; fi
allx1=yes tot=0
for k in 0 1 2 3 4 5 6; do
  plan2 "$t/i$k" nightly --night "$k"
  f=$t/i$k/rotation/rd.a.s$k.list; [ -f "$f" ] || continue
  grep -qx x1 "$f" || allx1=no; tot=$((tot + $(grep -vcx x1 "$f")))
  ! grep -q '^y' "$f" || allx1=no
done
if [ "$allx1" = yes ] && [ "$tot" = 27 ]; then ok ":always (a control's subject) in every slice's list; the slices still cover the rest once (27)"; else no ":always in the slices: $allx1, $tot of 27"; fi
if [ "$(col "$t/i0" lev.a.s0 16)" = "rd.a.sub/f,rd.a.s0/f" ]; then ok "{part} in a part's :uses, renamed to its rotated checks"; else no "lev.a.s0's uses: $(col "$t/i0" lev.a.s0 16)"; fi
if [ "$(col "$t/i0" jud 16)" = "lev.a.sub/results.tsv,lev.a.s0/results.tsv,lev.b/results.tsv" ]; then ok "a :uses of a rotated step names its checks"; else no "jud's uses: $(col "$t/i0" jud 16)"; fi
logs=$t/i0; key[rd.a.s0]=$(col "$t/i0" rd.a.s0 3); v2=$(grep -vx x1 "$t/i0/rotation/rd.a.s0.list" | head -1)
printf 'DIFF a %s\nDIFF b %s\n' "$v2" "$v2" > "$t/i0/rd.a.s0.log"; rotation_note rd.a.s0 fail
if [ "$(cut -f3 "$store/_rotation/rd.a.failed" 2>&1)" = "$v2" ]; then ok ":failed-as: the id from group 2 of its failure line"; else no ":failed-as: $(cat "$store/_rotation/rd.a.failed" 2>&1)"; fi
rm -f "$store/_rotation/rd.a.failed"
key[lev.a.s0]=$(col "$t/i0" lev.a.s0 3) key[jud]=$(col "$t/i0" jud 3)
printf 'judge\n   regression: %s at interp\n   regression: y9 at interp\n' "$v2" > "$t/i0/jud.log"
judge_note jud
if [ "$(cut -f3 "$store/_rotation/lev.a.s0.runs" 2>&1)" = fail ] && [ "$(cut -f3 "$store/_rotation/lev.a.failed" 2>&1)" = "$v2" ] \
   && [ ! -e "$store/_rotation/lev.a.sub.runs" ]; then ok ":judges: a judge's failure noted for the producer whose list names the id (its file into the subset)"; else no ":judges: $(cat "$store/_rotation/lev.a.s0.runs" "$store/_rotation/lev.a.failed" 2>&1)"; fi

# 9. GT8, C's read lists: a results file's rows "CORPUS FILE" read as CORPUS/FILE (:id-re with :id-as), the subset under
# a key of its own (:subset-key: the corpus's run subset under :subset is another check's), a name with a slash kept whole
r3=$t/root3; mkdir -p "$r3/test" "$r3/bin"; cp "$r/bin/tool" "$r3/bin/tool"
{ echo "["; for i in $(seq 1 20); do echo "[\"cc d/f$i.c\" :pass \"equal\"]"; done; echo "[\"cc main with args.c\" :pass \"\"]"
  echo "[\"oo g.c\" :pass \"\"]"; echo "]"; } > "$r3/test/res.edn"
echo '{:corpora [{:id :cc :subset ["d/f9.c"] :subset-rd ["d/f1.c" "d/f2.c"]} {:id :oo}]}' > "$r3/test/corp.edn"
cat > "$r3/test/steps.edn" <<'STEPS'
{:groups {}
 :steps
 [{:name rc :phase :full :cmd "bin/tool --corpus {part}" :inputs ["bin/tool"] :hosts []
   :parts [{:part cc} {:part oo}]
   :rotate {:only "--only {list}" :universe "test/res.edn" :id-re "^\\[\"([^ \"]+) ([^\"]+)\"" :id-as "$1/$2"
            :subset "test/corp.edn" :subset-key :subset-rd :always ["cc/d/f3.c" "oo/g.c"] :failed-re "CFAILRE"}}]}
STEPS
# every C step's :failed-re (the user, 2026-11-03: the id up to the tab of FAIL ID<tab>WHY), the same one
# (C's steps only: the crops' fragments, batch 1 on, read their own FAIL lines with their own patterns)
cre=$(awk 'match($0, /\{:name [^ ]+/) {n = substr($0, RSTART + 7, RLENGTH - 7)} n ~ /^c-/ && match($0, /:failed-re "\^FAIL [^"]*"/) {print substr($0, RSTART, RLENGTH)}' "$here/test/gate/steps.edn" | sort -u)
[ "$(echo "$cre" | wc -l)" = 1 ] && ok "every C step's :failed-re is one pattern" || no "C's :failed-re differ: $cre"
cre=${cre#:failed-re \"}; cre=${cre%\"}
sed -i "s|CFAILRE|$cre|" "$r3/test/steps.edn"
(cd "$r3" && find . -type f -printf '%P\n' | LC_ALL=C sort | xargs -d '\n' sha256sum) > "$t/files.sha256"
store=$t/store4; mkdir -p "$store"
plan3() { local d=$1; shift; rm -rf "$d"; mkdir -p "$d"; cp "$t/files.sha256" "$t/hosts.edn" "$d/"
  (cd "$here" && GATE_STEPS=$r3/test/steps.edn arbace_tool -p "$here/test" -m gate.plan plan "$r3" "$d" "$store" "$@") > "$d.out" 2>&1; }
plan3 "$t/k0" nightly --night 0 || no "the :id-as plan: $(cat "$t/k0.out")"
case $(names "$t/k0") in "rc.cc.sub rc.cc.s"[0-6]" rc.oo ") ok ":id-as: part cc rotated over its CORPUS/FILE ids, part oo (no :subset-rd) whole" ;;
  *) no ":id-as's plan: $(names "$t/k0") ($(head -3 "$t/k0.out"))" ;; esac
if [ "$(cat "$t/k0/rotation/rc.cc.sub.list" 2>&1)" = "$(printf 'cc/d/f1.c\ncc/d/f2.c\ncc/d/f3.c')" ]; then ok ":subset-key: the subset its key's (not :subset's), CORPUS/ prefixed, :always of the part only"; else no "the :subset-key subset: $(cat "$t/k0/rotation/rc.cc.sub.list" 2>&1)"; fi
tot=0
for k in 0 1 2 3 4 5 6; do plan3 "$t/k$k" nightly --night "$k"; f=$t/k$k/rotation/rc.cc.s$k.list; [ -f "$f" ] && tot=$((tot + $(grep -vcx 'cc/d/f3.c' "$f"))); done
if [ "$tot" = 18 ]; then ok ":id-as: the slices cover the other 18 ids once"; else no ":id-as slices: $tot of 18"; fi
# a failing file whose name holds spaces (cxgo's "main with args.c"): C's pattern reads it whole, the runner notes it whole
for k in 0 1 2 3 4 5 6; do grep -qx 'cc/main with args.c' "$t/k$k/rotation/rc.cc.s$k.list" 2>"$t/k.err" && { ks=$k; break; }; done
logs=$t/k$ks; key[rc.cc.s$ks]=$(col "$t/k$ks" rc.cc.s$ks 3)
printf 'FAIL cc/main with args.c\tdiffer stdout (status 0)\nFAIL _control/x\tcontrol passed\n' > "$t/k$ks/rc.cc.s$ks.log"; rotation_note rc.cc.s$ks fail
if [ "$(cut -f3 "$store/_rotation/rc.cc.failed" 2>&1)" = "cc/main with args.c" ]; then ok "C's :failed-re: a name with spaces read up to the tab, noted whole (the control's line not in the list)"; else no "the spaced name: $(cat "$store/_rotation/rc.cc.failed" 2>&1)"; fi

# review 181 L5: a :subset name outside the record fails the plan (no longer dropped silently); an empty subset is no check
r5=$t/root3; rm -rf "$r5"; cp -a "$r" "$r5"
plan5() { local d=$1; shift; rm -rf "$d"; mkdir -p "$d"
  (cd "$r5" && find . -type f -printf '%P\n' | LC_ALL=C sort | xargs -d '\n' sha256sum) > "$d/files.sha256"; cp "$t/hosts.edn" "$t/ancestors.txt" "$d/"
  (cd "$here" && GATE_STEPS=$r5/test/steps.edn arbace_tool -p "$here/test" -m gate.plan plan "$r5" "$d" "$t/store6" "$@") > "$d.out" 2>&1; }
mkdir -p "$t/store6"
sed -i 's/"p4.c"/"p4.c" "nope.c"/' "$r5/test/corpora.edn"
if ! plan5 "$t/u0" nightly --night 0 && grep -q 'toy.toy: test/corpora.edn.s :subset of toy names 1 file(s) not in test/record.edn: toy/nope.c' "$t/u0.out"; then ok "a :subset name not in the record fails the plan, named"; else no "an unknown :subset name: $(cat "$t/u0.out")"; fi
if ! plan5 "$t/u1" full && grep -q 'nope.c' "$t/u1.out"; then ok "... in --full too (the clean run's subsets)"; else no "an unknown :subset name in --full: $(head -3 "$t/u1.out")"; fi
echo '{:corpora [{:id :toy :subset []} {:id :whole}]}' > "$r5/test/corpora.edn"
plan5 "$t/u2" nightly --night 0 || no "the empty subset's plan: $(cat "$t/u2.out")"
case $(names "$t/u2") in "toy.toy.s0 toy.whole after-toy ") ok "an empty :subset: no subset check, the night's slice alone" ;; *) no "an empty subset: $(names "$t/u2")" ;; esac
plan5 "$t/u3" full --rotation subset
case $(names "$t/u3") in "toy.whole after-toy ") ok "an empty :subset in the clean run: nothing of the part" ;; *) no "an empty subset, clean: $(names "$t/u3")" ;; esac

# review 181 L7: --prune trims the runs (the last 50 and the 30 days' kept) and leaves the record's .seq and .lock
store=$t/store7; mkdir -p "$store/_rotation"
old=$(( $(date +%s) - 40 * 86400 ))
{ for i in $(seq 1 80); do printf '%s\td\tpass\tk\tl\tc0ffee\t/w\t%s\tfalse\n' "$old" "$i"; done
  for i in 81 82 83; do printf '%s\td\tpass\tk\tl\tc0ffee\t/w\t%s\tfalse\n' "$(date +%s)" "$i"; done; } > "$store/_rotation/toy.toy.s1.runs"
{ for i in $(seq 1 60); do printf '%s\td\tpass\tk\tl\tc0ffee\t/w\t%s\tfalse\n' "$(date +%s)" "$i"; done; } > "$store/_rotation/toy.toy.s2.runs"
echo 83 > "$store/_rotation/.seq"; : > "$store/_rotation/.lock"; touch -d '2 days ago' "$store/_rotation/.seq" "$store/_rotation/.lock"
printf '1\t%s\ttoy/p9.c\tfail\tc0ffee\tfalse\n' "$old" > "$store/_rotation/toy.toy.failed"
mkdir -p "$t/exes"; exes=$t/exes
# GATE_CACHES=none: the table's caches are the real checkout's ($root is it): its prune removed a running test's fresh empty
# directories under .tmp/tmp (the parallel gate-tests' lost logs/files.sha256, review 419, I2)
GATE_CACHES=none gate_prune --dry-run > "$t/prune-dry.out" 2>&1
[ "$(wc -l < "$store/_rotation/toy.toy.s1.runs")" = 83 ] && grep -q 'would trim _rotation/toy.toy.s1.runs (83 runs, 50 kept)' "$t/prune-dry.out" \
  && ok "--prune --dry-run: the runs to trim named, none trimmed" || no "--prune --dry-run: $(cat "$t/prune-dry.out")"
GATE_CACHES=none gate_prune > "$t/prune.out" 2>&1
if [ "$(wc -l < "$store/_rotation/toy.toy.s1.runs")" = 50 ] && [ "$(tail -1 "$store/_rotation/toy.toy.s1.runs" | cut -f8)" = 83 ] \
   && [ "$(head -1 "$store/_rotation/toy.toy.s1.runs" | cut -f8)" = 34 ] && [ "$(wc -l < "$store/_rotation/toy.toy.s2.runs")" = 60 ]; then
  ok "--prune: a check's runs trimmed to the last 50, those of the last 30 days kept"; else no "--prune's runs: $(wc -l "$store"/_rotation/*.runs; cat "$t/prune.out")"; fi
if [ "$(cat "$store/_rotation/.seq" 2>&1)" = 83 ] && [ -e "$store/_rotation/.lock" ] && [ -s "$store/_rotation/toy.toy.failed" ]; then ok "--prune: the record's .seq, .lock and failed events kept"; else no "--prune removed the record's files: $(ls -A "$store/_rotation")"; fi
store=$t/store

# review 181 L3: the judge's every failure line (GATE_FAIL_LINES, LOGS/NAME.fail-lines) read with the log, where the
# log prints the first 40: every failing file of the slice joins the subset in one run
store=$t/store5; mkdir -p "$store"; logs=$t/n0; key[toy.toy.s0]=$(col "$t/n0" toy.toy.s0 3)
v1=$(sed -n 1p "$t/n0/rotation/toy.toy.s0.list") v2=$(sed -n 2p "$t/n0/rotation/toy.toy.s0.list")
printf 'ci judge: ...\nFAIL %s differs\n' "$v1" > "$t/n0/toy.toy.s0.log"
printf 'FAIL %s differs\nFAIL %s differs\n' "$v1" "$v2" > "$t/n0/toy.toy.s0.fail-lines"
rotation_note toy.toy.s0 fail
if [ "$(failed_now)" = "$(printf '%s\n%s' "$v1" "$v2" | LC_ALL=C sort)" ]; then ok "the judge's GATE_FAIL_LINES read with the log: a file past the log's 40 FAIL lines joins the subset too"; else no "GATE_FAIL_LINES: $(cat "$store/_rotation/toy.toy.failed" 2>&1)"; fi
rm -f "$t/n0/toy.toy.s0.fail-lines"
if grep -q 'GATE_FAIL_LINES=$logs/$n.fail-lines step ' "$here/bin/lib/gate-run.bash"; then ok "the runner names GATE_FAIL_LINES for each step's run"; else no "the runner sets no GATE_FAIL_LINES"; fi
store=$t/store

# oc-speed-1129 (the user, 2026-11-29: "Accept, rotate them weekly"): the ids under :rotate's :weekly-key are in no night's list (neither the
# subset nor a slice, even after a failure), --full runs the part whole with them, and a :weekly name outside the record fails the plan
r8=$t/root8; rm -rf "$r8"; cp -a "$r" "$r8"; mkdir -p "$t/store8/_rotation"
plan8() { local d=$1; shift; rm -rf "$d"; mkdir -p "$d"
  (cd "$r8" && find . -type f -printf '%P\n' | LC_ALL=C sort | xargs -d '\n' sha256sum) > "$d/files.sha256"; cp "$t/hosts.edn" "$t/ancestors.txt" "$d/"
  (cd "$here" && GATE_STEPS=$r8/test/steps.edn arbace_tool -p "$here/test" -m gate.plan plan "$r8" "$d" "$t/store8" "$@") > "$d.out" 2>&1; }
echo '{:corpora [{:id :toy :subset ["p1.c" "p2.c" "p3.c" "p4.c"] :wk ["p39.c" "p40.c"]} {:id :whole}]}' > "$r8/test/corpora.edn"
sed -i 's/:subset "test\/corpora.edn"/:subset "test\/corpora.edn" :weekly-key :wk/' "$r8/test/steps.edn"
printf '1\t1793000000\ttoy/p40.c\tfail\tc0ffee\tfalse\n' > "$t/store8/_rotation/toy.toy.failed"
wk=0 tot8=0
for k in 0 1 2 3 4 5 6; do
  plan8 "$t/w$k" nightly --night "$k" || no "the :weekly plan, night $k: $(head -3 "$t/w$k.out")"
  cat "$t/w$k"/rotation/toy.toy.*.list > "$t/w$k.all" 2>"$t/w$k.err"
  grep -qx -e toy/p39.c -e toy/p40.c "$t/w$k.all" && wk=$((wk + 1))
  f=$t/w$k/rotation/toy.toy.s$k.list; [ -f "$f" ] && tot8=$((tot8 + $(wc -l < "$f")))
done
if [ "$wk" = 0 ] && [ "$tot8" = 34 ]; then ok ":weekly: its ids in no night's subset or slice (p40.c's failure too), the slices cover the other 34"; else no ":weekly: $wk nights name them, slices $tot8 of 34"; fi
plan8 "$t/w-full" full || no "the :weekly --full plan: $(head -3 "$t/w-full.out")"
if [ "$(col "$t/w-full" toy.toy 20)" = "bin/tool --corpus toy" ]; then ok ":weekly: --full (the weekly tier) runs the part whole"; else no ":weekly --full: $(names "$t/w-full")"; fi
sed -i 's/"p40.c"]/"p40.c" "gone.c"]/' "$r8/test/corpora.edn"
if ! plan8 "$t/w-bad" full && grep -q 'toy/gone.c' "$t/w-bad.out"; then ok "a :weekly name not in the record fails the plan, named"; else no "an unknown :weekly name: $(head -3 "$t/w-bad.out")"; fi

# GG5's third clean run (2026-12-16): a consumer's subset outside its producer's (Java's interp level over :subset-interp,
# its read over :subset) fails the plan, named (the clean run's consumer took the read's cache alone and missed); the
# producer's union of keys (:subset-key [...]) passes; :feeds names a consumer without :uses; a consumer's failure joins
# the producer's subset on a night
r9=$t/root9; rm -rf "$r9"; cp -a "$r" "$r9"; mkdir -p "$t/store9/_rotation"
plan9() { local d=$1; shift; rm -rf "$d"; mkdir -p "$d"
  (cd "$r9" && find . -type f -printf '%P\n' | LC_ALL=C sort | xargs -d '\n' sha256sum) > "$d/files.sha256"; cp "$t/hosts.edn" "$t/ancestors.txt" "$d/"
  (cd "$here" && GATE_STEPS=$r9/test/steps.edn arbace_tool -p "$here/test" -m gate.plan plan "$r9" "$d" "$t/store9" "$@") > "$d.out" 2>&1; }
echo '{:corpora [{:id :toy :subset ["p1.c" "p2.c"] :sub-in ["p2.c" "p3.c"] :sub-pr ["p1.c" "p9.c"]} {:id :whole}]}' > "$r9/test/corpora.edn"
cat > "$r9/test/steps.edn" <<'STEPS'
{:groups {}
 :steps
 [{:name rd :phase :full :cmd "bin/tool --corpus {part}" :inputs ["bin/tool"] :hosts [] :outputs true
   :parts [{:part toy} {:part whole}]
   :rotate {:only "--only {list}" :universe "test/record.edn" :subset "test/corpora.edn" :failed-re "^FAIL ([^ ]+).*$" FEEDS}}
  {:name in :phase :full :cmd "bin/tool --corpus {part}" :inputs ["bin/tool"] :hosts [] :uses ["rd.{part}/forms.sha256"]
   :parts [{:part toy} {:part whole}]
   :rotate {:only "--only {list}" :universe "test/record.edn" :subset "test/corpora.edn" :subset-key :sub-in :always ["toy/p5.c"] :failed-re "^FAIL ([^ ]+).*$"}}
  {:name pr :phase :full :cmd "bin/tool --corpus {part}" :inputs ["bin/tool"] :hosts []
   :parts [{:part toy} {:part whole}]
   :rotate {:only "--only {list}" :universe "test/record.edn" :subset "test/corpora.edn" :subset-key :sub-pr :failed-re "^FAIL ([^ ]+).*$"}}]}
STEPS
cp "$r9/test/steps.edn" "$t/steps9.in"
sed -i 's/ FEEDS//' "$r9/test/steps.edn"
if ! plan9 "$t/f0" full --rotation subset && grep -q 'in.toy: its subset names 2 file(s) not in rd.toy.s, whose output it consumes: toy/p3.c toy/p5.c' "$t/f0.out" \
   && ! grep -q '^ *pr\.toy' "$t/f0.out"; then ok "feeds: a consumer (by :uses) whose subset and :always reach past its producer's fails the plan, named"; else no "feeds, the gap: $(head -5 "$t/f0.out")"; fi
sed 's/ FEEDS/ :subset-key [:subset :sub-in] :always ["toy\/p5.c"] :feeds [pr]/' "$t/steps9.in" > "$r9/test/steps.edn"
if ! plan9 "$t/f1" full --rotation subset && grep -q 'pr.toy: its subset names 1 file(s) not in rd.toy.s' "$t/f1.out" && grep -q 'toy/p9.c' "$t/f1.out" \
   && ! grep -q 'in.toy: its subset' "$t/f1.out"; then ok "feeds: :feeds names a consumer without :uses; the union of keys covers the :uses consumer"; else no "feeds, :feeds: $(head -5 "$t/f1.out")"; fi
sed 's/ FEEDS/ :subset-key [:subset :sub-in :sub-pr] :always ["toy\/p5.c"] :feeds [pr]/' "$t/steps9.in" > "$r9/test/steps.edn"
if plan9 "$t/f2" full --rotation subset && [ "$(cat "$t/f2/rotation/rd.toy.sub.list" 2>&1)" = "$(printf 'toy/p1.c\ntoy/p2.c\ntoy/p3.c\ntoy/p5.c\ntoy/p9.c')" ]; then
  ok "feeds: the producer's union of keys and :always: the plan passes, its subset every consumer's"; else no "feeds, the union: $(head -5 "$t/f2.out"; cat "$t/f2/rotation/rd.toy.sub.list" 2>&1)"; fi
printf '1\t1793000000\ttoy/p20.c\tfail\tc0ffee\tfalse\n' > "$t/store9/_rotation/pr.toy.failed"
plan9 "$t/f3" nightly --night 0 || no "feeds, the night's plan: $(head -3 "$t/f3.out")"
if grep -qx toy/p20.c "$t/f3/rotation/rd.toy.sub.list" 2>"$t/f3.err" && grep -qx toy/p20.c "$t/f3/rotation/pr.toy.sub.list"; then ok "feeds: a fed consumer's failure in the producer's subset too"; else no "feeds, a consumer's failure: $(cat "$t/f3/rotation/rd.toy.sub.list" 2>&1)"; fi
sed 's/ FEEDS/ :feeds [nope]/' "$t/steps9.in" > "$r9/test/steps.edn"
if ! plan9 "$t/f4" full --rotation subset && grep -q 'rd.toy: :rotate.s :feeds names nope, no parted step' "$t/f4.out"; then ok "feeds: a :feeds name of no step fails the plan"; else no "feeds, an unknown name: $(head -5 "$t/f4.out")"; fi

echo "$((n - bad)) of $n passed"
[ "$bad" = 0 ]
