# bin/repr-js corpus ...: JS0's verbs (doc/js/JS-SURVEY.md §8; test/js/corpora.edn), sourced by bin/repr-js with its variables
# (root, main) and the verb's arguments. Not run on its own.
. "$root/bin/lib/repr-js/corpora.bash"

corpus_usage() {
  cat >&2 <<'USAGE'
bin/repr-js corpus list [ID]    the corpus's files as a TSV, .tmp/repr-js/lists/ID.tsv (sorted by path, C locale; a first line
                                starting #), with a summary of counts on stdout. IDs: test262, typescript-cases,
                                typescript-baselines (JSS33 (a): the parser's expected diagnostics), typescript-go,
                                quickjs, arbace-own (default: every one that is there). test262's rows: path, kind (test,
                                fixture, harness), goals (sloppy,strict by default; strict: onlyStrict; sloppy: noStrict;
                                module; raw), negative phase and type, async, features, flags; a file whose front matter could
                                not be parsed is listed with goals ? and named in ID.bad.tsv, with its reason. The others:
                                path and kind; arbace-own's own cases (test/js/own/*.js, kind case) goals ?, their test262
                                front matter read by the check's plan.
bin/repr-js corpus check [ID]   the pins verified: a fetched tree's commit and tree id and its tracked files, and the stamp
                                STORE/NAME/COMMIT.verified written; QuickJS's module and files' digest; Arbace's own files'
                                digests (default: all six)
bin/repr-js corpus fetch [ID]   test262, typescript-cases, typescript-baselines or typescript-go fetched shallow (sparse where pinned) into
                                $ARBACE_JS_CORPORA (default MAIN/.tmp/js-corpora)/NAME/COMMIT, checked, stamped; nothing when
                                verified already (default: the four); needs the network. --from SRC: another source (a path)
bin/repr-js corpus test         the fetch and check on a fabricated repository and negative controls; no network
Environment: ARBACE_JS_CORPORA (the store), GOMODCACHE (else TamaGo's go env, for QuickJS), ARBACE_GOROOT.
USAGE
  exit 2
}

# ID -> store name
corpus_store_name() {
  case $1 in
    test262) echo test262 ;; typescript-cases) echo typescript ;; typescript-baselines) echo typescript-baselines ;;
    typescript-go) echo typescript-go ;;
    *) return 1 ;;
  esac
}
corpus_ids="test262 typescript-cases typescript-baselines typescript-go quickjs arbace-own"
corpus_lists=$root/.tmp/repr-js/lists

corpus_valid() { case " $corpus_ids " in *" $1 "*) return 0 ;; *) echo "repr-js corpus: unknown corpus $1 (one of: $corpus_ids)" >&2; return 1 ;; esac; }

