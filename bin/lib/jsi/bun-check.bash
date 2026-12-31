# bin/jsi bun check (doc/js/SPEC.md §17.2's JS11.1, §17.3; queue 663): Bun's own tests at eval. JSS71 (a)'s selection of Bun's
# test files (test/js/corpora.edn's :bun, :select :eval), read in place from the corpora's store at the pin, each file run in a
# fresh process of the Bun driver in its sandbox as `bun test FILE` (bin/lib/jsi/bun.bash's build), its tests judged by their own
# expect calls through bun:test's report (Arbace's own bun:test, js/bun/test.ts), by arbace.js.check bun (arbace/js/buncheck.ae).
# Bun's own runner's rules (scripts/runner.node.ts at the pin, read for them alone): test/expectations.txt's entries that apply to
# a Linux release build take their files out of the run (their rows skip, the line the reason). Sourced by bin/jsi after bun.bash,
# with its root and the verb's arguments.
#
#   bun check [--record] [--only LIST] [--jobs N] [--work DIR] [--judge]
#       every file of the selection (--only LIST: the files LIST names, a path under test/ a line, held to their rows alone), at most
#       JOBS at a time (default 4), each under `ulimit -v` 4 GiB and the driver's caps --wall 120 --cpu 120 (test/js/bun-caps.tsv's
#       files their own; a wall 10 s more around it), GOMAXPROCS=1; the rows against test/js/check-bun.edn (--record: written from
#       a whole run whose every row
#       passes or is in a class of test/js/divergences-bun.edn and whose controls hold), the controls test/js/controls-bun.txt's
#       corpus-* lines; --judge: the judgment alone, over the work directory's last run (no file run again but the controls')
#
# A run's files: WORK/files.tsv (PATH under test/, then run or the expectations.txt line that takes it out), WORK/runs/ID/{report,
# out,err,status,time} (ID the path with / as _; time: wall seconds and peak RSS in KiB), WORK/controls/CID/... the controls',
# WORK/rows.tsv and WORK/summary.edn the judge's. Re-recording after a slice lands is one command: bin/jsi bun check --record.

. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout

bunc_work=$root/.tmp/jsi/bun-check

# JSS71 (a): the in-process directories (doc/js/SPEC.md §17.7), under test/
bunc_dirs="js/bun/test js/bun/sqlite js/bun/io js/bun/glob js/bun/cookie js/bun/http js/bun/util js/bun/toml js/bun/resolve
  js/web/fetch js/web/url js/web/encoding js/web/timers js/web/streams js/web/request js/web/abort js/web/crypto js/web/console js/web/util
  js/node/path js/node/url js/node/util js/node/events js/node/assert js/node/fs js/node/string_decoder js/node/timers js/node/stream
  js/node/os js/node/zlib js/node/crypto
  js/deno"

# the modifiers Bun's runner gives this platform (runner.node.ts's getTestModifiers and STABLE for a release's revision): the
# OS, the architecture, the two together, the ABI musl (process.report's: no glibc), and STABLE (1.4.5 is a release)
bunc_modifiers() {
  local a; case $(uname -m) in x86_64) a=X64 ;; aarch64|arm64) a=AARCH64 ;; *) a=$(uname -m | tr a-z A-Z) ;; esac
  echo "LINUX $a LINUX-$a MUSL LINUX-MUSL LINUX-$a-MUSL STABLE"
}

usage_bunc() { sed -n '9,16p' "$root/bin/lib/jsi/bun-check.bash" | sed 's/^# \{0,1\}//' >&2; exit 2; }

# bunc_tree: Bun's tree at the pin, verified (bin/repr-js corpus check bun)
bunc_tree() { jscorp_root bun; }

# bunc_list TREE: the selection, paths under test/, sorted (C locale)
bunc_list() {
  local d
  (cd "$1/test" && for d in $bunc_dirs; do
     find "$d" -name node_modules -prune -o -type f \( -name '*.test.ts' -o -name '*.test.js' -o -name '*.test.mjs' \
       -o -name '*.test.cjs' -o -name '*.test.mts' \) -print
   done) | LC_ALL=C sort
}

