# jsi's runs (doc/js/SPEC.md §11.4, §11.7.1, §11.7.3; JS4.2b, queue 663): `bin/jsi run` and the eval level's check. Sourced by
# bin/jsi with its root, which calls jsi_check_main VERB ARGS... for the verbs run and check; corpora.bash, build.bash and
# tools.bash sourced first.
#
#   run [--strict] [--module] FILE...     the files evaluated in order as scripts (--module: as modules, JS5.7) of one realm
#                                         on test262's host (`print`, `$262`), then the outcome: completed, threw CTOR: MSG,
#                                         rejected CTOR: MSG, unresolved CTOR: MSG (a module's load or link), aborted: REASON
#                                         (and `missing SLICE: NAME` when the run reached a standard built-in not built yet)
#   check [--record] [--jobs N] [--only LIST | --essential] [--work DIR]
#                                         the eval level: jsi's own run cases (test/js/jsi/run/NAME.js, the expected output in
#                                         NAME.out, written from ECMA-262), test262's runs of JS4's directories (below) and
#                                         QuickJS's five tests (§11.7.2: by their own asserts, a failure naming its test
#                                         function; test_cyclic_import a module, JSS38 (a)), each judged by arbace.js.check on
#                                         stage 0 by the test's own metadata, with the negative controls of
#                                         test/js/controls-eval.txt, every row passing or in a class of
#                                         test/js/divergences-eval.edn, against the record test/js/check-eval.edn
#                                         (--record: written from a run that holds); --only LIST: the runs of LIST's paths
#                                         (test/...) alone, judged, not held to the record; --essential (JS4.6): the IDs of
#                                         test/js/essential-eval.txt alone (every one planned), with the controls, each row
#                                         :pass and equal to its row in the record (JS12's gate fragment)
#   check --aot [--record] [--only LIST | --essential] [--slice N] [--work DIR]
#                                         JS9.3, JS9.4: the AOT level (bin/lib/jsi/aot.bash): the eval level's plan run by AOT
#                                         programs, slices of N runs (default 5,000) each built by js2g (a function's Go its
#                                         shape's, each shape written once a slice) and TamaGo's go, one build at a time and a
#                                         slice's runs beside the next one's build, run and removed, the harness files compiled
#                                         once into packages of their own; judged by arbace.js.check aot (eval's verdict, then
#                                         the AOT rule: a run with a function of a unit known at build on the machine fails),
#                                         with test/js/controls-aot.txt, test/js/divergences-aot.edn, against
#                                         test/js/check-aot.edn; --essential (JS9.6): the IDs of
#                                         test/js/essential-aot.txt alone (one slice), with the controls, each row :pass
#                                         and equal to its row in the record
#
# The directories (§11.7.4's, every one since JS4.6, and RegExp's beside them): test262's test/language, the built-ins'
# (below: the core built-ins', test/annexB/language and test/annexB/built-ins' Array, Function, Object, String, escape and
# unescape, and RegExp's, its RegExpStringIteratorPrototype and Annex B's RegExp, made ahead without the matcher; JS5's
# directories; since JS5.9 test/harness, the harness's own tests: every file of the four in a row or out by a rule,
# test/js/census.bash). Each
# file's runs planned from its metadata (bin/repr-js corpus list's test262.tsv, the includes from its front matter) as §11.7.1 and
# §11.7.4 say: out of scope (test/js/features.edn) not recorded; a :pending feature's not recorded (none since JS6T.5:
# Temporal, JSS35 (b), left it, its files built-ins/Temporal's 4,617 in scope and Date's 8 toTemporalInstant files, rows since
# JS6T.1, :skip by type until JS6T.4, doc/js/SPEC.md §15.3); no row is a :skip (each slice retired its own rule:
# JS5.9 the plan's last JS5 notes, JS6.2 RegExp's features, JS6.3a the property escapes, JS6.4 Date, JS6.5 the last,
# Intl's features, which no file of the four directories names, JS6T.5 Temporal's types); a module file runs in mode module, its includes as
# scripts first, a resolution negative judged by its load's or link's error; a CanBlockIsFalse file not recorded: jsi's
# main agent can block, JSS39 (a)); else its runs (both modes, onlyStrict, noStrict, raw; an async file's mode with ",async", JS5.2a: doneprintHandle.js after sta.js, judged by the last Test262:AsyncTest line
# $DONE printed).
# QuickJS's test_language.js, test_closure.js, test_loop.js, test_bigint.js and test_cyclic_import.js (quickjs:tests/FILE)
# read in place from Go's module cache at the C crop's pin (jscorp_quickjs_root). The work (default .tmp/jsi/check):
# plan.tsv, JOBS shards of the runs (default 2) and JSI_CHECK_AGENT_SHARDS of the agents' runs (default 4; JS5.6b), each one jsi run-batch (fresh agent
# and realm a run) under ulimit -v 4 GiB and a CPU limit (JSI_CHECK_SHARD_CPU, 1200 s; the runs a stopped shard left each
# retried alone under JSI_CHECK_RUN_CPU, 60 s), out.tsv, results.edn, summary.txt.
# Out of every key: bin/lib/jsi/ is the crop's script library.

. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout

jsi_check_usage() { sed -n '4,31p' "$root/bin/lib/jsi/check.bash" | sed 's/^# \{0,1\}//' >&2; exit 2; }

declare -F jscorp_root >/dev/null || . "$root/bin/lib/repr-js/corpora.bash"
declare -F jsi_build >/dev/null || . "$root/bin/lib/repr-js/build.bash"
declare -F arbace_tool >/dev/null || . "$root/bin/lib/tools.bash"
declare -F limited_cpu >/dev/null || . "$root/bin/lib/limit.bash"

# the directories of test/language the record leaves out: none (JS4.4 took in eval-code, function-code, global-code,
# arguments-object, directive-prologue, identifier-resolution and statements/with; JS4.3 statements/try and statements/throw)
jsi_check_excluded=""
# the built-ins' directories the record covers beside test/language (JS4.5a: Object, Function, Error and the NativeErrors,
# AggregateError, %ThrowTypeError%, Boolean, Symbol, Reflect, and Annex B's Object and Function; JS4.4: Annex B's language and
# eval; the built-ins made ahead of their slices: JS4.5b's Array and its iterator, JS4.5c's String and its iterator, JSON,
# Number, Math, the global functions and values, RegExp without its matcher and its string iterator, JS4.5d's Proxy; JS4.6:
# Annex B's Array, String, escape and unescape, the rest of §11.7.4's, and Annex B's RegExp beside built-ins/RegExp; JS6.4:
# built-ins/Date and annexB/built-ins/Date; JS5.1:
# GeneratorFunction and GeneratorPrototype; JS5.2a: Promise and AsyncFunction; JS5.4: the keyed collections and managed
# memory; JS5.5: BigInt; JS5.6a: ArrayBuffer, DataView, %TypedArray% and its constructors with Annex B's, Uint8Array's base64;
# JS5.6b: SharedArrayBuffer and Atomics; JS5.8: Iterator, its helpers, iterator-sequencing and joint-iteration, and
# explicit resource management: SuppressedError, DisposableStack and AsyncDisposableStack; JS5.9: test/harness, the
# harness's own tests, test262 whole in JS5's scope, test/js/census.bash; JS6T.1: built-ins/Temporal)
jsi_check_builtins="built-ins/Object built-ins/Function built-ins/Error built-ins/NativeErrors built-ins/AggregateError
built-ins/ThrowTypeError built-ins/Boolean built-ins/Symbol built-ins/Reflect annexB/built-ins/Object annexB/built-ins/Function
annexB/language built-ins/eval built-ins/Array built-ins/ArrayIteratorPrototype built-ins/String built-ins/StringIteratorPrototype
built-ins/JSON built-ins/Number built-ins/Math built-ins/parseInt built-ins/parseFloat built-ins/isNaN built-ins/isFinite
built-ins/encodeURI built-ins/encodeURIComponent built-ins/decodeURI built-ins/decodeURIComponent built-ins/global
built-ins/Infinity built-ins/NaN built-ins/undefined built-ins/RegExp built-ins/RegExpStringIteratorPrototype built-ins/Proxy
annexB/built-ins/Array annexB/built-ins/String annexB/built-ins/escape annexB/built-ins/unescape annexB/built-ins/RegExp
built-ins/GeneratorFunction built-ins/GeneratorPrototype built-ins/Promise built-ins/AsyncFunction built-ins/AsyncGeneratorFunction built-ins/AsyncGeneratorPrototype built-ins/AsyncIteratorPrototype built-ins/AsyncFromSyncIteratorPrototype
built-ins/Map built-ins/MapIteratorPrototype built-ins/Set built-ins/SetIteratorPrototype built-ins/WeakMap built-ins/WeakSet
built-ins/WeakRef built-ins/FinalizationRegistry built-ins/BigInt built-ins/ArrayBuffer built-ins/DataView built-ins/TypedArray
built-ins/TypedArrayConstructors annexB/built-ins/TypedArrayConstructors built-ins/Uint8Array built-ins/SharedArrayBuffer built-ins/Atomics
built-ins/Iterator built-ins/SuppressedError built-ins/DisposableStack built-ins/AsyncDisposableStack
built-ins/Date annexB/built-ins/Date harness built-ins/Temporal"
# QuickJS's tests the record runs (§11.7.2), quickjs:tests/FILE
jsi_check_quickjs="test_closure.js test_language.js test_loop.js test_bigint.js"
# QuickJS's module tests (JS5.7), run as modules
jsi_check_quickjs_modules="test_cyclic_import.js"