# corpus_kind_of_path ...: a TSV `path kind` from paths on stdin, kind by the name's shape
corpus_kinds_awk='
function kind(p,   b) {
  b = p; sub(/^.*\//, "", b)
  if (p ~ /^tests\/assert\.js$/) return "helper"
  if (b ~ /^fixture_/ || b == "test_worker_module.js") return "fixture"
  if (b == "microbench.js") return "bench"
  if (p ~ /^examples\//) return "example"
  if (b == "repl.js") return "repl"
  if (b ~ /^test_.*\.js$/) return "test"
  if (b ~ /\.d\.ts$/) return "d.ts"
  if (b ~ /\.d\.[mc]ts$/) return "d.mts"
  if (b ~ /\.tsx$/) return "tsx"
  if (b ~ /\.[mc]?ts$/) return "ts"
  if (b ~ /\.jsx$/) return "jsx"
  if (b ~ /\.[mc]?js$/) return "js"
  if (b ~ /\.json$/) return "json"
  if (b ~ /\.go$/) return (b ~ /_test\.go$/ ? "go-test" : "go")
  if (b ~ /\.md$/) return "md"
  return "other"
}
{ print $0 "\t" kind($0) }'

corpus_summary_kinds() { # TSV: counts by column 2, then the total
  awk -F'\t' '!/^#/ { k[$2]++; n++ } END { for (x in k) printf "  %-10s %d\n", x, k[x]; printf "  %-10s %d\n", "total", n }' "$1" | LC_ALL=C sort
}

corpus_list_test262() {
  local d=$1 out=$corpus_lists/test262.tsv bad=$corpus_lists/test262.bad.tsv
  mkdir -p "$corpus_lists"; rm -f "$bad"; : > "$bad"
  { printf '# path\tkind\tgoals\tneg-phase\tneg-type\tasync\tfeatures\tflags\n'
    (cd "$d" && find test harness -name '*.js' -print0 | xargs -0 awk -v bad="$bad" -f "$root/bin/lib/repr-js/test262-list.awk") | LC_ALL=C sort
  } > "$out.new" && mv "$out.new" "$out"
  LC_ALL=C sort -o "$bad" "$bad"
  echo "test262 at ${JSC_COMMIT[test262]}: $out"
  # the summary, its sections' rows sorted (awk's for-in order is not defined)
  awk -F'\t' '
    /^#/ { next }
    { n++; kind[$2]++
      if ($3 == "?") unparsed++
      else if ($2 == "test") { goal[$3]++; if ($4 != "-") neg[$4 " " $5]++; else nonneg++; if ($6 == "async") as++ } }
    END {
      print "0\tfiles\t" n
      for (k in kind) print "1\t" k "\t" kind[k]
      for (g in goal) print "2\t" g "\t" goal[g]
      print "2\t(metadata not parsed)\t" unparsed + 0
      for (g in neg) print "3\t" g "\t" neg[g]
      print "3\t(not negative)\t" nonneg + 0
      print "4\tasync\t" as + 0
    }' "$out" | LC_ALL=C sort -t$'\t' -k1,1n -k2,2 | awk -F'\t' '
      $1 == 0 { print "files: " $3; next }
      $1 != sec { sec = $1; print (sec == 1 ? "by kind:" : sec == 2 ? "tests by goal (sloppy,strict: run in both modes; module and raw once):" : sec == 3 ? "tests by negative phase and type:" : "async tests:") }
      { printf "  %-30s %d\n", $2, $3 }'
  local nbad; nbad=$(wc -l < "$bad")
  echo "metadata not parsed: $nbad file(s)$([ "$nbad" -gt 0 ] && echo ", listed with their reasons in $bad")"
  [ "$nbad" -gt 0 ] && head -20 "$bad" | sed 's/^/  /'
  return 0
}

corpus_list_generic() { # ID DIR GLOB-FINDER...
  local id=$1 d=$2 out=$corpus_lists/$1.tsv
  shift 2
  mkdir -p "$corpus_lists"
  { printf '# path\tkind\n'; (cd "$d" && "$@" | LC_ALL=C sort | awk "$corpus_kinds_awk"); } > "$out.new" && mv "$out.new" "$out"
  echo "$id: $out"
  corpus_summary_kinds "$out"
}

find_ts() { find tests/cases -type f; }
find_tsb() { find tests/baselines/reference -type f; }
find_tsgo() { find internal -type f; }
find_qjs() { ls tests/*.js repl.js examples/*.js; }

corpus_list_one() {
  local id=$1 d st
  case $id in
    test262|typescript-cases|typescript-baselines|typescript-go)
      st=$(corpus_store_name "$id"); d=$(jscorp_root "$st") || return 1
      case $id in
        test262) corpus_list_test262 "$d" ;;
        typescript-cases) corpus_list_generic "$id" "$d" find_ts ;;
        typescript-baselines) corpus_list_generic "$id" "$d" find_tsb ;;
        typescript-go) corpus_list_generic "$id" "$d" find_tsgo ;;
      esac ;;
    quickjs)
      d=$(jscorp_quickjs_root); [ -d "$d" ] || { echo "repr-js corpus: no QuickJS at $d (GOMODCACHE: modernc.org/ccorpus2 v1.6.0)" >&2; return 1; }
      corpus_list_generic quickjs "$d" find_qjs ;;
    arbace-own)
      mkdir -p "$corpus_lists"
      { printf '# path\tkind\n'
        { printf 'wasm/web/arbace.js\tshim\nwasm_exec.js\tgo-runtime\n'
          (cd "$root" && ls test/js/own/*.js) | awk '{ printf "%s\tcase\t?\n", $0 }'; } | LC_ALL=C sort; } > "$corpus_lists/arbace-own.tsv"
      echo "arbace-own: $corpus_lists/arbace-own.tsv"; corpus_summary_kinds "$corpus_lists/arbace-own.tsv" ;;
  esac
}

corpus_check_one() {
  case $1 in
    test262|typescript-cases|typescript-baselines|typescript-go) jscorp_check "$(corpus_store_name "$1")" ;;
    quickjs) jscorp_check_quickjs ;;
    arbace-own) jscorp_check_own ;;
  esac
}

corpus_fetch_one() {
  case $1 in
    test262|typescript-cases|typescript-baselines|typescript-go) jscorp_fetch "$(corpus_store_name "$1")" "${2:-}" ;;
    quickjs|arbace-own) echo "js corpora: $1 is read in place: nothing to fetch" ;;
  esac
}

corpus_selftest() {
  local t st=0 c tr n=fake a
  t=$(mktemp -d "$TMPDIR/repr-js-corpus-test.XXXXXX")
  ok() { echo "repr-js corpus test: ok: $1"; }
  bad() { echo "repr-js corpus test: FAILED: $1"; st=1; }
  mkdir -p "$t/repo/keep" "$t/repo/skip" && echo a > "$t/repo/keep/a.js" && echo b > "$t/repo/skip/b.js" && echo r > "$t/repo/README.md"
  git -C "$t/repo" init -q && git -C "$t/repo" add -A \
    && GIT_AUTHOR_NAME=t GIT_AUTHOR_EMAIL=t@t GIT_COMMITTER_NAME=t GIT_COMMITTER_EMAIL=t@t GIT_AUTHOR_DATE="2026-01-01T00:00:00Z" GIT_COMMITTER_DATE="2026-01-01T00:00:00Z" \
       git -C "$t/repo" commit -q -m fake || { echo "repr-js corpus test: cannot make the fake repository" >&2; rm -rf "$t"; return 1; }
  c=$(git -C "$t/repo" rev-parse HEAD); tr=$(git -C "$t/repo" rev-parse 'HEAD^{tree}')
  (
    export ARBACE_JS_CORPORA=$t/store JSC_NO_CORPORA_EDN=1
    JSC_COMMIT[$n]=$c; JSC_TREE[$n]=$tr; JSC_URL[$n]=file://$t/repo; JSC_SPARSE[$n]=""
    jscorp_root $n > "$t/o" 2>&1 && bad "root with no tree should fail" || { grep -q 'corpus fetch' "$t/o" && ok "no tree: refused, naming the fetch" || bad "no tree: message ($(cat "$t/o"))"; }
    jscorp_fetch $n "$t/repo" > "$t/o" 2>&1 && ok "fetch from a local repository" || bad "fetch ($(tail -3 "$t/o"))"
    [ "$(jscorp_root $n 2>&1)" = "$t/store/$n/$c" ] && ok "the fetched tree resolved" || bad "root after the fetch"
    jscorp_fetch $n "$t/repo" 2>&1 | grep -q 'at the pin already' && ok "a second fetch does nothing" || bad "second fetch"
    [ "$(git -C "$t/store/$n/$c" remote get-url origin)" = "file://$t/repo" ] && ok "origin set to the pin's URL" || bad "origin"
    # sparse
    JSC_SPARSE[sp]="/keep/"; JSC_COMMIT[sp]=$c; JSC_TREE[sp]=$tr; JSC_URL[sp]=file://$t/repo
    jscorp_fetch sp "$t/repo" > "$t/o" 2>&1 && [ -f "$t/store/sp/$c/keep/a.js" ] && [ ! -e "$t/store/sp/$c/skip/b.js" ] \
      && ok "sparse fetch: keep/ there, skip/ not" || bad "sparse fetch ($(tail -3 "$t/o"))"
    # negative controls
    echo changed > "$t/store/$n/$c/keep/a.js"
    jscorp_check $n > "$t/o" 2>&1 && bad "a changed tracked file passed" || ok "a changed tracked file refused"
    git -C "$t/store/$n/$c" checkout -q -- .
    jscorp_check $n > "$t/o" 2>&1 && ok "check after restoring" || bad "check after restoring ($(cat "$t/o"))"
    ( JSC_TREE[$n]=$(printf '%040d' 0); jscorp_check $n > "$t/o" 2>&1 ) && bad "a wrong tree id passed" || ok "a wrong tree id refused"
    ( JSC_COMMIT[$n]=$(printf '%040d' 1); jscorp_check $n "$t/store/$n/$c" > "$t/o" 2>&1 ) && bad "a wrong commit passed" || ok "a wrong commit refused"
    rm -rf "$t/store2"
    ( export ARBACE_JS_CORPORA=$t/store2; JSC_TREE[$n]=$(printf '%040d' 0); jscorp_fetch $n "$t/repo" > "$t/o" 2>&1 ) && bad "a fetch of a wrong tree id passed" \
      || { [ ! -e "$t/store2/$n/$c" ] && ok "a fetch of a wrong tree id refused, nothing kept" || bad "wrong fetch left $t/store2/$n/$c"; }
    # the corpora file out of step with the table
    ( unset JSC_NO_CORPORA_EDN; JSC_CORPORA_EDN=$t/none.edn; jscorp_corpora_edn=$t/none.edn; printf '{}' > "$t/none.edn"; jscorp_check $n > "$t/o" 2>&1 ) && bad "a corpora file out of step passed" || ok "a corpora file out of step refused"
  ) || st=1
  # the front matter's reader on fabricated files
  mkdir -p "$t/m" && cat > "$t/m/a.js" <<'JS'
// copyright
/*---
description: x
info: |
  multi
  line
flags: [onlyStrict, async]
features: [a, b.c]
negative:
  phase: parse
  type: SyntaxError
---*/
JS
  cat > "$t/m/b.js" <<'JS'
/*---
flags:
  - module
features:
  - x
negative: {phase: runtime, type: Test262Error}
---*/
JS
  printf '/*---\nflags: [nosuchflag]\n---*/\n' > "$t/m/c.js"
  printf 'no front matter\n' > "$t/m/d.js"
  printf '/*---\nflags: [onlyStrict, noStrict]\n---*/\n' > "$t/m/e.js"
  printf '/*---\nflags: [\n  raw,\n  generated\n]\n---*/\n' > "$t/m/f.js"
  ( cd "$t/m" && awk -v bad="$t/bad" -f "$root/bin/lib/repr-js/test262-list.awk" a.js b.js c.js d.js e.js f.js | LC_ALL=C sort > "$t/rows" )
  [ "$(grep '^a.js' "$t/rows" | cut -f3-8)" = "$(printf 'strict\tparse\tSyntaxError\tasync\ta,b.c\tonlyStrict,async')" ] && ok "front matter: a block scalar, flow lists, negative block" || bad "a.js: $(grep '^a.js' "$t/rows")"
  [ "$(grep '^b.js' "$t/rows" | cut -f3-8)" = "$(printf 'module\truntime\tTest262Error\t-\tx\tmodule')" ] && ok "front matter: block lists, a flow map" || bad "b.js: $(grep '^b.js' "$t/rows")"
  [ "$(grep '^f.js' "$t/rows" | cut -f3,8)" = "$(printf 'raw\traw,generated')" ] && ok "front matter: a flow list over lines" || bad "f.js: $(grep '^f.js' "$t/rows")"
  [ "$(LC_ALL=C sort "$t/bad" | cut -f1 | tr '\n' ' ')" = "c.js d.js e.js " ] && ok "unparsed: an unknown flag, no front matter, a conflict named" || bad "bad list: $(cat "$t/bad")"
  rm -rf "$t"
  [ $st = 0 ] && echo "repr-js corpus test: ok" || echo "repr-js corpus test: FAILED"
  return $st
}

sub=${1:-}
[ $# -gt 0 ] && shift
case $sub in
  list|check|fetch)
    if [ "$sub" = fetch ] && [ "${1:-}" = --from ]; then from=${2:?--from SRC}; shift 2; else from=""; fi
    id=${1:-}
    if [ -n "$id" ]; then ids=$id; corpus_valid "$id" || exit 2; else ids=$corpus_ids; fi
    [ "$sub" = fetch ] && [ -z "$id" ] && ids="test262 typescript-cases typescript-baselines typescript-go"
    st=0
    for i in $ids; do
      case $sub in
        list)
          if [ -z "$id" ]; then
            # everything that is there; a corpus not fetched is said, not a failure
            if corpus_list_one "$i" 2> "$TMPDIR/corpus-list.err"; then :; else sed 's/^/  /' "$TMPDIR/corpus-list.err" >&2; echo "$i: not listed (not there)"; fi
          else corpus_list_one "$i" || st=1; fi ;;
        check) corpus_check_one "$i" || st=1 ;;
        fetch) corpus_fetch_one "$i" "$from" || st=1 ;;
      esac
    done
    exit $st ;;
  test) corpus_selftest; exit $? ;;
  *) corpus_usage ;;
esac
