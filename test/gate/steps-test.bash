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
#  6. the store and the steps' environment, in a whole gate as in --steps (2026-12-23, the seed audit's findings): no pass of a step whose
#     inputs gained a file while it ran; a kept output that is not the one recorded, or has no digest, a record without its log's
#     digest: the step runs again; a step that ends 0 without a line of its :summary fails; the locale and the time zone are fixed;
#     Go's own executables changed: the gate fails before a step; a step sees one list of names and what it declares, whatever the caller
#     set (BASH_ENV, an exported function, LD_PRELOAD, MAKEFLAGS, a name another step declares), which is named, and refused by --steps;
#     a GATE_HEAVY_CMD that runs nothing refused; two runs in a checkout refused; an input changed and put back while the step ran: no pass
#  7. no process of a toy gate left: its logs removed under it, the gate killed with no EXIT trap, this test ended early
#     (gate-leaks-1225)
#  8. mutants: each rule taken out of a copy of bin/gate, the runner or the planner, and its control must fail there
# About 8 minutes (a bin/gate start takes 3-4 s), one process. Usage: test/gate/steps-test.bash [GATE-SCRIPT]   (another bin/gate, the mutants')
# (8, the longer half, is two tests' of their own, side by side with this one: steps-mutants-test and steps-mutants-2-test run this script
# with STEPS_TEST_ONLY=mutants and STEPS_TEST_HALF 1 and 2, every second mutant each; no HALF: all)
# STEPS_TEST_ONLY=NAME: one control; STEPS_TEST_SED=FILE:::EXPRESSION: the toy's copy of FILE edited first (the mutants of the runner and planner)
# needs: exe (the planner on stage 0)
# gate-tests: first (with steps-mutants-test the longest by far)
set -u
here=$(cd "$(dirname "$0")/../.." && pwd)
: "${ARBACE_HOST_EXE:?set ARBACE_HOST_EXE to stage 0 (a tool must not build one here)}"
exe=$ARBACE_HOST_EXE gate=${1:-$here/bin/gate}
case $gate in /*) ;; *) gate=$PWD/$gate ;; esac
mkdir -p "${TMPDIR:-$here/.tmp/tmp}"
t=$(mktemp -d "${TMPDIR:-$here/.tmp/tmp}/steps-test.XXXXXX") || exit 2
# (gate-leaks-1225: a toy gate runs under timeout, in a process group of its own, which a signal to this test does not reach: it
# runs beside the test, which waits for it, and a test that ends early ends it by its PID, timeout passing the signal to its group,
# before the scratch is removed)
gpid=
run() { "$@" & gpid=$!; wait "$gpid"; local s=$?; gpid=; return "$s"; }   # a child waited for beside this shell, so that a signal is acted on
end() { [ -z "$gpid" ] || { kill "$gpid" 2>/dev/null; wait "$gpid"; }; [ -n "${KEEP:-}" ] || rm -rf "${t:?}"; }
trap end EXIT
trap 'exit 129' HUP; trap 'exit 130' INT; trap 'exit 143' TERM
n=0 bad=0
ok() { n=$((n + 1)); echo "ok   $*"; }
no() { n=$((n + 1)); bad=$((bad + 1)); echo "FAIL $*"; }
r=$t/root; mkdir -p "$r"/{bin,test/gate,test/oracle,test/c/host,seed,jdk/javac,arbace,go,overlay,x509roots,tamago/goroot,tools/godump,core,.tmp/tmp,target/seed} "$t"/{goroot/{src,test,bin},jdk}
cp -r "$here/bin/lib" "$r/bin/"; cp "$gate" "$r/bin/gate"; cp "$here/bin/gate-lane" "$here/bin/heavy-lock" "$r/bin/"; chmod +x "$r/bin/gate"
for f in plan sourced left_out crops lanes clean; do cp "$here/test/gate/$f.ae" "$r/test/gate/"; done
cp "$here/arbace/datafile.ae" "$r/arbace/"   # (plan.ae reads the store by it since 12-24, stage 0 has none of its own)
if [ -n "${STEPS_TEST_SED:-}" ]; then
  f=${STEPS_TEST_SED%%:::*}; cp "$r/$f" "$t/unedited"; sed -i -E "${STEPS_TEST_SED#*:::}" "$r/$f"
  cmp -s "$r/$f" "$t/unedited" && { echo "STEPS_TEST_SED changes nothing in $f"; exit 0; }   # (a pass here is a mutant that survives)
fi
echo 1 > "$r/test/gate/epoch"; echo '{:caches []}' > "$r/test/gate/caches.edn"; : > "$r/test/gate/ancestors-arbace-2026.txt"
: > "$r/test/c/host/headers.sha256"; echo x > "$r/test/oracle/frozen-jar.sha256"; echo x > "$r/jdk/javac/platform.sha256"; echo '()' > "$r/arbace/a.ae"; echo '(System/getenv "QQZ_JDK")' > "$r/jdk/o.ae"
# (every directory and file the key of javac's tool hashes, which the steps' environment asks: one that is missing is no key, fail-open-keys-test)
for f in go overlay x509roots tamago/goroot tools/godump; do echo x > "$r/$f/x.txt"; done; for f in j2g repr-go build-go jrt goi; do [ -e "$r/bin/$f" ] || : > "$r/bin/$f"; done
# (a toolchain with a bin/go of its own, and a stage 0 with the digests of its executables, one small file for all: what
# bin/lib/seed-go.bash's seed_go_tools_check and seed_go_exes_whole look at)
mkdir -p "$r/lib" "$r/core/skip"; echo l > "$r/lib/a.txt"; echo z > "$r/core/skip/z"; printf '#!/bin/sh\n' > "$t/goroot/bin/go"; chmod +x "$t/goroot/bin/go"
echo go-toy > "$t/goroot/VERSION"; echo p > "$t/goroot/src/p.go"; echo q > "$t/goroot/test/q.go"
tree() { (cd "$t/goroot" && find "$@" -type f -print0 | LC_ALL=C sort -z | xargs -0 sha256sum | sha256sum | cut -c1-64); }
echo "$(tree VERSION src)  go-toy" > "$r/seed/goroot.sha256"; echo "$(tree test)" > "$r/seed/goroot-test.sha256"; echo "seed0  x" > "$r/seed/arbace-seed-go.tar.xz.sha256"
# (stage 0 under this host's arch: under amd64/ alone, an arm64 host's gate found none and 50 checks failed at "the oracle
# tier's hosts ... no plan", which names no cause; the Mac, 2026-12-24)
case $(uname -m) in aarch64) arch=arm64 ;; *) arch=amd64 ;; esac; mkdir -p "$r/target/seed/$arch"   # (arbace_host_arch's)
# (a symbolic link: a hard link has stage 0's age, and a gate running in this checkout prunes .tmp/tmp of files older than two days)
ln -s "$exe" "$r/target/seed/$arch/arbace"; echo seed0 > "$r/target/seed/seed.sha256"
echo n > "$r/target/seed/note"; printf 'of x\n%s 2 note\n' "$(sha256sum < "$r/target/seed/note" | cut -c1-64)" > "$r/target/seed/exes.sha256"
fake() { printf '#!/bin/bash\n%s\n' "$2" > "$r/bin/$1"; chmod +x "$r/bin/$1"; }
fake markers-check 'echo "markers: ok"'
fake seed 'case $1 in --kept) echo kept ;; --check) echo pinned ;; *) echo "stage 0 kept" ;; esac'
fake arbace-go 'case "$*" in --gate-key) echo aaaaaaaaaaaaaaaaaaaaaaaa ;; --gate-rest-key) echo rest ;; *) echo "$*" >> "'"$t"'/ran/log"; echo built ;; esac'
fake javac-vendor 'echo built'
# the steps' tool: notes that it ran; hook/NAME a script run in the step (a failure, an edit while it runs); the paths in its text, since the
# gate drops a variable a tool reads
fake tool 'echo "ran $1"; echo "$1" >> "'"$t"'/ran/log"; [ ! -f "'"$t"'/hook/$1" ] || . "'"$t"'/hook/$1"'
# (the fake tool sources a hook the control writes: a path no text gives, so judged, as the planner asks of this checkout's own)
printf '{"bin/tool" {"%s/hook/$1" ["a hook a control writes under the test scratch"]}}\n' "$t" > "$r/test/gate/source-judged.edn"
printf 'check-makefile:\n\t@true\n' > "$r/Makefile"; printf '/.tmp/\n/target/\n*.o\n/test/bytecode/classes/\n' > "$r/.gitignore"
echo c > "$r/core/z"; echo o > "$r/core/other"; echo d > "$r/doc.txt"
mkdir -p "$r/test/bytecode"; echo k > "$r/test/bytecode/check.ae"   # (committed, so that git names classes/ itself, as in the real tree)
cat > "$r/test/gate/steps.edn" <<'EOT'
{:groups {:core ["core/z" "bin/tool"]}
 :steps
 [{:name b1 :phase :build :kind :build :mem-gib 1 :cmd "bin/tool b1"}
  {:name b2 :phase :build :kind :build :mem-gib 1 :cmd "bin/tool b2"}
  {:name e1 :phase :essential :mem-gib 1 :cmd "bin/tool e1" :inputs [:core]}
  {:name e2 :phase :essential :mem-gib 1 :cmd "bin/tool e2" :inputs [:core] :chain c}
  {:name e3 :phase :essential :mem-gib 1 :cmd "bin/tool e3" :inputs [:core] :chain c :needs [e2 b1]}
  {:name d1 :phase :essential :mem-gib 1 :cmd "bin/tool d1" :inputs ["core/" "!core/skip/" "lib/*.txt"]}
  {:name h1 :phase :essential :mem-gib 1 :heavy true :cmd "bin/tool h1" :inputs [:core]}
  {:name s1 :phase :essential :mem-gib 1 :cmd "bin/tool s1; [ -f .tmp/silent ] || echo judged 1 of 1" :inputs [:core] :summary ["^judged" 1]}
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
  (cd "$r" && exec env -i PATH="$PATH" HOME="$HOME" TMPDIR="$r/.tmp/tmp" GOCACHE="$r/.tmp/gocache" ARBACE_GOROOT="$t/goroot" JDK="$t/jdk" \
     ARBACE_GATE_STORE="$store" GATE_HEAVY_CMD=env GATE_DISK_FREE_FILE="$t/free" GATE_DISK_WAIT=0 GATE_LANE_POLL=1 GATE_LANE_MEMAVAIL_KIB=52428800 \
     ${ev[@]+"${ev[@]}"} timeout 300 bin/gate "$@") > "$t/out" 2>&1 & gpid=$!; wait "$gpid"; st=$?; gpid=; }
ran() { LC_ALL=C sort "$t/ran/log" | tr '\n' ' ' | sed 's/ $//'; }
passes() { (cd "$store" 2>/dev/null && ls -d */*.edn 2>/dev/null | cut -d/ -f1 | LC_ALL=C sort -u | tr '\n' ' ' | sed 's/ $//'); }
fresh() { rm -rf "${store:?}" "${t:?}/hook"; mkdir -p "$t/hook"; echo 104857600 > "$t/free"; (cd "$r" && rm -f .tmp/silent && git reset -q --hard "${1:-main}" && git clean -qfd && rm -f core/a.o); }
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
  fresh; mkdir -p "$r/test/bytecode/classes"; echo x > "$r/test/bytecode/classes/A.class"; G -- --steps e1
  is 0 "e1" "e1" '^== gate --steps passed' "the class files made from their pinned pack, left by another step: the pass stands"
  echo x > "$r/core/a.o"; G -- --steps e2; is 2 "" "e1" 'core/a.o' "refused: another ignored file beside them"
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

