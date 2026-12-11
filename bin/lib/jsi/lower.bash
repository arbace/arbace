# jsi's IR verbs (doc/js/SPEC.md §11.2, §11.7.5; JS4.2a, queue 663): the js dialect's print and table, and the lower level's
# check. Sourced by bin/jsi with its variables (root, main), which calls jsi_lower_main VERB ARGS... for the verbs lower,
# dialect and lower-check; bin/lib/repr-js/corpora.bash and build.bash sourced here when bin/jsi has not.
#
#   lower [--strict] [--module] FILE      FILE lowered: the unit's print (§11.2.4), or (js/error ...) or (js/lower-error ...)
#   dialect                               the op table as test/js/dialect.edn holds it
#   lower-check [--record] [--jobs N] [--keep] [--work DIR]
#                                         every unit of the lower level (below) lowered by jsi, its print read by
#                                         arbace.js.dialect on stage 0, verified against test/js/dialect.edn and printed again
#                                         equal; `jsi dialect` equal to test/js/dialect.edn; test/js/inventory.edn complete; the
#                                         negative controls of test/js/controls-lower.txt; rt's cases' shape (arbace.js.cases,
#                                         with test/js/controls-cases.txt); the run's census against
#                                         test/js/check-lower.edn (a row not :pass in a class of test/js/divergences-lower.edn
#                                         when that file exists); --record writes the record from a run whose rows all pass or
#                                         are classed
#
# The units (test262 at its pin, bin/repr-js corpus list's test262.tsv): the tests of JS4's directories (§11.7.4: test/language,
# the core built-ins', test/annexB/language and test/annexB/built-ins/{Array,Function,Object,String,escape,unescape}), JS5's and
# JS6's files among them too (they lower: what JS4 does not run is js.pending or lowered and not run), but the out-of-scope
# features' (test/js/features.edn) and the parse negatives (the front end rejects them: no unit), each in every goal it runs in
# (a both-mode file twice, test262:PATH sloppy and test262-strict:PATH strict; a module file as a module); test262's harness
# files sloppy and strict; QuickJS's three tests (§11.7.2). The work (default .tmp/jsi/lower-check): the list, JOBS shards of it
# (default 4) each lowered by one jsi run and verified by one stage-0 process (JOBS/2 at a time, each well under 2 GiB), the rows,
# the summary with lower's time and peak memory. Out of every key: bin/lib/jsi/ is the crop's script library.

jsi_lower_usage() { sed -n '4,16p' "$root/bin/lib/jsi/lower.bash" | sed 's/^# \{0,1\}//' >&2; exit 2; }

# sourced here, at the top level (corpora.bash declares its arrays: inside a function they would be its locals)
declare -F jscorp_root >/dev/null || . "$root/bin/lib/repr-js/corpora.bash"
declare -F jsi_build >/dev/null || . "$root/bin/lib/repr-js/build.bash"
declare -F arbace_tool >/dev/null || . "$root/bin/lib/tools.bash"

# the core built-ins' directories of JS4's record (§11.7.4)
jsi_lower_core="Object Array String Function Number Math Proxy Reflect JSON NativeErrors Symbol Error Boolean AggregateError
ArrayIteratorPrototype ThrowTypeError eval StringIteratorPrototype parseInt decodeURIComponent decodeURI parseFloat encodeURI
encodeURIComponent global isFinite isNaN undefined Infinity NaN"

# jsi_lower_units T262 QJS: the units, ID<TAB>GOAL<TAB>PATH, sorted by ID
jsi_lower_units() {
  local t262=$1 qjs=$2 list=$root/.tmp/repr-js/lists/test262.tsv oos f
  [ -s "$list" ] || "$root/bin/repr-js" corpus list test262 >&2
  oos=$(sed -n '/:out-of-scope/,/:pending/p' "$root/test/js/features.edn" | grep -o '^ *{\{0,1\} *"[^"]*"' | tr -d ' {"' | paste -sd, -)
  { awk -F'\t' -v R="$t262" -v oos="$oos" -v core="$(echo $jsi_lower_core)" '
    BEGIN { n = split(oos, o, ","); for (i = 1; i <= n; i++) OOS[o[i]] = 1
            m = split(core, c, " "); for (i = 1; i <= m; i++) CORE[c[i]] = 1
            split("Array Function Object String escape unescape", b, " "); for (i in b) AB[b[i]] = 1 }
    /^#/ { next }
    { p = $1; k = $2; g = $3; neg = $4; f = $7
      if (k == "harness") { print "test262:" p "\tsloppy\t" R "/" p; print "test262-strict:" p "\tstrict\t" R "/" p; next }
      if (k != "test") next
      split(p, d, "/")
      if (!(d[2] == "language" || d[2] == "built-ins" && (d[3] in CORE) ||
            d[2] == "annexB" && (d[3] == "language" || d[3] == "built-ins" && (d[4] in AB)))) next
      if (neg == "parse") next
      if (f != "-") { n = split(f, fs, ","); for (i = 1; i <= n; i++) if (fs[i] in OOS) next }
      # "?": the file the lister could not read (CR line ends, test262.bad.tsv): no flags, so both goals
      if (g == "sloppy,strict" || g == "?") { print "test262:" p "\tsloppy\t" R "/" p; print "test262-strict:" p "\tstrict\t" R "/" p }
      else if (g == "strict") print "test262:" p "\tstrict\t" R "/" p
      else if (g == "module") print "test262:" p "\tmodule\t" R "/" p
      else print "test262:" p "\tsloppy\t" R "/" p
    }' "$list"
    for f in test_language.js test_closure.js test_loop.js; do printf 'quickjs:tests/%s\tsloppy\t%s/tests/%s\n' "$f" "$qjs" "$f"; done
  } | LC_ALL=C sort
}