# jsi_check_plan T262: the plan, ID<TAB>KIND<TAB>PATH<TAB>MODE<TAB>INCLUDES<TAB>NEG-PHASE<TAB>NEG-TYPE<TAB>REASON (KIND run or
# skip), sorted by ID
jsi_check_plan() {
  local t262=$1 list=$root/.tmp/repr-js/lists/test262.tsv oos pend
  [ -s "$list" ] || "$root/bin/repr-js" corpus list test262 >&2
  oos=$(sed -n '/:out-of-scope/,/:pending/p' "$root/test/js/features.edn" | grep -o '^ *{\{0,1\} *"[^"]*"' | tr -d ' {"' | paste -sd, -)
  pend=$(sed -n '/:pending/,$p' "$root/test/js/features.edn" | grep -o '{ *"[^"]*"\|^ *"[^"]*"' | tr -d ' {"' | paste -sd, -)
  awk -F'\t' -v oos="$oos" -v pend="$pend" -v ex="$(echo $jsi_check_excluded)" -v bi="$(echo $jsi_check_builtins)" \
      '
    BEGIN { n = split(oos, o, ","); for (i = 1; i <= n; i++) OOS[o[i]] = 1
            n = split(pend, o, ","); for (i = 1; i <= n; i++) PEND[o[i]] = 1
            k = split(bi, bs, " "); for (i = 1; i <= k; i++) BI["test/" bs[i] "/"] = 1
            m = split(ex, e, " "); for (i = 1; i <= m; i++) EX["test/language/" e[i] "/"] = 1 }
    /^#/ { next }
    $2 != "test" { next }
    { p = $1; g = $3; neg = $4; ntype = $5; f = $7; fl = $8
      inb = 0; for (q in BI) if (index(p, q) == 1) inb = 1
      if (substr(p, 1, 14) != "test/language/" && !inb) next
      for (e in EX) if (index(p, e) == 1) next
      nf = (f == "-") ? 0 : split(f, fs, ",")
      skip = 0; reason = ""
      for (i = 1; i <= nf; i++) if (fs[i] in OOS) skip = 1
      if (skip) next
      for (i = 1; i <= nf; i++) if (fs[i] in PEND) skip = 1
      if (skip) next
      kind = (reason == "") ? "run" : "skip"
      if (fl ~ /(^|,)CanBlockIsFalse(,|$)/) next
      async = ($6 != "-" || fl ~ /(^|,)async(,|$)/) ? ",async" : ""
      if (ntype == "-") ntype = ""
      if (neg == "-") neg = ""
      if (g == "sloppy,strict" || g == "?") { print "test262:" p "\t" kind "\t" p "\tsloppy" async "\t?\t" neg "\t" ntype "\t" reason
                                               print "test262-strict:" p "\t" kind "\t" p "\tstrict" async "\t?\t" neg "\t" ntype "\t" reason }
      else if (g == "module" || fl ~ /(^|,)module(,|$)/) print "test262:" p "\t" kind "\t" p "\tmodule" async "\t?\t" neg "\t" ntype "\t" reason
      else if (g == "strict") print "test262:" p "\t" kind "\t" p "\tstrict" async "\t?\t" neg "\t" ntype "\t" reason
      else if (g == "raw") print "test262:" p "\t" kind "\t" p "\traw" async "\t?\t" neg "\t" ntype "\t" reason
      else print "test262:" p "\t" kind "\t" p "\tsloppy" async "\t?\t" neg "\t" ntype "\t" reason
    }' "$list" | LC_ALL=C sort > "$work/plan0.tsv"
  # QuickJS's four tests (§11.7.2), read in place at the C crop's pin in Go's module cache: one run each, judged by their
  # own asserts (mode quickjs: no harness, sloppy; the outcome names the top-level call the exception left through)
  local qjs f
  qjs=$(jscorp_quickjs_root)
  for f in $jsi_check_quickjs; do
    [ -f "$qjs/tests/$f" ] || { echo "jsi check: no $qjs/tests/$f (QuickJS at the C crop's pin: GOMODCACHE)" >&2; return 1; }
    printf 'quickjs:tests/%s\trun\t%s/tests/%s\tquickjs\t-\t\t\t\n' "$f" "$qjs" "$f"
  done >> "$work/plan0.tsv"
  # QuickJS's test_builtin.js (JSS37 (b), JS5.8): a row a test function, quickjs:tests/test_builtin.js:NAME, NAME taken from the
  # file's top-level calls; each run is a copy made here, in the work, never committed: the file without those calls, then
  # the QuickJS host shim (qjs --std's std.gc as $262.gc, os.setTimeout a job on the queue, JSS37; Arbace's own lines) and the
  # one call, judged by its own asserts as the other QuickJS tests
  local fn copy
  mkdir -p "$work/qjs-fn"
  [ -f "$qjs/tests/test_builtin.js" ] || { echo "jsi check: no $qjs/tests/test_builtin.js" >&2; return 1; }
  for fn in $(sed -n 's/^\(test[A-Za-z0-9_]*\)();$/\1/p' "$qjs/tests/test_builtin.js"); do
    copy=$work/qjs-fn/test_builtin.$fn.js
    { grep -v '^test[A-Za-z0-9_]*();$' "$qjs/tests/test_builtin.js"
      printf '%s\n' 'var std = { gc: function () { $262.gc(); } }, os = { setTimeout: function (f) { Promise.resolve().then(f); } };' "$fn();"; } > "$copy"
    printf 'quickjs:tests/test_builtin.js:%s\trun\t%s\tquickjs\t-\t\t\t\n' "$fn" "$copy"
  done >> "$work/plan0.tsv"
  # QuickJS's module test (JSS38 (a)): run as a module (mode quickjs-module), judged by ECMA-262: it passes when it completes
  # (its front matter's negative, QuickJS's divergence, a design class of test/js/divergences-eval.edn)
  for f in $jsi_check_quickjs_modules; do
    [ -f "$qjs/tests/$f" ] || { echo "jsi check: no $qjs/tests/$f (QuickJS at the C crop's pin: GOMODCACHE)" >&2; return 1; }
    printf 'quickjs:tests/%s\trun\t%s/tests/%s\tquickjs-module\t-\t\t\t\n' "$f" "$qjs" "$f"
  done >> "$work/plan0.tsv"
  # the includes, from each run file's front matter (`includes: [a.js, b.js]` or a `- a.js` list; a file with CR line ends,
  # one of test262's, read by its lines too)
  awk -F'\t' '$2 == "run" && $4 !~ /^quickjs/ { print $3 }' "$work/plan0.tsv" | LC_ALL=C sort -u | sed "s|^|$t262/|" |
    xargs awk -v R="$t262/" 'BEGIN { RS = "\r\n|\r|\n" }
      FNR == 1 { if (f != "") print f "\t" (inc == "" ? "-" : inc); f = substr(FILENAME, length(R) + 1); inc = ""; fm = 0; il = 0 }
      /\/\*---/ { fm = 1; next }
      /---\*\// { fm = 0; il = 0; next }
      fm && /^includes:/ { il = 0; s = $0; sub(/^includes: */, "", s)
                           if (s ~ /^\[/) { gsub(/\[|\]| /, "", s); inc = s } else il = 1; next }
      fm && il && /^ *- / { s = $0; sub(/^ *- */, "", s); gsub(/[ \r]/, "", s); inc = inc (inc == "" ? "" : ",") s; next }
      fm && /^[A-Za-z]/ { il = 0 }
      END { if (f != "") print f "\t" (inc == "" ? "-" : inc) }' > "$work/includes.tsv"
  awk -F'\t' -v OFS='\t' 'NR == FNR { inc[$1] = $2; next } $5 == "?" { $5 = ($3 in inc) ? inc[$3] : "-" } { print }' \
    "$work/includes.tsv" "$work/plan0.tsv"
}

jsi_check() {
  local record=0 jobs=2 only= essential= work=$root/.tmp/jsi/check exe t262 i rc=0 t0 n pids=()
  while [ $# -gt 0 ]; do
    case $1 in
      --record) record=1 ;;
      --jobs) jobs=$2; shift ;;
      --only) only=$(cd "$(dirname "$2")" && pwd)/$(basename "$2"); shift ;;
      --essential) essential=$root/test/js/essential-eval.txt ;;
      --work) work=$2; shift ;;
      *) jsi_check_usage ;;
    esac
    shift
  done
  case $work in /*) ;; *) work=$PWD/$work ;; esac
  [ -z "$only$essential" ] || [ $record = 0 ] || { echo "jsi check: --only and --essential do not record" >&2; return 2; }
  [ -z "$only" ] || [ -z "$essential" ] || { echo "jsi check: --only or --essential, not both" >&2; return 2; }
  t0=$(date -u +%s)
  jsi_build; exe=$(jsi_exe)
  t262=$(jscorp_root test262)
  jsi_work_clear "$work" || return 2; mkdir -p "$work/s"
  jsi_check_plan "$t262" > "$work/plan.tsv"
  if [ -n "$only" ]; then
    # a name no run has fails by name (judges-named-1223); the list's first word of a line alone names
    . "$root/bin/lib/core/named.bash" || return 1
    only=$(named_copy "$only" "$work/only.names") || return 1
    named_unjudged "jsi check" "$only" <(cut -f3 "$work/plan.tsv") || return 1
    awk -F'\t' 'NR == FNR { want[$1] = 1; next } ($3 in want)' "$only" "$work/plan.tsv" > "$work/plan.only" &&
      mv "$work/plan.only" "$work/plan.tsv"
  fi
  # the essential subset: its IDs' runs alone, each listed ID planned (an ID the plan lacks fails the check)
  if [ -n "$essential" ]; then
    grep -v '^#' "$essential" | awk 'NF { print $1 }' | LC_ALL=C sort -u > "$work/essential.txt"
    awk -F'\t' 'NR == FNR { have[$1] = 1; next } !($1 in have) && $1 !~ /^own:/' "$work/plan.tsv" "$work/essential.txt" > "$work/essential.missing"
    if [ -s "$work/essential.missing" ]; then
      echo "jsi check: essential IDs the plan lacks: $(head -5 "$work/essential.missing" | tr '\n' ' ')" >&2; return 1
    fi
    awk -F'\t' 'NR == FNR { want[$1] = 1; next } ($1 in want)' "$work/essential.txt" "$work/plan.tsv" > "$work/plan.only" &&
      mv "$work/plan.only" "$work/plan.tsv"
  fi
  # the runs: test262's in JOBS shards (the controls' subjects are among them), jsi's own cases apart; the runs of
  # agents (JS5.6b: an include of atomicsHelper.js), which mostly sleep and wait, in JSI_CHECK_AGENT_SHARDS shards of their
  # own (default 4) beside them, so their waits overlap the other shards' work
  awk -F'\t' -v R="$t262" '$2 == "run" { print $1 "\t" $4 "\t" ($3 ~ /^\// ? $3 : R "/" $3) "\t" $5 }' "$work/plan.tsv" |
    awk -F'\t' -v j="$jobs" -v a="${JSI_CHECK_AGENT_SHARDS:-4}" -v w="$work/s" '
      $4 ~ /(^|,)atomicsHelper\.js(,|$)/ { print > (w "/a" (na++ % a) ".tsv"); next }
      { print > (w "/" (n++ % j) ".tsv") }'
  local shards
  shards=$(cd "$work/s" && ls *.tsv 2>/dev/null | sed 's/\.tsv$//')
  # each shard under a CPU limit (JSI_CHECK_SHARD_CPU seconds, default 1200: a shard of the whole scope spends about 3 s, each run
  # being under jsi's step limit), a loop or a crash costing its shard's rest; then the quiet retry: every run of a shard that
  # has no line, alone, under a CPU limit of JSI_CHECK_RUN_CPU (default 60; wall cap four times it), a run that fails alone its
  # row's outcome
  for i in $shards; do
    [ -s "$work/s/$i.tsv" ] || continue
    ( ulimit -v 4194304; ulimit -t "${JSI_CHECK_SHARD_CPU:-1200}"
      command time -v "$exe" run-batch --harness "$t262/harness" "$work/s/$i.tsv" > "$work/s/$i.out" 2> "$work/s/$i.time" ) &
    pids+=($!)
  done
  # (a shard's status is not enough: time -v exits 0 for a program the CPU limit killed; the lines tell)
  for i in "${pids[@]}"; do wait "$i" || true; done
  local left=0
  for i in $shards; do
    [ -s "$work/s/$i.tsv" ] || continue
    awk -F'\t' 'FILENAME == ARGV[1] { done[$1] = 1; next } !($1 in done)' "$work/s/$i.out" "$work/s/$i.tsv" > "$work/s/$i.left"
    [ -s "$work/s/$i.left" ] && left=1
  done
  if [ $left = 1 ]; then
    local line id st cpu=${JSI_CHECK_RUN_CPU:-60} retried=0
    for i in $shards; do
      [ -s "$work/s/$i.tsv" ] || continue
      while IFS= read -r line; do
        id=${line%%$'\t'*}; retried=$((retried + 1))
        printf '%s\n' "$line" > "$work/s/one.tsv"
        ARBACE_MEM_GIB=4 limited_cpu "$cpu" $((4 * cpu)) "$exe" run-batch --harness "$t262/harness" "$work/s/one.tsv" \
          > "$work/s/one.out" 2>/dev/null && st=0 || st=$?
        if [ $st = 0 ] && [ -s "$work/s/one.out" ]; then cat "$work/s/one.out" >> "$work/s/$i.out"
        else printf '%s\taborted: the run alone, status %s (a CPU limit of %s s, a wall cap or a crash)\t-\t0\t0\n' "$id" "$st" "$cpu" \
               >> "$work/s/$i.out"; fi
      done < "$work/s/$i.left"
    done
    echo "jsi check: a shard stopped; $retried run(s) retried alone" >&2
  fi
  cat "$work"/s/*.out | LC_ALL=C sort > "$work/out.tsv"
  # the controls' runs that need a run of their own (a file without an include it has, a noStrict file run strict, a run
  # after another test in its realm, a QuickJS test whose first assert's expected value is changed: a copy made here, in the
  # work, never committed; JS5.2a: an async test whose $DONE prints nothing, a file of the work evaluated before it, and one
  # whose job queue is never drained; JS5.7: a module test run as a sloppy script; JS5.8: a test run with DisposeResources in
  # the order the resources were added)
  jsi_check_ctl_runs "$work" "$t262" "$root/test/js/controls-eval.txt"
  if [ -s "$work/ctl-runs.tsv" ]; then
    (ulimit -v 4194304; "$exe" run-batch --harness "$t262/harness" "$work/ctl-runs.tsv") > "$work/ctl-out.tsv" || rc=1
  else : > "$work/ctl-out.tsv"; fi
  # jsi's own run cases: each file's output (print's lines and the outcome) against its .out; with them jsi run's own host's
  # cases (test/js/jsi/run/host/NAME.js, ID own:host/NAME, doc/js/SPEC.md §11.7.1's "jsi run's host": console, queueMicrotask,
  # setInterval, clearInterval and clearTimeout, standard error read with standard output, in order), which the AOT and page levels leave out
  # each own run bounded at jsi_own_bound seconds (a run whose cleared timer still held it would idle, its wall limit lifted
  # by its first timer): one that outlives the bound is ended and fails, its line naming the bound
  local jsi_own_bound=10 late
  : > "$work/own.tsv"
  for f in "$root"/test/js/jsi/run/*.js "$root"/test/js/jsi/run/host/*.js; do
    [ -f "$f" ] || continue
    local name got
    name=${f#"$root"/test/js/jsi/run/}; name=${name%.js}
    [ -z "$essential" ] || grep -qx "own:$name" "$work/essential.txt" || continue
    got=$( (cd "$root" && ulimit -v 4194304 && exec timeout -k 5 "$jsi_own_bound" "$exe" run --zone utc "test/js/jsi/run/$name.js") 2>&1
      echo $? > "$work/own.st")
    late=; case $(cat "$work/own.st") in 124|137) late="timed out past ${jsi_own_bound} s; " ;; esac
    if [ -z "$late" ] && [ "$got" = "$(cat "${f%.js}.out")" ]; then printf 'own:%s\tpass\t\n' "$name"
    else printf 'own:%s\tfail\t%sgot %s\n' "$name" "$late" "$(printf '%s' "$got" | tr '\n\t' '| ' | cut -c1-300)"; fi >> "$work/own.tsv"
  done
  # the own cases' negative controls (test/js/controls-eval.txt's lines whose subject is own:NAME): self, the case's run must
  # equal its .out; fault=NAME, its run with jsi run's --fault NAME (go/arbace/jsi/webhost.ae), must differ; WORK/own-ctl.tsv
  # (ID HELD REASON), judged by arbace.js.check with the others
  : > "$work/own-ctl.tsv"
  local cid csubj cmode cwant cgot cn
  local -a cflags
  while read -r cid csubj cmode; do
    case $csubj in own:*) ;; *) continue ;; esac
    cn=${csubj#own:}; cwant=pass; case $cid in _control/*) cwant=fail ;; esac
    case $cmode in
      self) cflags=() ;;
      fault=*) cflags=(--fault "${cmode#fault=}") ;;
      *) printf '%s\tno\t%s: unknown mode %s\n' "$cid" "$csubj" "$cmode" >> "$work/own-ctl.tsv"; continue ;;
    esac
    if [ ! -f "$root/test/js/jsi/run/$cn.js" ]; then printf '%s\tno\t%s: no such case\n' "$cid" "$csubj" >> "$work/own-ctl.tsv"; continue; fi
    got=$( (cd "$root" && ulimit -v 4194304 && exec timeout -k 5 "$jsi_own_bound" "$exe" run --zone utc "${cflags[@]}" "test/js/jsi/run/$cn.js") 2>&1
      echo $? > "$work/own.st")
    late=; case $(cat "$work/own.st") in 124|137) late=" (timed out past ${jsi_own_bound} s)" ;; esac
    cgot=fail; [ -z "$late" ] && [ "$got" = "$(cat "$root/test/js/jsi/run/$cn.out")" ] && cgot=pass
    printf '%s\t%s\t%s %s judged %s%s, must %s\n' "$cid" "$([ $cgot = $cwant ] && echo yes || echo no)" "$csubj" "$cmode" "$cgot" "$late" "$cwant" >> "$work/own-ctl.tsv"
  done < <(grep -v '^#' "$root/test/js/controls-eval.txt" | awk 'NF >= 3')
  controls_listed "jsi check" "$root/test/js/controls-eval.txt" || rc=1
  # the judgment on stage 0
  local mode=check
  [ $record = 1 ] && mode=record
  [ -n "$only" ] && mode=only
  [ -n "$essential" ] && mode=essential
  (cd "$root" && ulimit -v 4194304 && GOMEMLIMIT=1500MiB arbace_tool -m arbace.js.check eval "$work" test/js/controls-eval.txt \
     test/js/divergences-eval.edn test/js/check-eval.edn "$mode" "$(echo $jsi_check_excluded)" "$(echo $jsi_check_builtins)") > "$work/judge.log" 2>&1 || rc=1
  # the summary: rows by result and class, the runs' speed and jsi's peak memory
  local runs us peak
  runs=$(wc -l < "$work/out.tsv")
  us=$(awk -F'\t' '{ s += $5 } END { print s + 0 }' "$work/out.tsv")
  peak=$(grep -h 'Maximum resident' "$work"/s/*.time | awk '{ if ($NF > m) m = $NF } END { print m }')
  { cat "$work/judge.log"
    echo "runs $runs, jsi's time ${us} us summed ($(( runs > 0 ? us / runs : 0 )) us a run), jsi's peak RSS ${peak} KiB (a shard)"
    echo "wall $(( $(date -u +%s) - t0 )) s"
  } > "$work/summary.txt"
  cat "$work/summary.txt"
  [ $rc = 0 ] || { echo "jsi check: FAIL (the work: $work)" >&2; return 1; }
  echo "jsi check: ok"
}

# jsi_check_ctl_runs WORK T262 CONTROLS: WORK/ctl-runs.tsv, the runs of the controls of CONTROLS that need a run of their own
# (run-batch lines; WORK/plan.tsv the plan; the assert-changed copies and the nodone file in WORK/ctl/), for the eval level's
# check and the AOT level's (bin/lib/jsi/aot.bash)
jsi_check_ctl_runs() {
  local work=$1 t262=$2 controls=$3
  : > "$work/ctl-runs.tsv"
  awk '!/^#/ && NF >= 3 && ($3 == "no-include" || $3 == "strict" || $3 == "shared" || $3 == "assert-changed" || $3 == "nodone" || $3 == "nodrain" || $3 == "dispose-forward" || $3 == "script") { print $1 "\t" $2 "\t" $3 "\t" $4 }' \
    "$controls" 2>/dev/null |
    while IFS=$'\t' read -r cid subj mode arg; do
      if [ "$mode" = assert-changed ]; then
        local src copy
        src=$(awk -F'\t' -v s="$subj" '$1 == s { print $3 }' "$work/plan.tsv")
        [ -n "$src" ] || continue
        copy=$work/ctl/${cid//\//_}.js
        mkdir -p "$work/ctl"
        # the first line that calls assert (`assert(ACTUAL, EXPECTED...)` at a line's start, not the function's
        # definition): EXPECTED becomes "changed:" + EXPECTED, a string no actual value of the test equals
        awk 'done == 0 && /^[ \t]*assert\(/ && index($0, ", ") > 0 { i = index($0, ", "); $0 = substr($0, 1, i + 1) "\"changed:\" + " substr($0, i + 2); done = 1 }
             { print } END { if (!done) exit 1 }' "$src" > "$copy" || { echo "jsi check: $cid: no assert call in $src" >&2; continue; }
        printf '%s\tquickjs\t%s\t-\n' "$cid" "$copy"
        continue
      fi
      if [ "$mode" = nodone ]; then
        mkdir -p "$work/ctl"
        printf 'function $DONE(error) {}\n' > "$work/ctl/nodone.js"
        arg=$work/ctl/nodone.js
      fi
      awk -F'\t' -v s="$subj" -v c="$cid" -v m="$mode" -v a="$arg" -v R="$t262" -v OFS='\t' '$1 == s {
          inc = $5
          if (m == "no-include") { n = split(inc, x, ","); inc = ""; for (i = 1; i <= n; i++) if (x[i] != a) inc = inc (inc == "" ? "" : ",") x[i]
                                   if (inc == "") inc = "-"; print c, $4, R "/" $3, inc }
          else if (m == "shared") print c, $4, R "/" $3, inc, R "/" a
          else if (m == "nodone") print c, $4, R "/" $3, inc, a
          else if (m == "nodrain") print c, $4 ",nodrain", R "/" $3, inc
          else if (m == "dispose-forward") print c, $4 ",dispose-forward", R "/" $3, inc
          else if (m == "script") { md = $4; sub(/^module/, "sloppy", md); print c, md, R "/" $3, inc }
          else print c, "strict", R "/" $3, inc }' "$work/plan.tsv"
    done > "$work/ctl-runs.tsv" >> "$work/ctl-runs.tsv"
}

jsi_check_main() {
  local verb=${1:-}; shift || true
  case $verb in
    run) jsi_build; exec "$(jsi_exe)" run "$@" ;;
    check)
      # --aot: the AOT level (JS9.3, bin/lib/jsi/aot.bash)
      case " $* " in
        *" --aot "*) declare -F jsi_aot_check >/dev/null || . "$root/bin/lib/jsi/aot.bash"; jsi_aot_check "$@" ;;
        *) jsi_check "$@" ;;
      esac ;;
    *) jsi_check_usage ;;
  esac
}