# ---- 6. the store, the verdict and the environment, in the whole gate too
all="b1 d1 e1 e2 e3 h1 s1"   # what the essential gate runs here (its passes: the same without the build b1)
if go added; then
  fresh; echo 'echo x > core/new' > "$t/hook/d1"; G --
  is 0 "$all" "e1 e2 e3 h1 s1" 'pass of d1 not recorded: its inputs changed while it ran: core/new: ADDED' "a whole gate, a file added under a step's inputs while it ran: no pass of it, the others' recorded"
  fresh; echo 'echo x > lib/b.txt' > "$t/hook/d1"; G --
  is 0 "$all" "e1 e2 e3 h1 s1" 'pass of d1 not recorded.*lib/b.txt: ADDED' "one that a rule with a star selects: the same"
  fresh; echo 'rm core/other' > "$t/hook/d1"; G --; is 0 "$all" "e1 e2 e3 h1 s1" 'pass of d1 not recorded.*core/other' "one removed: the same"
  fresh; echo 'mkdir -p core/skip; echo x > core/skip/a; echo x > lib/b.md' > "$t/hook/d1"; G --
  is 0 "$all" "d1 e1 e2 e3 h1 s1" '^== gate passed' "files that the rules leave out, or do not name: its pass is recorded"
fi
if go outs; then
  fresh; G -- --steps use; is 0 "out use" "out use" '^== gate --steps passed' "a producer and its consumer"
  k=$(basename "$(ls "$store"/out/*.edn)" .edn); grep -q ":out-sha256 \"[0-9a-f]\{64\}\"" "$store/out/$k.edn" && ok "the producer's record has its output's digest" || no "the record: $(cat "$store/out/$k.edn")"
  G -- --steps use; is 0 "" "out use" '^ +skipped +use ' "both skipped, the output put back"
  echo damaged > "$store/out/$k.out/v"; G -- --steps out
  is 0 "out" "out use" '^ +ok +out ' "a kept output changed in the store: no pass, the producer runs again"
  G -- --plan --steps out; says 'skip +out ' && ok "and its new pass stands" || { no "the new pass"; show; }
  echo damaged > "$store/out/$k.out/v"; G -- --plan --steps out; says 'run +out .*keeps an output that is not the one it recorded' && ok "the plan says why" || { no "the plan's reason"; show; }
  sed -i 's/ :out-sha256 "[0-9a-f]*"//' "$store/out/$k.edn"; G -- --plan --steps out; says 'run +out .*no :out-sha256' && ok "a kept output without a digest: no pass" || { no "an output without a digest"; show; }