jsi_lower_check() {
  local record=0 jobs=4 keep=0 work=$root/.tmp/jsi/lower-check exe t262 qjs i s rc=0 t0 n
  while [ $# -gt 0 ]; do
    case $1 in
      --record) record=1 ;;
      --jobs) jobs=$2; shift ;;
      --keep) keep=1 ;;
      --work) work=$2; shift ;;
      *) jsi_lower_usage ;;
    esac
    shift
  done
  t0=$(date -u +%s)
  jsi_build; exe=$(jsi_exe)
  t262=$(jscorp_root test262); qjs=$(jscorp_quickjs_root)
  [ -f "$qjs/tests/test_language.js" ] || { echo "jsi lower-check: no QuickJS tests at $qjs (GOMODCACHE: modernc.org/ccorpus2 v1.6.0)" >&2; return 1; }
  rm -rf "$work"; mkdir -p "$work/s"
  jsi_lower_units "$t262" "$qjs" > "$work/units.tsv"
  n=$(wc -l < "$work/units.tsv")
  awk -v j="$jobs" -v w="$work/s" '{ print > (w "/" (NR % j) ".tsv") }' "$work/units.tsv"
  # jsi: each shard lowered (its peak memory and time by busybox time)
  for ((i = 0; i < jobs; i++)); do
    [ -s "$work/s/$i.tsv" ] || continue
    ( ulimit -v 4194304; command time -v "$exe" lower --batch "$work/s/$i.tsv" --out "$work/s/$i.out" > "$work/s/$i.res" \
        2> "$work/s/$i.time" ) || { echo "jsi lower-check: jsi failed on shard $i" >&2; cat "$work/s/$i.time" >&2; return 1; }
  done
  # stage 0: each shard's prints verified and printed again, two at a time
  export GOMEMLIMIT=${JSI_LOWER_GOMEMLIMIT:-1500MiB}
  for ((i = 0; i < jobs; i++)); do
    [ -s "$work/s/$i.tsv" ] || continue
    (cd "$root" && ulimit -v 4194304 && arbace_tool -m arbace.js.dialect verify test/js/dialect.edn "$work/s/$i.out" "$work/s/$i.ver") \
      > "$work/s/$i.verlog" 2>&1 &
    if (( i % 2 == 1 )); then wait || rc=1; fi
  done
  wait || rc=1
  [ $rc = 0 ] || { echo "jsi lower-check: a verify run failed" >&2; cat "$work"/s/*.verlog >&2; return 1; }
  # the table and the inventory
  local fails=() dialect_ok=1
  "$exe" dialect > "$work/dialect.edn"
  cmp -s "$work/dialect.edn" "$root/test/js/dialect.edn" || { dialect_ok=0; fails+=("jsi dialect differs from test/js/dialect.edn"); }
  (cd "$root" && ulimit -v 4194304 && arbace_tool -m arbace.js.dialect inventory test/js/dialect.edn test/js/inventory.edn) \
    > "$work/inventory.log" 2>&1 || fails+=("test/js/inventory.edn: $(grep -v complete "$work/inventory.log" | head -3 | tr '\n' ' ')")
  # the controls: their units lowered apart, then judged
  awk '!/^#/ && NF { print $2 }' "$root/test/js/controls-lower.txt" | LC_ALL=C sort -u > "$work/ctl-ids.txt"
  awk -F'\t' 'NR == FNR { want[$1] = 1; next } ($1 in want)' "$work/ctl-ids.txt" "$work/units.tsv" > "$work/ctl.tsv"
  ( ulimit -v 4194304; "$exe" lower --batch "$work/ctl.tsv" --out "$work/ctl.out" > "$work/ctl.res" )
  (cd "$root" && ulimit -v 4194304 && arbace_tool -m arbace.js.dialect controls test/js/dialect.edn test/js/inventory.edn \
     "$work/ctl.out" test/js/controls-lower.txt "$work/controls.tsv") > "$work/controls.log" 2>&1 ||
    fails+=("controls: $(awk -F'\t' '$2 != "ok" { printf "%s %s; ", $1, $3 }' "$work/controls.tsv" 2>/dev/null)$(tail -1 "$work/controls.log")")
  # the cases' shape (arbace.js.cases, JS4.2b): rt's forms against the table, and its controls (test/js/controls-cases.txt)
  (cd "$root" && ulimit -v 4194304 && arbace_tool -m arbace.js.cases check test/js/dialect.edn go/arbace/js/rt) \
    > "$work/cases.log" 2>&1 || fails+=("the cases' shape: $(grep -v 'shape holds' "$work/cases.log" | head -3 | tr '\n' ' ')")
  (cd "$root" && ulimit -v 4194304 && arbace_tool -m arbace.js.cases controls test/js/dialect.edn go/arbace/js/rt \
     test/js/controls-cases.txt "$work/cases-controls.tsv") > "$work/cases-controls.log" 2>&1 ||
    fails+=("the cases' controls: $(awk -F'\t' '$2 != "ok" { printf "%s %s; ", $1, $3 }' "$work/cases-controls.tsv" 2>/dev/null)$(tail -1 "$work/cases-controls.log")")
  # the rows: jsi's outcome, then the verifier's
  cat "$work"/s/*.res | LC_ALL=C sort > "$work/res.tsv"
  cat "$work"/s/*.ver | LC_ALL=C sort > "$work/ver.tsv"
  awk -F'\t' 'NR == FNR { v[$1] = $2; r[$1] = $3; next }
    { id = $1
      if ($2 == "ok") { if (!(id in v)) print id "\tfail\tno verdict of the verifier"
                        else if (v[id] == "ok") print id "\tpass\t"; else print id "\tfail\t" r[id] }
      else if ($2 == "error") print id "\tfail\tthe front end rejects it: " $5
      else print id "\tfail\t" $5 }' "$work/ver.tsv" "$work/res.tsv" > "$work/rows.tsv"
  [ "$(wc -l < "$work/rows.tsv")" = "$n" ] || fails+=("$(wc -l < "$work/rows.tsv") rows for $n units")
  # the classes (none expected: every unit must pass)
  local unclassed
  unclassed=$(awk -F'\t' '$2 != "pass"' "$work/rows.tsv" | jsi_lower_classify "$root/test/js/divergences-lower.edn" | awk -F'\t' '$4 == ""' | wc -l)
  [ "$unclassed" = 0 ] || fails+=("$unclassed rows neither pass nor in a class")
  jsi_lower_record_text "$work/rows.tsv" > "$work/check-lower.edn"
  if [ $record = 1 ]; then
    if [ ${#fails[@]} = 0 ]; then cp "$work/check-lower.edn" "$root/test/js/check-lower.edn"
    else echo "jsi lower-check: not recorded (the run does not hold)" >&2; fi
  elif [ -f "$root/test/js/check-lower.edn" ]; then
    cmp -s "$work/check-lower.edn" "$root/test/js/check-lower.edn" ||
      fails+=("the census differs from test/js/check-lower.edn ($(diff "$root/test/js/check-lower.edn" "$work/check-lower.edn" | grep -c '^[<>]') lines; the run's rows: $work/rows.tsv)")
  else fails+=("no test/js/check-lower.edn (--record)"); fi
  # the summary: rows by result, lower's time (the units' sum) and peak memory (the largest shard's jsi)
  local ns peak bytes
  ns=$(cat "$work"/s/*.res | awk -F'\t' '{ s += $3 } END { printf "%.1f", s / 1e9 }')
  bytes=$(cat "$work"/s/*.res | awk -F'\t' '{ s += $4 } END { print s }')
  peak=$(grep -h 'Maximum resident' "$work"/s/*.time | awk '{ if ($NF > m) m = $NF } END { print m }')
  { echo "units $n"
    awk -F'\t' '{ c[$2]++ } END { for (k in c) print k, c[k] }' "$work/rows.tsv" | LC_ALL=C sort
    echo "lower's time ${ns} s (the units' sum: parse and lower), prints ${bytes} bytes, jsi's peak RSS ${peak} KiB (a shard)"
    echo "the table $( [ $dialect_ok = 1 ] && echo equal || echo DIFFERS ), $(tail -1 "$work/inventory.log"), $(tail -1 "$work/controls.log")"
    echo "$(tail -1 "$work/cases.log"), $(tail -1 "$work/cases-controls.log")"
    echo "wall $(( $(date -u +%s) - t0 )) s"
  } > "$work/summary.txt"
  cat "$work/summary.txt"
  [ $keep = 1 ] || rm -f "$work"/s/*.out
  if [ ${#fails[@]} -gt 0 ]; then printf 'jsi lower-check: FAIL: %s\n' "${fails[@]}" >&2; return 1; fi
  echo "jsi lower-check: ok"
}

# jsi_lower_classify DIVERGENCES: rows ID<TAB>RESULT<TAB>REASON on stdin, each with the class whose :match its reason matches
# (a fourth column, empty when none); the classes goi's format, {:id ... :match "REGEX"} a line each
jsi_lower_classify() {
  local classes=$1
  if [ ! -f "$classes" ]; then awk -F'\t' '{ print $0 "\t\t" }'; return; fi
  awk -F'\t' 'NR == FNR { if (match($0, /:id :[^ ]+/)) { id = substr($0, RSTART + 5, RLENGTH - 5) }
                          if (match($0, /:match "[^"]*"/)) { m[id] = substr($0, RSTART + 8, RLENGTH - 9) }; next }
    { c = ""; for (k in m) if ($3 ~ m[k]) { c = k; break }; print $1 "\t" $2 "\t" $3 "\t" c }' "$classes" -
}

# jsi_lower_record_text ROWS: the record's text, a census (queue 663, after JS4.2a: one row a unit was 5.5 MB, every row :pass):
# the units and their results, the digest of every unit's verdict (sha256 of the rows' ID<TAB>RESULT lines, sorted by ID: any unit
# added, gone or changed moves it), the units and passes by directory (the ID's kind and its path's first three parts:
# test262:test/language/expressions; where a moved digest lands), and every row not :pass as [ID RESULT REASON]. The run's rows
# are in the work directory (rows.tsv).
jsi_lower_record_text() {
  local rows=$1
  cat <<EOF
;; The lower level's record (doc/js/SPEC.md §11.7.5; JS4.2a): each unit lowered by jsi, its print read by arbace.js.dialect on
;; stage 0, verified against test/js/dialect.edn and printed again equal byte for byte (bin/jsi lower-check --record). A census:
;; :units and :results, :digest the sha256 of every unit's "ID<TAB>RESULT" line sorted by ID (ID test262:PATH, a sloppy run or a
;; flagged file's only run, a module file's as a module; test262-strict:PATH, a both-mode file's strict run; quickjs:tests/FILE;
;; the harness test262:harness/FILE), :dirs [DIR UNITS PASSES] by the ID's kind and its path's first three parts, :non-pass
;; every row not :pass as [ID RESULT REASON]. The run's rows in its work directory (rows.tsv). Read by bin/jsi's judgment.
;; (verdict own)
;; (directories test/language test/built-ins/{$(echo $jsi_lower_core | tr ' ' ',')} test/annexB/language test/annexB/built-ins/{Array,Function,Object,String,escape,unescape} harness quickjs/tests)
;; Read with the Clojure reader.
EOF
  printf '{:units %d\n :results {%s}\n :digest "%s"\n :dirs [\n' "$(wc -l < "$rows")" \
    "$(awk -F'\t' '{ c[$2]++ } END { for (k in c) print ":" k " " c[k] }' "$rows" | LC_ALL=C sort | paste -sd' ')" \
    "$(cut -f1,2 "$rows" | LC_ALL=C sort | sha256sum | cut -d' ' -f1)"
  awk -F'\t' '{ id = $1; p = index(id, ":"); n = split(substr(id, p + 1), a, "/"); k = substr(id, 1, p)
                m = (n - 1 < 3) ? n - 1 : 3; for (i = 1; i <= m; i++) k = k (i > 1 ? "/" : "") a[i]
                u[k]++; if ($2 == "pass") s[k]++ }
              END { for (k in u) printf "  [\"%s\" %d %d]\n", k, u[k], s[k] + 0 }' "$rows" | LC_ALL=C sort
  printf ' ]\n :non-pass [\n'
  awk -F'\t' '$2 != "pass" { r = $3; gsub(/\\/, "\\\\", r); gsub(/"/, "\\\"", r); printf "  [\"%s\" :%s \"%s\"]\n", $1, $2, r }' "$rows"
  printf ' ]}\n'
}

jsi_lower_main() {
  local verb=${1:-}; shift || true
  case $verb in
    lower) jsi_build; exec "$(jsi_exe)" lower "$@" ;;
    dialect) [ $# = 0 ] || jsi_lower_usage; jsi_build; exec "$(jsi_exe)" dialect ;;
    lower-check) jsi_lower_check "$@" ;;
    *) jsi_lower_usage ;;
  esac
}
