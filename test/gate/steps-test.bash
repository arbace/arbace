#!/bin/bash
# bin/gate --steps (doc/GATE-SURVEY.md, "As built: --steps"): the whole of bin/gate, this checkout's, run in a made-up repository
# under TMPDIR (its own .tmp, store, Go root, JDK and table; its builds, seed and markers checks stand-ins; the planner and the
# runner the real ones on stage 0), so that every rule is seen where it acts:
#  1. the named step runs with what it :needs and nothing else; its pass is recorded at the key --plan of a whole gate gives, a
#     whole gate then skips it; named again, it is skipped and its pass stands
#  2. --plan --steps prints the decisions, runs nothing, records nothing; a covered, a weekly and a parted step, a build
#  3. refused before anything runs: a step the plan has not, an absent one, a pre-step, an oracle step without --oracle, an empty
#     list, --steps with --clean, --nightly, --weekly, --concurrent, --audit or --only; a changed file, an untracked one, an
#     ignored one outside .tmp; a variable no key holds (J2G_CORE, CORE_KERNEL_REGS), one a pin library names
#  4. no pass: a step that fails; one behind a need that failed; one deferred for the disk (INCOMPLETE, 3); one whose input,
#     another file of the tree, or HEAD changed while it ran (the run fails); a step over the memory budget (refused by the plan)
#  5. a step that a store pass skips is reported so, never as run; a pass that does not read is no pass
#  6. mutants: each rule taken out of a copy of bin/gate, and its control must fail there
# About 6 minutes (a bin/gate start takes 3-4 s), one process. Usage: test/gate/steps-test.bash [GATE-SCRIPT]   (another bin/gate, the mutants')
# needs: exe (the planner on stage 0)
set -u
here=$(cd "$(dirname "$0")/../.." && pwd)
: "${ARBACE_HOST_EXE:?set ARBACE_HOST_EXE to stage 0 (a tool must not build one here)}"
exe=$ARBACE_HOST_EXE gate=${1:-$here/bin/gate}
case $gate in /*) ;; *) gate=$PWD/$gate ;; esac
mkdir -p "${TMPDIR:-$here/.tmp/tmp}"
t=$(mktemp -d "${TMPDIR:-$here/.tmp/tmp}/steps-test.XXXXXX") || exit 2
[ -n "${KEEP:-}" ] || trap 'rm -rf "${t:?}"' EXIT
n=0 bad=0
ok() { n=$((n + 1)); echo "ok   $*"; }
no() { n=$((n + 1)); bad=$((bad + 1)); echo "FAIL $*"; }
r=$t/root; mkdir -p "$r"/{bin,test/gate,test/oracle,test/c/host,seed,jdk/javac,arbace,go,overlay,x509roots,tamago/goroot,tools/godump,core,.tmp/tmp,target/seed/amd64} "$t"/{goroot/{src,test,bin},jdk}
cp -r "$here/bin/lib" "$r/bin/"; cp "$gate" "$r/bin/gate"; cp "$here/bin/gate-lane" "$here/bin/heavy-lock" "$r/bin/"; chmod +x "$r/bin/gate"
for f in plan crops lanes clean; do cp "$here/test/gate/$f.ae" "$r/test/gate/"; done
echo 1 > "$r/test/gate/epoch"; echo '{:caches []}' > "$r/test/gate/caches.edn"; : > "$r/test/gate/ancestors-arbace-2026.txt"
: > "$r/test/c/host/headers.sha256"; echo x > "$r/test/oracle/frozen-jar.sha256"; echo x > "$r/jdk/javac/platform.sha256"; echo '()' > "$r/arbace/a.ae"
echo go-toy > "$t/goroot/VERSION"; echo p > "$t/goroot/src/p.go"; echo q > "$t/goroot/test/q.go"
tree() { (cd "$t/goroot" && find "$@" -type f -print0 | LC_ALL=C sort -z | xargs -0 sha256sum | sha256sum | cut -c1-64); }
echo "$(tree VERSION src)  go-toy" > "$r/seed/goroot.sha256"; echo "$(tree test)" > "$r/seed/goroot-test.sha256"; echo "seed0  x" > "$r/seed/arbace-seed-go.tar.xz.sha256"
# (a symbolic link: a hard link has stage 0's age, and a gate running in this checkout prunes .tmp/tmp of files older than two days)
ln -s "$exe" "$r/target/seed/amd64/arbace"; echo seed0 > "$r/target/seed/seed.sha256"
fake() { printf '#!/bin/bash\n%s\n' "$2" > "$r/bin/$1"; chmod +x "$r/bin/$1"; }
fake markers-check 'echo "markers: ok"'
fake seed 'case $1 in --kept) echo kept ;; --check) echo pinned ;; *) echo "stage 0 kept" ;; esac'
fake arbace-go 'case "$*" in --gate-key) echo aaaaaaaaaaaaaaaaaaaaaaaa ;; --gate-rest-key) echo rest ;; *) echo "$*" >> "'"$t"'/ran/log"; echo built ;; esac'
fake javac-vendor 'echo built'
# the steps' tool: notes that it ran; hook/NAME a script run in the step (a failure, an edit while it runs); the paths in its text, since the
# gate drops a variable a tool reads
fake tool 'echo "ran $1"; echo "$1" >> "'"$t"'/ran/log"; [ ! -f "'"$t"'/hook/$1" ] || . "'"$t"'/hook/$1"'
printf 'check-makefile:\n\t@true\n' > "$r/Makefile"; printf '/.tmp/\n/target/\n*.o\n' > "$r/.gitignore"
echo c > "$r/core/z"; echo o > "$r/core/other"; echo d > "$r/doc.txt"
cat > "$r/test/gate/steps.edn" <<'EOT'
{:groups {:core ["core/z" "bin/tool"]}
 :steps
 [{:name b1 :phase :build :kind :build :mem-gib 1 :cmd "bin/tool b1"}
  {:name b2 :phase :build :kind :build :mem-gib 1 :cmd "bin/tool b2"}
  {:name e1 :phase :essential :mem-gib 1 :cmd "bin/tool e1" :inputs [:core]}
  {:name e2 :phase :essential :mem-gib 1 :cmd "bin/tool e2" :inputs [:core] :chain c}
  {:name e3 :phase :essential :mem-gib 1 :cmd "bin/tool e3" :inputs [:core] :chain c :needs [e2 b1]}
  {:name f1 :phase :full :mem-gib 1 :cmd "bin/tool f1" :inputs [:core] :subsumes [e1]}
  {:name late :phase :full :mem-gib 1 :cmd "bin/tool late" :inputs [:core] :chain l :start-after f1}
  {:name out :phase :full :mem-gib 1 :cmd "bin/tool out; echo $RANDOM$RANDOM > $GATE_OUT/v" :inputs [:core] :outputs true}
  {:name use :phase :full :mem-gib 1 :cmd "bin/tool use; cat $GATE_OUTS/out/v" :inputs [:core] :uses [out/v]}
  {:name p :phase :full :mem-gib 1 :cmd "bin/tool p-{part}" :parts [{:part x :inputs [:core]} {:part y :inputs [:core]}]}
  {:name w1 :phase :weekly :mem-gib 1 :cmd "bin/tool w1" :inputs [:core]}
  {:name o1 :phase :oracle :mem-gib 1 :cmd "bin/tool o1" :inputs [:core]}
  {:name arm :phase :full :mem-gib 1 :cmd "bin/tool arm" :inputs [:core] :hosts [:other]}
  {:name await :phase :full :mem-gib 1 :cmd "bin/tool await" :inputs [:core] :pins ["pin.sha256"] :awaits-pins ["pin.sha256"]}
  {:name env1 :phase :full :mem-gib 1 :cmd "bin/tool env1" :inputs [:core] :env ["J2G_FIXTURES"]}]
 :host-ids {:other [[:arch "no-such-cpu"]]}}
EOT
(cd "$r" && git init -q -b main . && git config user.name t && git config user.email t@t && git add -A && git commit -qm one) > "$t/git.log" 2>&1 || { cat "$t/git.log"; exit 2; }
store=$t/store; mkdir -p "$t/ran" "$t/hook"
echo 104857600 > "$t/free"   # 100 GiB free
G() {  # G [VAR=V...] -- ARG...: the toy's gate
  local ev=(); while [ "$1" != -- ]; do ev+=("$1"); shift; done; shift
  : > "$t/ran/log"
  (cd "$r" && env -i PATH="$PATH" HOME="$HOME" TMPDIR="$r/.tmp/tmp" GOCACHE="$r/.tmp/gocache" ARBACE_GOROOT="$t/goroot" JDK="$t/jdk" \
     ARBACE_GATE_STORE="$store" GATE_HEAVY_CMD=env GATE_DISK_FREE_FILE="$t/free" GATE_DISK_WAIT=0 GATE_LANE_POLL=1 GATE_LANE_MEMAVAIL_KIB=52428800 \
     ${ev[@]+"${ev[@]}"} timeout 300 bin/gate "$@") > "$t/out" 2>&1; st=$?; }
ran() { LC_ALL=C sort "$t/ran/log" | tr '\n' ' ' | sed 's/ $//'; }
passes() { (cd "$store" 2>/dev/null && ls -d */*.edn 2>/dev/null | cut -d/ -f1 | LC_ALL=C sort -u | tr '\n' ' ' | sed 's/ $//'); }
fresh() { rm -rf "${store:?}" "${t:?}/hook"; mkdir -p "$t/hook"; echo 104857600 > "$t/free"; (cd "$r" && git reset -q --hard "${1:-main}" && git clean -qfd && rm -f core/a.o); }
says() { grep -qE -- "$1" "$t/out"; }
show() { sed 's/^/     | /' "$t/out" | tail -"${1:-12}"; }
want() { echo "status $st (want $1), ran [$(ran)] (want [$2]), passes [$(passes)] (want [$3])"; }
is() {  # is STATUS RAN PASSES RE MESSAGE
  if [ "$st" = "$1" ] && [ "$(ran)" = "$2" ] && [ "$(passes)" = "$3" ] && says "$4"; then ok "$5"; else no "$5: $(want "$1" "$2" "$3"), says /$4/"; show; fi; }