# bunc_expectations TREE MODIFIERS: expectations.txt's entries as Bun's runner reads them (getTestExpectations: `[MODIFIER...]
# PATH [EXPECTATION...] # comment`), those that apply here (no modifier, or one of MODIFIERS), as PATH<TAB>LINE, PATH with its
# first test/ removed (getRelevantTests: a file whose path under test/ holds PATH is taken out of the run)
bunc_expectations() {
  awk -v mods=" $2 " '
    { c = $0; sub(/^[ \t]+/, "", c); sub(/[ \t]+$/, "", c) }
    c == "" || c ~ /^#/ { next }
    { line = c; i = index(c, "#"); if (i) c = substr(c, 1, i - 1); sub(/[ \t]+$/, "", c)
      m = ""; if (match(c, /^\[[^]]*\]/)) { m = substr(c, 2, RLENGTH - 2); c = substr(c, RLENGTH + 1); sub(/^[ \t]+/, "", c) }
      if (match(c, /\[[^]]*\]$/)) { c = substr(c, 1, RSTART - 1); sub(/[ \t]+$/, "", c) }
      if (c == "") next
      ok = (m ~ /^[ \t]*$/); n = split(m, ms, /[ \t]+/)
      for (k = 1; k <= n; k++) if (ms[k] != "" && index(mods, " " ms[k] " ")) ok = 1
      if (ok) { sub(/test\//, "", c); gsub(/\t/, " ", line); print c "\t" line } }' "$1/test/expectations.txt"
}

# bunc_plan WORK TREE [ONLY]: WORK/files.tsv, PATH<TAB>run, or PATH<TAB>expectations: LINE
bunc_plan() {
  local work=$1 tree=$2 only=${3:-}
  bunc_expectations "$tree" "$(bunc_modifiers)" > "$work/expectations.tsv"
  # a name that is no test file of the tree fails by name (judges-named-1223), before the pipeline, whose subshell could not
  if [ -n "$only" ]; then
    . "$root/bin/lib/core/named.bash" || return 1
    named_unjudged "jsi bun check" "$only" <(bunc_list "$tree") || return 1
  fi
  if [ -n "$only" ]; then
    named_list "$only" | LC_ALL=C sort -u
  else bunc_list "$tree"; fi |
    awk -F'\t' 'NR == FNR { e[$1] = $2; next }
      { r = "run"; for (p in e) if (index($0, p)) { r = "expectations: " e[p]; break }; print $0 "\t" r }' "$work/expectations.tsv" - \
    > "$work/files.tsv"
}

# the per-file caps: test/js/bun-caps.tsv (PATH, SECONDS, what it measured alone), read by bunc_one in the runs' subshells
BUNC_CAPS=$root/test/js/bun-caps.tsv; export BUNC_CAPS
# Go's soft memory limit for every run (and its children's: spawn.go hands it on): a collection before the heap reaches the 4 GiB of
# address space the run has, where GOGC alone lets a live 1.5 GB grow to 3 (fs.test.ts's recursive readdirs, JS11.4)
BUNC_GOMEMLIMIT=2560MiB; export BUNC_GOMEMLIMIT

# bunc_one OUT PATH [OPTION...]: one test file (PATH under test/) run as `bun test` by the driver, from Bun's tree mounted read-only
# at $BUN_TREE_AT (bun.bash's /work/bun: the working directory, as Bun's runner runs from the repository's root), /tmp and the home, /home/bun (os.homedir()'s, JS10.14), fresh read-write directories; OUT/{report,
# out,err,status,time,cap}; OPTION...: driver options more (a control's). The wall and CPU caps are 120 s, or PATH's line of
# test/js/bun-caps.tsv (OUT/cap the one used), the outer timeout 10 s more. process.env holds what --env declares: BUNC_ENV's
# NAME=VALUE words, by default FORCE_COLOR=1, the variable of the environment Bun's runner gives a test file (scripts/
# runner.node.ts's spawnBun, with spawnBunTest's GITHUB_ACTIONS) that its tests' expectations depend on (snapshot's error
# snapshots: C2's finding, 2026-12-13); BUNC_ENV= none. The rest of that environment is not given: its feature flags would
# take tests out of their own skips. The tests that run at once share the time they compute (--limits shared: each comes to its own
# verdict, one past the limit Bun's accounting gives it reported so, buncheck.ae's past-limit?)
bunc_one() {
  local o=$1 p=$2 st=0 c e envs=(); shift 2
  for e in ${BUNC_ENV-FORCE_COLOR=1}; do envs+=(--env "$e"); done
  rm -rf "$o"; mkdir -p "$o"
  c=$(awk -F'\t' -v p="$p" '!/^#/ && $1 == p { c = $2 } END { print (c ? c : 120) }' "${BUNC_CAPS:-/dev/null}")
  echo "$c" > "$o/cap"
  ( ulimit -v 4194304; cd "$o" && GOMAXPROCS=1 GOMEMLIMIT="$BUNC_GOMEMLIMIT" exec /usr/bin/time -f '%e %M' -o "$o/time" timeout -k 5 $((c + 10)) "$BUNC_EXE" test \
      --mount "$BUN_TREE_AT=$BUNC_TREE:ro" --mount /tmp=:tmp --mount /home/bun=:tmp --cwd "$BUN_TREE_AT" --wall "$c" --cpu "$c" --child-wall 60 --child-cpu 60 --limits shared "${envs[@]}" "$@" \
      --report "$o/report" "test/$p" ) > "$o/out" 2> "$o/err" < /dev/null || st=$?
  echo "$st" > "$o/status"
  [ -f "$o/report" ] || : > "$o/report"
  # the streams kept to their first 64 KiB (a failing file's children can print a great deal)
  local f; for f in out err; do [ "$(stat -c %s "$o/$f")" -le 65536 ] || { head -c 65536 "$o/$f" > "$o/$f.cut"; mv "$o/$f.cut" "$o/$f"; }; done
}

bunc_id() { echo "$1" | tr '/' '_'; }

# bunc_caps_check WORK: the caps' control: every file run at its own cap (a listed file at its line's, every other at 120 s), so
# the list widens its own files alone; a run at another cap, or none recorded, fails the check
bunc_caps_check() {
  local work=$1
  awk -F'\t' 'FNR == NR { if (!/^#/ && NF >= 2) cap[$1] = $2; next }
    $2 == "run" { id = $1; gsub("/", "_", id); f = w "/runs/" id "/cap"; c = "none"; if ((getline c < f) <= 0) c = "none"; close(f)
      want = ($1 in cap) ? cap[$1] : 120
      if (c != want) { print "jsi bun check: BROKEN cap: " $1 " ran at " c ", its cap is " want; bad = 1 }
      if ($1 in cap) listed++; else dflt++ }
    END { printf "jsi bun check: caps: %d files at 120 s, %d at their listed caps (test/js/bun-caps.tsv)\n", dflt, listed; exit bad }' \
    "$BUNC_CAPS" w="$work" "$work/files.tsv"
}

# bunc_early WORK: the files whose run ended before its end, at its cap (status 124, or 137 killed) or in a crash of the driver (Go's
# "fatal error" or panic), into WORK/early.tsv (PATH, STATUS, WHY, the rows reached) and named: the rows they had not reached are in no
# row, only fewer (JS11.4: fs.test.ts's 185 of 637 gone with an "out of memory", zstd.test.ts's 44 never recorded past its cap)
bunc_early() {
  local work=$1 p d s why n=0
  : > "$work/early.tsv"
  while read -r p; do
    d=$work/runs/$(bunc_id "$p"); s=$(cat "$d/status" 2>/dev/null || echo none); why=
    case $s in
      0|1) continue ;;
      124|137) why="its cap, $(cat "$d/cap") s" ;;
      *) why=$(grep -a -m1 -oE '^(fatal error|panic): .{1,80}' "$d/err" || true) ;;
    esac
    printf '%s\t%s\t%s\t%s\n' "$p" "$s" "${why:-exit status $s}" "$(grep -c . "$d/report" || true)" >> "$work/early.tsv"
  done < <(awk -F'\t' '$2 == "run" { print $1 }' "$work/files.tsv")
  n=$(grep -c . "$work/early.tsv" || true)
  echo "jsi bun check: $n files ended early, the rows they did not reach in no count"
  awk -F'\t' '{ printf "jsi bun check: ended early: %s: %s; %d rows reached\n", $1, $3, $4 }' "$work/early.tsv"
}