fi
if go nolog; then
  fresh; G -- --steps e1; sed -i 's/ :log-sha256 "[0-9a-f]*"//' "$store"/e1/*.edn
  G -- --steps e1; is 0 "e1" "e1" '^ +ok +e1' "a record without its log's digest: no pass, the step runs again"
  for l in "$store"/e1/*.log; do echo more >> "$l"; done
  G -- --steps e1; is 0 "e1" "e1" '^ +ok +e1' "a record whose log changed: no pass, the step runs again"
fi
if go log-gone; then
  fresh; G -- --steps e1; rm -f "$store"/e1/*.log
  G -- --steps e1; is 0 "e1" "e1" '^ +ok +e1' "a record whose log is gone from the store: no pass, the step runs again"
fi
if go summary; then
  fresh; : > "$r/.tmp/silent"; G --
  is 1 "$all" "d1 e1 e2 e3 h1" 'FAILED +s1 .*ENDED 0 WITHOUT A LINE OF ITS :summary \(\^judged\)' "a step that ends 0 without a line of its :summary: FAILED in a whole gate, no pass"
  rm -f "$r/.tmp/silent"; G -- --steps s1; is 0 "s1" "d1 e1 e2 e3 h1 s1" '^ +ok +s1 ' "with it: ok"
fi
if go locale; then
  fresh; echo 'env | grep -E "^(LANG|LANGUAGE|LC_[A-Z]*|TZ|CHARSET)=" | sort > "'"$t"'/ran/env"' > "$t/hook/e1"
  G LANG=de_DE.UTF-8 LC_ALL=tr_TR.UTF-8 LC_NUMERIC=de_DE.UTF-8 LC_COLLATE=en_US.UTF-8 LANGUAGE=de TZ=Asia/Tokyo -- --steps e1
  [ "$st" = 0 ] && [ "$(tr '\n' ' ' < "$t/ran/env")" = "LANG=C.UTF-8 TZ=UTC " ] && ok "a step sees LANG C.UTF-8 and TZ UTC, nothing else of the caller's locale" \
    || { no "the step's locale: status $st, $(tr '\n' ' ' < "$t/ran/env")"; show; }
fi
if go gotools; then
  fresh; printf 'seed_go_tools_check() { echo "bin/seed: $1 changed" >&2; return 1; }\n' >> "$r/bin/lib/seed-go.bash"; G --
  is 1 "" "" 'outside: FAILED: bin/seed: .*goroot changed' "Go's own executables changed: the whole gate fails before a step"
fi

if go bare; then
  fresh; echo "tr '\\0' '\\n' < /proc/\$\$/environ | LC_ALL=C sort > '$t/ran/env'" > "$t/hook/e1"
  printf 'bin/tool() { echo stubbed; }\nexport C2R_REFS=1\n' > "$t/bash_env"
  G BASH_ENV="$t/bash_env" 'BASH_FUNC_cat%%=() { echo stubbed; }' LD_PRELOAD="$t/none.so" MAKEFLAGS=-n QQZ.B=1 HTTPS_PROXY=x J2G_FIXTURES=1 QQZ_JDK=1 QQZ_UNREAD=1 --
  is 0 "$all" "d1 e1 e2 e3 h1 s1" "gate: the environment's .*BASH_ENV .*LD_PRELOAD MAKEFLAGS QQZ_JDK reach no step" "a whole gate under BASH_ENV, an exported function, LD_PRELOAD, MAKEFLAGS and switches: every step runs, the names said"
  says 'nor do, though nothing here reads them: .*QQZ.B.*QQZ_UNREAD' && ok "what nothing reads named apart" || { no "the other names"; show 30; }
  names=$(cut -d= -f1 "$t/ran/env" | tr '\n' ' '); extra=
  allowed=$(root=$r bash -c '. "$root/bin/lib/gate-run.bash"; echo $step_env_names')
  for v in $names; do case " $allowed HEAVY_LOCK_WAITS PWD SHLVL _ OLDPWD " in *" $v "*) ;; *) extra="$extra $v" ;; esac; done
  [ -n "$names" ] && [ -z "$extra" ] && ok "the step saw the one list's names alone ($(wc -w <<< "$names"))" || no "the step saw$extra (of: $names)"
  fresh; G J2G_FIXTURES=1 -- --steps env1; is 0 "env1" "env1" 'pass +env1' "the step that declares a name gets it"
  for v in "BASH_ENV=$t/bash_env" 'BASH_FUNC_tool%%=() { echo stubbed; }' "LD_PRELOAD=$t/none.so" MAKEFLAGS=-n QQZ_JDK=1; do refused "${v%%=*} set" "refused: .*${v%%[=%]*}.* set, which no key holds" "$v" -- --steps e1; done
  fresh; G J2G_FIXTURES=1 -- --steps e1; is 2 "" "" 'refused: J2G_FIXTURES set' "refused: a name that only a step not named here declares"
  fresh; G QQZ_UNREAD=1 -- --steps e1; is 0 "e1" "e1" '^== gate --steps passed' "a name nothing reads: said, not refused"
fi
if go heavy; then
  fresh; rm -rf "$r/.tmp/gate-pass"; G GATE_HEAVY_CMD=true ARBACE_GATE_STORE= --; is 2 "" "" 'refused: GATE_HEAVY_CMD=true' "a heavy command that runs nothing: refused"
  G GATE_HEAVY_CMD=true ARBACE_GATE_STORE="$r/.tmp/gate-pass" --; is 2 "" "" 'refused: GATE_HEAVY_CMD=true' "with the shared store given by its name: refused too"
  eval "$(sed -n '/^gate_heavy_ok() {/,/^}/p' "$gate")"; x=
  for c in "" env "flock $t/l" "$here/bin/heavy-lock" "flock -n $t/l" "flock $t/l true" "$t/bin/heavy-lock" "env true" /bin/true; do
    (root=$here ARBACE_GATE_STORE= GATE_HEAVY_CMD=$c; gate_heavy_ok) && x="$x+" || x="$x-"; done
  [ "$x" = "++++-----" ] && ok "taken: none, env, flock FILE, bin/heavy-lock; no other" || no "the heavy commands: $x (want ++++-----)"
fi
if go lock; then
  fresh; exec 7>> "$r/.tmp/gate-run.lock"; flock 7
  G -- --steps e1 7>&-; is 2 "" "" 'another bin/gate runs' "--steps while a run holds the checkout: refused"
  G -- 7>&-; is 2 "" "" 'another bin/gate runs' "a whole gate: the same"; exec 7>&-
fi
if go touched; then
  fresh; echo 'c=$(cat core/other); echo x > core/other; echo "$c" > core/other' > "$t/hook/d1"; G --
  is 0 "$all" "e1 e2 e3 h1 s1" 'pass of d1 not recorded.*core/other: CHANGED WHILE IT RAN' "a whole gate, an input changed and put back while the step ran: no pass of it"
  rm -rf "$store"; G -- --steps d1; is 1 "d1" "" 'no pass +d1' "--steps: no pass, the run fails"
fi
if go hidden; then
  fresh; git -C "$r" update-index --assume-unchanged doc.txt; echo x >> "$r/doc.txt"; G -- --steps e1
  is 2 "" "" 'told to not look.*doc.txt' "refused: a changed file git is told not to look at"; git -C "$r" update-index --no-assume-unchanged doc.txt
fi

# (gate-leaks-1225) the processes whose directory lies under $1, a directory gone too: what a gate of a made-up root left
left() { local p c; for p in /proc/[0-9]*; do c=$(readlink "$p/cwd" 2>/dev/null); case $c in "$1"|"$1"/*|"$1 (deleted)") echo "${p#/proc/}" ;; esac; done; }
# (a control's own leftovers are ended by their PIDs, so that a failing one leaves nothing either)
none_left() {   # (looked for every second, up to 30 s: a loaded host ends them late)
  local l i; for i in $(seq 1 30); do sleep 1; l=$(left "$1" | tr '\n' ' '); [ -n "$l" ] || break; done
  if [ -z "$l" ]; then ok "$2"; else no "$2: left, PIDs $l"; kill $l 2>/dev/null; fi; }
if go leak; then
  fresh; echo 'rm -rf .tmp/gate-steps; : > .tmp/gate-steps' > "$t/hook/e1"; G -- --steps e1   # (no directory there again)
  none_left "$r" "the run's logs gone under it: the gate ends and no process of its root is left"
  # (the gate's own process killed with no EXIT trap: the hook ends the topmost bin/gate under the toy's timeout, and climbs no
  # further: above it are this test's caller's processes, one of which may name bin/gate in its arguments)
  fresh; cat > "$t/hook/e1" <<'EOH'
p=$$ g=
while [ "$p" -gt 1 ]; do
  c=$(tr '\0' ' ' < "/proc/$p/cmdline")
  case $c in "timeout "*) break ;; *"bash bin/gate "*) g=$p ;; esac
  p=$(awk '{ sub(/^.*\) /, ""); print $2 }' "/proc/$p/stat")
done
[ "$p" -le 1 ] || [ -z "$g" ] || kill -9 "$g"
EOH
  G -- --steps e1
  [ "$st" != 0 ] && ok "the gate killed: status $st" || no "the gate not killed by the control's hook: status $st"
  none_left "$r" "a gate killed with no EXIT trap: no process of its root is left"
  # (this test ended early: an inner one, held in a step, ended by its PID)
  env STEPS_TEST_ONLY=held TMPDIR="$t" "$0" "$gate" > "$t/held.out" 2>&1 & gpid=$!
  for i in $(seq 1 300); do ls "$t"/steps-test.*/held > /dev/null 2>&1 && break; sleep 0.2; done
  ls "$t"/steps-test.*/held > /dev/null 2>&1 && ok "the inner test holds its gate in a step" || { no "the inner test reached no step"; sed 's/^/     | /' "$t/held.out" | tail -5; }
  inner=$(ls -d "$t"/steps-test.* 2>/dev/null | head -1)
  kill "$gpid" 2>/dev/null; wait "$gpid"; gpid=
  none_left "${inner:-$t/none}/root" "the test ended early: no process of its root is left"
