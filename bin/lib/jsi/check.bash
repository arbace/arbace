# jsi's runs (doc/js/SPEC.md §11.4, §11.7.1, §11.7.3; JS4.2b, queue 663): `bin/jsi run` and the eval level's check. Sourced by
# bin/jsi with its root, which calls jsi_check_main VERB ARGS... for the verbs run and check; corpora.bash, build.bash and
# tools.bash sourced first.
#
#   run [--strict] [--module] FILE...     the files evaluated in order as scripts of one realm on test262's host (`print`,
#                                         `$262`), then the outcome: completed, threw CTOR: MSG, rejected CTOR: MSG, aborted:
#                                         REASON (and `missing SLICE: NAME` when the run reached a standard built-in not built
#                                         yet)
#   check [--record] [--jobs N] [--only LIST | --essential] [--work DIR]
#                                         the eval level: jsi's own run cases (test/js/jsi/run/NAME.js, the expected output in
#                                         NAME.out, written from ECMA-262), test262's runs of JS4's directories (below) and
#                                         QuickJS's three tests (§11.7.2: by their own asserts, a failure naming its test
#                                         function), each judged by arbace.js.check on stage 0 by the test's own metadata,
#                                         with the negative controls of test/js/controls-eval.txt, every row passing or in a
#                                         class of test/js/divergences-eval.edn, against the record test/js/check-eval.edn
#                                         (--record: written from a run that holds); --only LIST: the runs of LIST's paths
#                                         (test/...) alone, judged, not held to the record; --essential (JS4.6): the IDs of
#                                         test/js/essential-eval.txt alone (every one planned), with the controls, each row
#                                         :pass and equal to its row in the record (JS12's gate fragment)
#
# The directories (§11.7.4's, every one since JS4.6, and RegExp's beside them): test262's test/language, the built-ins'
# (below: the core built-ins', test/annexB/language and test/annexB/built-ins' Array, Function, Object, String, escape and
# unescape, and RegExp's, its RegExpStringIteratorPrototype and Annex B's RegExp, made ahead without the matcher). Each
# file's runs planned from its metadata (bin/repr-js corpus list's test262.tsv, the includes from its front matter) as §11.7.1 and
# §11.7.4 say: out of scope (test/js/features.edn) not recorded; module, async, private names, generators, a JS5 or JS6 built-in's
# feature a :skip row; else its runs (both modes, onlyStrict, noStrict, raw). QuickJS's test_language.js, test_closure.js and
# test_loop.js (quickjs:tests/FILE) read in place from Go's module cache at the C crop's pin (jscorp_quickjs_root). The work
# (default .tmp/jsi/check): plan.tsv, JOBS shards of the runs (default 2) each one jsi run-batch (fresh agent and realm a run)
# under ulimit -v 4 GiB and a CPU limit (JSI_CHECK_SHARD_CPU, 1200 s; the runs a stopped shard left each retried alone under
# JSI_CHECK_RUN_CPU, 60 s), out.tsv, results.edn, summary.txt. Out of every key: bin/lib/jsi/ is the crop's script library.

jsi_check_usage() { sed -n '4,21p' "$root/bin/lib/jsi/check.bash" | sed 's/^# \{0,1\}//' >&2; exit 2; }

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
# Annex B's Array, String, escape and unescape, the rest of §11.7.4's, and Annex B's RegExp beside built-ins/RegExp; not
# built-ins/Iterator, the iterator helpers, JS5's, nor annexB/built-ins/Date and TypedArrayConstructors, JS6's and JS5's)
jsi_check_builtins="built-ins/Object built-ins/Function built-ins/Error built-ins/NativeErrors built-ins/AggregateError
built-ins/ThrowTypeError built-ins/Boolean built-ins/Symbol built-ins/Reflect annexB/built-ins/Object annexB/built-ins/Function
annexB/language built-ins/eval built-ins/Array built-ins/ArrayIteratorPrototype built-ins/String built-ins/StringIteratorPrototype
built-ins/JSON built-ins/Number built-ins/Math built-ins/parseInt built-ins/parseFloat built-ins/isNaN built-ins/isFinite
built-ins/encodeURI built-ins/encodeURIComponent built-ins/decodeURI built-ins/decodeURIComponent built-ins/global
built-ins/Infinity built-ins/NaN built-ins/undefined built-ins/RegExp built-ins/RegExpStringIteratorPrototype built-ins/Proxy
annexB/built-ins/Array annexB/built-ins/String annexB/built-ins/escape annexB/built-ins/unescape annexB/built-ins/RegExp"
# QuickJS's tests the record runs (§11.7.2), quickjs:tests/FILE
jsi_check_quickjs="test_closure.js test_language.js test_loop.js"