# bunc_longest: lines OUT<TAB>PATH[<TAB>...] with the files of the longest caps first (test/js/bun-caps.tsv, else 120 s; ties as
# they came), so that a file of many minutes (fetch.test.ts) starts with the run and not at its end, its wall the run's tail
bunc_longest() {
  awk -F'\t' 'NR == FNR { if ($0 !~ /^#/ && NF > 1) c[$1] = $2; next } { print (($2 in c) ? c[$2] : 120) "\t" $0 }' "$BUNC_CAPS" - |
    LC_ALL=C sort -s -t$'\t' -k1,1nr | cut -f2-
}

# bunc_run WORK JOBS: every planned file run, JOBS at a time
bunc_run() {
  local work=$1 jobs=$2
  mkdir -p "$work/runs"
  export BUNC_EXE BUNC_TREE
  export -f bunc_one
  awk -F'\t' '$2 == "run" { p = $1; id = p; gsub("/", "_", id); print w "/runs/" id "\t" p }' w="$work" "$work/files.tsv" |
    bunc_longest |
    xargs -d '\n' -P "$jobs" -n 1 bash -c 'IFS=$'"'"'\t'"'"' read -r o p <<< "$1"; bunc_one "$o" "$p"' bunc-one
}

# the controls (test/js/controls-bun.txt's lines whose ID starts _control/corpus- or _check/corpus-; doc/js/SPEC.md §17.3's
# families): ID SUBJECT MODE [ARG...], SUBJECT a path under test/ of the selection. Each is run (or judged) beside the subject's
# own run and judged by the judge (arbace.js.check bun): a _control/ must make the subject's rows differ from its own run's, a
# _check/ must not. Modes:
#   replace FILE FROM TO     the subject run with FILE (a path under test/) replaced by a copy whose first FROM is TO (%20 a
#                            space), the copy's directory mounted over the tree's (one expect inverted; a snapshot one byte off)
#   options OPTION...        the subject run with driver options more (--platform darwin: a skipIf forced the other way)
#   other-report OTHER       the subject's rows made from OTHER's report (judged only: a file's report judged by another file's)
#   expectations-ignored     the subject, an expectations.txt file, run as Bun's runner would run it without the list: it must
#                            fail (as Bun says it does)
#   expectations-honoured    the subject, an expectations.txt file, taken out by the plan's reading of the list (judged only;
#                            the _check/ twin of expectations-ignored)
#   self                     the subject run again as it is
bunc_controls() {
  local work=$1 cid subj mode a b c o cp d f
  mkdir -p "$work/controls"; : > "$work/controls.tsv"
  while read -r cid subj mode a b c; do
    case $cid in _control/corpus-*|_check/corpus-*) ;; *) continue ;; esac
    o=$work/controls/$(bunc_id "$cid")
    case $mode in
      replace)
        d=$(dirname "$a"); cp=$work/copies/$(bunc_id "$cid"); rm -rf "$cp"; mkdir -p "$cp"
        cp -r "$BUNC_TREE/test/$d/." "$cp/" 2>/dev/null
        f=$cp/${a#"$d"/}
        [ -f "$f" ] && F=${b//%20/ } T=${c//%20/ } perl -0pi -e 's/\Q$ENV{F}\E/$ENV{T}/ or die "no match\n"' "$f" \
          || { printf '%s\t%s\t%s\tBROKEN: %s not found in %s\n' "$cid" "$subj" "$mode" "$b" "$a" >> "$work/controls.tsv"; continue; }
        bunc_one "$o" "$subj" --mount "$BUN_TREE_AT/test/$d=$cp:ro"
        printf '%s\t%s\t%s\t%s\n' "$cid" "$subj" "$mode" "$o" >> "$work/controls.tsv" ;;
      options)
        bunc_one "$o" "$subj" $a $b $c
        printf '%s\t%s\t%s\t%s\n' "$cid" "$subj" "$mode" "$o" >> "$work/controls.tsv" ;;
      other-report)
        printf '%s\t%s\t%s\t%s\n' "$cid" "$subj" "$mode" "$work/runs/$(bunc_id "$a")" >> "$work/controls.tsv" ;;
      expectations-ignored)
        # Bun's runner runs a test file by `bun test`, any other file by `bun FILE` (spawnBunTest's isReallyTest)
        case $subj in
          *.test.*|*_test.*|*.spec.*|*_spec.*) bunc_one "$o" "$subj" ;;
          *) mkdir -p "$o"; ( ulimit -v 4194304; cd "$o" && GOMAXPROCS=1 GOMEMLIMIT="$BUNC_GOMEMLIMIT" exec timeout -k 5 130 "$BUNC_EXE" run \
               --mount "$BUN_TREE_AT=$BUNC_TREE:ro" --mount /tmp=:tmp --cwd "$BUN_TREE_AT" --wall 120 --cpu 120 $(for e in ${BUNC_ENV-FORCE_COLOR=1}; do printf -- '--env %s ' "$e"; done) "test/$subj" ) \
               > "$o/out" 2> "$o/err" < /dev/null && echo 0 > "$o/status" || echo $? > "$o/status"; : > "$o/report" ;;
        esac
        printf '%s\t%s\t%s\t%s\n' "$cid" "$subj" "$mode" "$o" >> "$work/controls.tsv" ;;
      expectations-honoured)
        # judged only: the subject is one expectations.txt takes out here (WORK/expectations.tsv)
        printf '%s\t%s\t%s\t%s\n' "$cid" "$subj" "$mode" "-" >> "$work/controls.tsv" ;;
      self)
        bunc_one "$o" "$subj"
        printf '%s\t%s\t%s\t%s\n' "$cid" "$subj" "$mode" "$o" >> "$work/controls.tsv" ;;
      *) printf '%s\t%s\t%s\tBROKEN: unknown mode\n' "$cid" "$subj" "$mode" >> "$work/controls.tsv" ;;
    esac
  done < "$root/test/js/controls-bun.txt"
  # none listed fails in the judge, as a broken control
  controls_listed "jsi bun check" <(grep '^_control/corpus-' "$root/test/js/controls-bun.txt") ||
    printf '_control/corpus-none\t-\t-\tBROKEN: test/js/controls-bun.txt lists no control of the corpus\n' >> "$work/controls.tsv"
}