fi
if [ "$only" = held ]; then
  fresh; echo ": > \"$t/held\"; sleep 60" > "$t/hook/e1"; G -- --steps e1
fi
# ---- 8. the mutants (of this checkout's bin/gate, runner and planner alone)
if [ "$only" = mutants ] && [ $# = 0 ]; then
  m=0 took=0; mine() { m=$((m + 1)); [ $((m % 2)) = $((${STEPS_TEST_HALF:-$m} % 2)) ] && took=$((took + 1)); }
  mutant() {  # mutant CONTROL SED-EXPR WHAT: bin/gate with SED-EXPR applied must fail CONTROL
    mine || return 0
    sed -E "$2" "$gate" > "$t/mutant" && chmod +x "$t/mutant"
    if cmp -s "$gate" "$t/mutant"; then no "mutant ($3): the expression changes nothing"; return; fi
    if run env STEPS_TEST_ONLY=$1 TMPDIR="$t" "$0" "$t/mutant" > "$t/mutant.out" 2>&1; then no "mutant survives ($3): the control $1 passes"; else ok "mutant caught by $1: $3 ($(grep -c '^FAIL' "$t/mutant.out") failed)"; fi; }
  mutant2() {  # mutant2 CONTROL FILE SED-EXPR WHAT: the toy's FILE with SED-EXPR applied must fail CONTROL
    mine || return 0
    if run env STEPS_TEST_SED="$2:::$3" STEPS_TEST_ONLY=$1 TMPDIR="$t" "$0" "$gate" > "$t/mutant.out" 2>&1; then no "mutant survives ($4): $(tail -1 "$t/mutant.out")"
    else ok "mutant caught by $1: $4 ($(grep -c '^FAIL' "$t/mutant.out") failed)"; fi; }
  mutant2 added bin/lib/gate-run.bash '/MUTANT:added/d' "an added file not looked for"
  mutant2 outs test/gate/plan.ae 's/^( +)bad-out \(when .*MUTANT:out-plan$/\1bad-out nil/' "a kept output's digest not asked by the plan"
  mutant2 nolog test/gate/plan.ae 's/\(= \(str \(:log-sha256 %\)\) \(file-sha256 lg\)\)/true/' "a record without its log's digest, or with another, taken for a pass"
  mutant2 log-gone test/gate/plan.ae 's/\(and \(\.isFile lg\)   ; MUTANT:log-gone/(or (not (.isFile lg))/' "a record whose log is gone taken for a pass"
  mutant2 summary bin/lib/gate-run.bash '/MUTANT:summary/d' "a missing :summary line not a failure"
  mutant2 bare bin/lib/gate-run.bash 's/^    env -i "/    env "/' "a step's environment not emptied"
  mutant bare 's/^if .*MUTANT:start-again$/if false; then/' "the gate not started again from an empty environment"
  mutant bare '/MUTANT:declared/d' "a declared name that no named step declares not refused"
  mutant heavy '/MUTANT:heavy/d' "any heavy command taken"
  mutant lock '/MUTANT:lock/d' "two runs in a checkout"
  mutant2 touched bin/lib/gate-run.bash '/MUTANT:touched/d' "an input changed and put back not seen"
  mutant hidden '/MUTANT:hidden/d' "git's hidden files not asked"
  mutant locale '/MUTANT:locale/d' "the caller's locale and time zone passed on"
  mutant dirty '/MUTANT:clean-tree/d' "the clean tree not asked"
  mutant env '/MUTANT:env/d' "a variable no key holds dropped in silence, as in a whole gate"
  mutant changed '/MUTANT:tree-at-record/d' "the tree not looked at again before a pass is recorded"
  mutant head '/MUTANT:head-at-record/d' "HEAD not looked at again"
  mutant failed '/MUTANT:verdict/d' "a step without a pass not said"
  mutant changed '/MUTANT:verdict/d' "a pass not recorded taken for one"
  mutant2 leak bin/lib/gate-run.bash 's|^  while kill -0 "\$\$" .*; do$|  while :; do|' "a sampler that does not end with its gate"
  mutant more 's|GATE_SUBSUME=0 GATE_CANARY=0 run_plan|GATE_CANARY=0 run_plan|' "the cover left on: a named essential step may be covered"
  mutant refuse-name '/MUTANT:absent/d' "an absent step let through"
  mutant named '/MUTANT:needs/d' "the needs not followed"
fi
[ -n "$only" ] && [ "$only" != mutants ] || none_left "$r" "no process of the made-up root is left at the test's end"
# (a half that ran nothing would pass)
[ "$only" != mutants ] || { [ $m -ge 20 ] && [ $((took * 2)) -ge $((m - 1)) ]; } || no "the mutants: $took of $m run"
echo "steps-test${only:+ ($only)}: $n checks, $bad failed"
[ $bad = 0 ]