only=${STEPS_TEST_ONLY:-}   # a control alone, by its name (the mutants')
go() { [ -z "$only" ] || [ "$only" = "$1" ]; }

# ---- 1. the named step, what it needs, its pass
if go named; then
  fresh; G -- --steps e3
  is 0 "b1 e2 e3" "e2 e3" '^== gate --steps passed' "the named step runs with what it needs, the rest does not; both passes recorded"
  k=$(basename "$(ls "$store"/e3/*.edn 2>/dev/null)" .edn)
  G -- --full --plan; [ -n "$k" ] && [ "$(awk -F'\t' '$1 == "e3" {print $2, $3}' "$r/.tmp/gate-plan/plan.tsv")" = "skip $k" ] \
    && ok "a whole gate's plan skips it at that key ($k)" || no "a whole gate's plan: e3 $(awk -F'\t' '$1 == "e3" {print $2, $3}' "$r/.tmp/gate-plan/plan.tsv" 2>/dev/null), the pass $k"
  G -- --steps e3; is 0 "" "e2 e3" '^ +skipped +e3 .*passed at' "named again: skipped, no build, its pass stands"
  grep -q ':dirty false' "$store/e3/$k.edn" 2>/dev/null && grep -q ":commit \"$(git -C "$r" rev-parse HEAD)\"" "$store/e3/$k.edn" && ok "the pass names HEAD's commit, a clean tree" || no "the pass: $(cat "$store/e3/$k.edn" 2>/dev/null)"