bun_corpus_main() {
  local record=check work=$bunc_work jobs=4 only= judge_only= t0
  while [ $# -gt 0 ]; do
    case $1 in
      --record) record=record ;;
      --only) only=$(realpath "$2"); shift ;;
      --jobs) jobs=$2; shift ;;
      --work) work=$(realpath -m "$2"); shift ;;
      --judge) judge_only=1 ;;
      -h|--help) usage_bunc ;;
      *) echo "jsi bun check: unknown argument $1" >&2; usage_bunc ;;
    esac
    shift
  done
  [ -z "$only" ] || [ "$record" = check ] || { echo "jsi bun check: --record records a whole run: no --only" >&2; exit 2; }
  BUNC_TREE=$(bunc_tree); bun_build; BUNC_EXE=$(bun_exe)
  t0=$(date -u +%s)
  if [ -z "$judge_only" ]; then
    jsi_work_clear "$work" || exit 2
    bunc_plan "$work" "$BUNC_TREE" "$only" || exit 1
    echo "jsi bun check: $(grep -c . "$work/files.tsv") files planned, $(grep -vc $'\trun$' "$work/files.tsv") taken out by expectations.txt; $jobs at a time"
    bunc_run "$work" "$jobs"
    bunc_caps_check "$work" || exit 1
    bunc_early "$work"
  else
    [ -f "$work/files.tsv" ] || { echo "jsi bun check: no run in $work to judge" >&2; exit 2; }
  fi
  bunc_controls "$work"
  echo "jsi bun check: runs and controls done in $(( $(date -u +%s) - t0 )) s ($work)"
  cd "$root"
  arbace_tool -m arbace.js.check bun "$work" "$BUNC_TREE" test/js/check-bun.edn test/js/divergences-bun.edn "$record" "${only:+only}"
}