# jsi_check_plan T262: the plan, ID<TAB>KIND<TAB>PATH<TAB>MODE<TAB>INCLUDES<TAB>NEG-PHASE<TAB>NEG-TYPE<TAB>REASON (KIND run or
# skip), sorted by ID
jsi_check_plan() {
  local t262=$1 list=$root/.tmp/repr-js/lists/test262.tsv oos
  [ -s "$list" ] || "$root/bin/repr-js" corpus list test262 >&2
  oos=$(sed -n '/:out-of-scope/,/:pending/p' "$root/test/js/features.edn" | grep -o '^ *{\{0,1\} *"[^"]*"' | tr -d ' {"' | paste -sd, -)
  awk -F'\t' -v oos="$oos" -v ex="$(echo $jsi_check_excluded)" -v bi="$(echo $jsi_check_builtins)" '
    BEGIN { n = split(oos, o, ","); for (i = 1; i <= n; i++) OOS[o[i]] = 1
            k = split(bi, bs, " "); for (i = 1; i <= k; i++) BI["test/" bs[i] "/"] = 1
            m = split(ex, e, " "); for (i = 1; i <= m; i++) EX["test/language/" e[i] "/"] = 1
            js5 = "^(BigInt|explicit-resource-management|TypedArray|resizable-arraybuffer|Set|Map|WeakSet|WeakMap|WeakRef|" \
                  "FinalizationRegistry|Promise|promise-with-resolvers|SharedArrayBuffer|DataView|ArrayBuffer|Atomics|" \
                  "Float16Array|(Big)?(Ui|I)nt(8|16|32|64)(Clamped)?Array|Float(16|32|64)Array|iterator-helpers|set-methods|" \
                  "symbols-as-weakmap-keys|Array.fromAsync|upsert|iterator-sequencing|joint-iteration|Atomics\\..*|" \
                  "arraybuffer-transfer|uint8array-base64)$"
            js6 = "^(regexp-.*|RegExp.*|String.prototype.matchAll|Date.*|Intl.*|Temporal)$" }
    /^#/ { next }
    $2 != "test" { next }
    { p = $1; g = $3; neg = $4; ntype = $5; f = $7; fl = $8
      inb = 0; for (q in BI) if (index(p, q) == 1) inb = 1
      if (substr(p, 1, 14) != "test/language/" && !inb) next
      for (e in EX) if (index(p, e) == 1) next
      nf = (f == "-") ? 0 : split(f, fs, ",")
      skip = 0
      for (i = 1; i <= nf; i++) if (fs[i] in OOS) skip = 1
      if (skip) next
      dir = p; sub(/\/[^\/]*$/, "", dir); dir = dir "/"
      reason = ""
      if (g == "module" || fl ~ /(^|,)module(,|$)/ || dir ~ /^test\/language\/(module-code|import|export)\//) reason = "JS5: modules"
      for (i = 1; i <= nf && reason == ""; i++) if (fs[i] == "dynamic-import" || fs[i] == "import.meta" || fs[i] == "top-level-await") reason = "JS5: modules (" fs[i] ")"
      if (reason == "" && ($6 != "-" || fl ~ /(^|,)async(,|$)/)) reason = "JS5: async (the async flag)"
      for (i = 1; i <= nf && reason == ""; i++) if (fs[i] == "async-functions" || fs[i] == "async-iteration") reason = "JS5: async (" fs[i] ")"
      if (reason == "" && dir ~ /\/(async-[^\/]*|for-await-of|await)\//) reason = "JS5: async (its directory)"
      for (i = 1; i <= nf && reason == ""; i++) if (fs[i] ~ /^class-.*private/) reason = "JS5: private names (" fs[i] ")"
      for (i = 1; i <= nf && reason == ""; i++) if (fs[i] == "generators") reason = "JS5: generators"
      if (reason == "" && dir ~ /\/(generators|yield)\//) reason = "JS5: generators (its directory)"
      for (i = 1; i <= nf && reason == ""; i++) if (fs[i] ~ js5) reason = "JS5: " fs[i]
      for (i = 1; i <= nf && reason == ""; i++) if (fs[i] ~ js6) reason = "JS6: " fs[i]
      if (ntype == "-") ntype = ""
      if (neg == "-") neg = ""
      if (reason != "") {
        print "test262:" p "\tskip\t" p "\t-\t-\t" neg "\t" ntype "\t" reason
        if (g == "sloppy,strict" || g == "?") print "test262-strict:" p "\tskip\t" p "\t-\t-\t" neg "\t" ntype "\t" reason
        next
      }
      if (g == "sloppy,strict" || g == "?") { print "test262:" p "\trun\t" p "\tsloppy\t?\t" neg "\t" ntype "\t"
                                               print "test262-strict:" p "\trun\t" p "\tstrict\t?\t" neg "\t" ntype "\t" }
      else if (g == "strict") print "test262:" p "\trun\t" p "\tstrict\t?\t" neg "\t" ntype "\t"
      else if (g == "raw") print "test262:" p "\trun\t" p "\traw\t?\t" neg "\t" ntype "\t"
      else print "test262:" p "\trun\t" p "\tsloppy\t?\t" neg "\t" ntype "\t"
    }' "$list" | LC_ALL=C sort > "$work/plan0.tsv"
  # QuickJS's three tests (§11.7.2), read in place at the C crop's pin in Go's module cache: one run each, judged by their
  # own asserts (mode quickjs: no harness, sloppy; the outcome names the top-level call the exception left through)
  local qjs f
  qjs=$(jscorp_quickjs_root)
  for f in $jsi_check_quickjs; do
    [ -f "$qjs/tests/$f" ] || { echo "jsi check: no $qjs/tests/$f (QuickJS at the C crop's pin: GOMODCACHE)" >&2; return 1; }
    printf 'quickjs:tests/%s\trun\t%s/tests/%s\tquickjs\t-\t\t\t\n' "$f" "$qjs" "$f"
  done >> "$work/plan0.tsv"
  # the includes, from each run file's front matter (`includes: [a.js, b.js]` or a `- a.js` list; a file with CR line ends,
  # one of test262's, read by its lines too)
  awk -F'\t' '$2 == "run" && $4 != "quickjs" { print $3 }' "$work/plan0.tsv" | LC_ALL=C sort -u | sed "s|^|$t262/|" |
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
  [ -z "$only$essential" ] || [ $record = 0 ] || { echo "jsi check: --only and --essential do not record" >&2; return 2; }
  [ -z "$only" ] || [ -z "$essential" ] || { echo "jsi check: --only or --essential, not both" >&2; return 2; }
  t0=$(date -u +%s)
  jsi_build; exe=$(jsi_exe)
  t262=$(jscorp_root test262)
  rm -rf "$work"; mkdir -p "$work/s"
  jsi_check_plan "$t262" > "$work/plan.tsv"
  if [ -n "$only" ]; then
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
  # the runs: test262's in JOBS shards (the controls' subjects are among them), jsi's own cases apart
  awk -F'\t' -v R="$t262" '$2 == "run" { print $1 "\t" $4 "\t" ($3 ~ /^\// ? $3 : R "/" $3) "\t" $5 }' "$work/plan.tsv" |
    awk -v j="$jobs" -v w="$work/s" '{ print > (w "/" (NR % j) ".tsv") }'
  # each shard under a CPU limit (JSI_CHECK_SHARD_CPU seconds, default 1200: a shard of the whole scope spends about 3 s, each run
  # being under jsi's step limit), a loop or a crash costing its shard's rest; then the quiet retry: every run of a shard that
  # has no line, alone, under a CPU limit of JSI_CHECK_RUN_CPU (default 60; wall cap four times it), a run that fails alone its
  # row's outcome
  for ((i = 0; i < jobs; i++)); do
    [ -s "$work/s/$i.tsv" ] || continue
    ( ulimit -v 4194304; ulimit -t "${JSI_CHECK_SHARD_CPU:-1200}"
      command time -v "$exe" run-batch --harness "$t262/harness" "$work/s/$i.tsv" > "$work/s/$i.out" 2> "$work/s/$i.time" ) &
    pids+=($!)
  done
  # (a shard's status is not enough: time -v exits 0 for a program the CPU limit killed; the lines tell)
  for i in "${pids[@]}"; do wait "$i" || true; done
  local left=0
  for ((i = 0; i < jobs; i++)); do
    [ -s "$work/s/$i.tsv" ] || continue
    awk -F'\t' 'FILENAME == ARGV[1] { done[$1] = 1; next } !($1 in done)' "$work/s/$i.out" "$work/s/$i.tsv" > "$work/s/$i.left"
    [ -s "$work/s/$i.left" ] && left=1
  done
  if [ $left = 1 ]; then
    local line id st cpu=${JSI_CHECK_RUN_CPU:-60} retried=0
    for ((i = 0; i < jobs; i++)); do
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
  # work, never committed)
  : > "$work/ctl-runs.tsv"
  awk '!/^#/ && NF >= 3 && ($3 == "no-include" || $3 == "strict" || $3 == "shared" || $3 == "assert-changed") { print $1 "\t" $2 "\t" $3 "\t" $4 }' \
    "$root/test/js/controls-eval.txt" 2>/dev/null |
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
      awk -F'\t' -v s="$subj" -v c="$cid" -v m="$mode" -v a="$arg" -v R="$t262" -v OFS='\t' '$1 == s {
          inc = $5
          if (m == "no-include") { n = split(inc, x, ","); inc = ""; for (i = 1; i <= n; i++) if (x[i] != a) inc = inc (inc == "" ? "" : ",") x[i]
                                   if (inc == "") inc = "-"; print c, $4, R "/" $3, inc }
          else if (m == "shared") print c, $4, R "/" $3, inc, R "/" a
          else print c, "strict", R "/" $3, inc }' "$work/plan.tsv"
    done > "$work/ctl-runs.tsv"
  if [ -s "$work/ctl-runs.tsv" ]; then
    (ulimit -v 4194304; "$exe" run-batch --harness "$t262/harness" "$work/ctl-runs.tsv") > "$work/ctl-out.tsv" || rc=1
  else : > "$work/ctl-out.tsv"; fi
  # jsi's own run cases: each file's output (print's lines and the outcome) against its .out
  : > "$work/own.tsv"
  for f in "$root"/test/js/jsi/run/*.js; do
    [ -f "$f" ] || continue
    local name got
    name=$(basename "$f" .js)
    [ -z "$essential" ] || grep -qx "own:$name" "$work/essential.txt" || continue
    got=$( (cd "$root" && ulimit -v 4194304 && "$exe" run "test/js/jsi/run/$name.js") 2>&1 || true)
    if [ "$got" = "$(cat "${f%.js}.out")" ]; then printf 'own:%s\tpass\t\n' "$name"
    else printf 'own:%s\tfail\tgot %s\n' "$name" "$(printf '%s' "$got" | tr '\n\t' '| ' | cut -c1-300)"; fi >> "$work/own.tsv"
  done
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

jsi_check_main() {
  local verb=${1:-}; shift || true
  case $verb in
    run) jsi_build; exec "$(jsi_exe)" run "$@" ;;
    check) jsi_check "$@" ;;
    *) jsi_check_usage ;;
  esac
}