fi
if go more; then
  fresh; G -- --steps late,w1,e1,use,p,b2
  is 0 "b2 e1 late out p-x p-y use w1" "e1 late out p.x p.y use w1" '^== gate --steps passed' \
    "a :start-after whose step is not named, a weekly step, one a full step covers, a producer and its consumer, a parted step's parts, a build by name"
fi
if go alone; then
  fresh; G -- --steps w1; is 0 "w1" "w1" '^== gate --steps passed' "a weekly step alone, no essential one beside it"
  G -- --steps b2; is 0 "b2" "w1" '^== gate --steps passed' "a build alone: made, no pass kept of it"
fi
# ---- 2. --plan
if go plan; then
  fresh; G -- --plan --steps e3
  is 0 "" "" '^ +run +e3 ' "--plan --steps runs nothing and records nothing"
  says '^ +build +b1 ' && says '^ +run +e2 ' && ! says ' f1 | w1 | e1 ' && ok "it prints the decisions of the named step and its needs alone" || { no "--plan --steps's lines"; show; }
fi
# ---- 3. refused
refused() { fresh; local why=$1 re=$2; shift 2; G "$@"; is 2 "" "" "$re" "refused: $why"; }
if go refuse-name; then
  refused "a step the plan has not" 'nosuch' -- --steps e1,nosuch
  refused "a step absent here (another CPU's host)" 'arm.*absent' -- --steps e1,arm
  refused "a step whose pin is awaited" 'await.*absent' -- --steps await
  refused "an oracle step without --oracle" 'o1.*--oracle' -- --steps o1
  refused "a pre-step" 'stage0|pre-step' -- --steps stage0
  refused "an empty list" 'usage|--steps' -- --steps ,
fi
if go refuse-mode; then
  for m in --clean --nightly --weekly --concurrent --audit --rotation-status --prune --costs; do refused "--steps with $m" '^usage' -- $m --steps e1; done
fi
if go oracle; then fresh; G -- --oracle --steps o1; is 0 "o1" "o1" '^== gate --steps passed' "an oracle step with --oracle"; G -- --oracle --steps e1; is 2 "" "o1" 'e1.*without --oracle' "refused: another tier's step with --oracle"; fi
if go dirty; then
  fresh; echo x >> "$r/core/z"; G -- --steps e1; is 2 "" "" 'core/z' "refused: a changed file"
  fresh; echo x >> "$r/doc.txt"; G -- --steps e1; is 2 "" "" 'doc.txt' "refused: a changed file no step reads"
  fresh; echo x > "$r/core/new"; G -- --steps e1; is 2 "" "" 'core/new' "refused: an untracked file"
  fresh; echo x > "$r/core/a.o"; G -- --steps e1; is 2 "" "" 'core/a.o' "refused: an ignored file outside .tmp and target (the plan would key it)"
fi
if go env; then
  for v in J2G_CORE CORE_KERNEL_REGS C2R_REFS CPPI_ROUTE CORE_OCAML_FIBERS GOMEMLIMIT GOAMD64 CHEZ; do refused "$v set" "refused: $v set, which no key holds" "$v=1" -- --steps e1; done
  fresh; G J2G_FIXTURES=1 -- --steps env1; is 0 "env1" "env1" '^== gate --steps passed' "a variable the step declares in :env is in its key: it runs"
  G -- --plan --steps env1; says '^ +run +env1 ' && ok "that pass is not the pass of the key without it" || { no "env1's pass taken without its variable"; show; }
fi
# ---- 4. no pass
if go failed; then
  fresh; echo 'exit 7' > "$t/hook/e2"; G -- --steps e3,e1
  is 1 "b1 e1 e2" "e1" 'FAILED +e3 \(not run: e2 did not pass' "a step that fails, and the one behind it: FAILED, no pass of either; the other's pass recorded"
  says 'no pass +e2' && says 'no pass +e3' && ! says '== gate --steps passed' && ok "the summary names both" || { no "the summary"; show; }
fi
if go disk; then
  fresh; echo 1048576 > "$t/free"; G -- --steps e1
  is 3 "" "" '^== gate --steps INCOMPLETE' "deferred for the disk: not run, no pass, status 3"
fi
if go memory; then
  fresh; G GATE_MEM_BUDGET_GIB=0.5 -- --steps e1; is 1 "" "" 'REFUSED' "over the memory budget: refused by the plan, no pass"
fi
if go changed; then
  fresh; echo 'echo x >> core/z' > "$t/hook/e1"; G -- --steps e1; is 1 "e1" "" 'no pass +e1' "its input edited while it ran: no pass, the run fails"
  fresh; echo 'echo x >> doc.txt' > "$t/hook/e1"; G -- --steps e1; is 1 "e1" "" 'no pass +e1' "another file of the tree edited while it ran: no pass, the run fails"
fi
if go head; then
  fresh; echo 'git commit -q --allow-empty -m two' > "$t/hook/e1"; first=$(git -C "$r" rev-parse HEAD); G -- --steps e1
  is 1 "e1" "" 'HEAD' "HEAD moved while it ran: no pass, the run fails"; git -C "$r" reset -q --hard "$first"
fi
# ---- 5. a pass that does not read
if go cut; then
  fresh; G -- --steps e1; f=$(ls "$store"/e1/*.edn 2>/dev/null); : > "${f:-/dev/null}"
  G -- --steps e1; is 0 "e1" "e1" '^ +ok +e1' "an empty pass is no pass: the step runs again"
fi

# ---- 6. the mutants (of this checkout's bin/gate alone)
if [ -z "$only" ] && [ $# = 0 ]; then
  mutant() {  # mutant CONTROL SED-EXPR WHAT: bin/gate with SED-EXPR applied must fail CONTROL
    sed -E "$2" "$gate" > "$t/mutant" && chmod +x "$t/mutant"
    if cmp -s "$gate" "$t/mutant"; then no "mutant ($3): the expression changes nothing"; return; fi
    if STEPS_TEST_ONLY=$1 TMPDIR=$t "$0" "$t/mutant" > "$t/mutant.out" 2>&1; then no "mutant survives ($3): the control $1 passes"; else ok "mutant caught by $1: $3 ($(grep -c '^FAIL' "$t/mutant.out") failed)"; fi; }
  mutant dirty '/MUTANT:clean-tree/d' "the clean tree not asked"
  mutant env '/MUTANT:env/d' "a variable no key holds dropped in silence, as in a whole gate"
  mutant changed '/MUTANT:tree-at-record/d' "the tree not looked at again before a pass is recorded"
  mutant head '/MUTANT:head-at-record/d' "HEAD not looked at again"
  mutant failed '/MUTANT:verdict/d' "a step without a pass not said"
  mutant changed '/MUTANT:verdict/d' "a pass not recorded taken for one"
  mutant more 's|GATE_SUBSUME=0 GATE_CANARY=0 run_plan|GATE_CANARY=0 run_plan|' "the cover left on: a named essential step may be covered"
  mutant refuse-name '/MUTANT:absent/d' "an absent step let through"
  mutant named '/MUTANT:needs/d' "the needs not followed"
fi
echo "steps-test: $n checks, $bad failed"
[ $bad = 0 ]
