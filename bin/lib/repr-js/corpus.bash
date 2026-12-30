# bin/repr-js corpus ...: JS0's verbs (doc/js/JS-SURVEY.md §8; test/js/corpora.edn), sourced by bin/repr-js with its variables
# (root, main) and the verb's arguments. Not run on its own.
. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout

. "$root/bin/lib/repr-js/corpora.bash"

corpus_usage() {
  cat >&2 <<'USAGE'
bin/repr-js corpus list [ID...] the corpus's files as a TSV, .tmp/repr-js/lists/ID.tsv (sorted by path, C locale; a first line
                                starting #), with a summary of counts on stdout. IDs: test262, typescript-cases,
                                typescript-baselines (JSS33 (a): the parser's expected diagnostics), typescript-go,
                                quickjs, arbace-own, gpuweb (JS7.5: spec/index.bs and its sections, the IDL's lines counted;
                                JS7.6: WGSL's specification, wgsl/*.bs and *.bnf), webgpu-samples (JS7.6: sample/**/*.wgsl),
                                npm-dat.gui, npm-wgpu-matrix, npm-teapot, npm-stats.js (JS7.7: the samples' npm packages,
                                each package's files but those never read)
                                bun (JS11.1: Bun's test files, test/**/*.test.* but test/js/bun/jsc-stress's)
                                (default: every one that is there). test262's rows: path, kind (test,
                                fixture, harness), goals (sloppy,strict by default; strict: onlyStrict; sloppy: noStrict;
                                module; raw), negative phase and type, async, features, flags; a file whose front matter could
                                not be parsed is listed with goals ? and named in ID.bad.tsv, with its reason. The others:
                                path and kind; arbace-own's own cases (test/js/own/*.js, kind case) goals ?, their test262
                                front matter read by the check's plan.
bin/repr-js corpus check [ID...]
                                the pins verified: a fetched tree's commit and tree id and its tracked files, and the stamp
                                STORE/NAME/COMMIT.verified written; QuickJS's module and files' digest; Arbace's own files'
                                digests; gpuweb's tree and its IDL (spec/index.bs's <script type=idl> blocks, includes in place) at
                                their digests (default: all twelve; JS7.7: an npm package's tarball by its sha512 and
                                every member but those never read against the unpacked file, stats.js's clone by its commit
                                and tree)
bin/repr-js corpus fetch [ID...]
                                test262, typescript-cases, typescript-baselines, typescript-go, gpuweb or webgpu-samples fetched
                                shallow (sparse where pinned) into
                                $ARBACE_JS_CORPORA (default MAIN/.tmp/js-corpora)/NAME/COMMIT, checked, stamped; nothing when
                                verified already (default: the six); needs the network. --from SRC: another source (a path),
                                for one ID
bin/repr-js corpus test         the fetch and check on a fabricated repository and a fabricated npm package and negative controls; no network
Environment: ARBACE_JS_CORPORA (the store), GOMODCACHE (else TamaGo's go env, for QuickJS), ARBACE_GOROOT.
USAGE
  exit 2
}

# ID -> store name
corpus_store_name() {
  case $1 in
    test262) echo test262 ;; typescript-cases) echo typescript ;; typescript-baselines) echo typescript-baselines ;;
    typescript-go) echo typescript-go ;; gpuweb) echo gpuweb ;; webgpu-samples) echo webgpu-samples ;; bun) echo bun ;;
    *) return 1 ;;
  esac
}
corpus_ids="test262 typescript-cases typescript-baselines typescript-go quickjs arbace-own gpuweb webgpu-samples npm-dat.gui npm-wgpu-matrix npm-teapot npm-stats.js bun"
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
  if (b ~ /\.wgsl$/) return "wgsl"
  if (b ~ /\.(bs|bnf)$/) return "spec"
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
# gpuweb's files: JS7.5's IDL sources (spec/index.bs, its sections) and JS7.6's WGSL grammar (wgsl/*.bs, *.bnf)
find_gpuweb() { { ls spec/index.bs spec/sections/*.bs; find wgsl -maxdepth 1 -type f \( -name '*.bs' -o -name '*.bnf' \); } | LC_ALL=C sort; }
find_wgsl() { find sample -name '*.wgsl'; }
# Bun's test files (JS11.1, doc/js/SPEC.md §17.3): every test/**/*.test.{ts,tsx,mts,cts,js,jsx,mjs,cjs} but js/bun/jsc-stress's (JSS78 (a): WebKit's; no snapshot, no compressed
# fixture), the read and print levels' cases
find_bun() { find test -path test/js/bun/jsc-stress -prune -o -type f \( -name "*.test.ts" -o -name "*.test.tsx" -o -name "*.test.mts" -o -name "*.test.cts" -o -name "*.test.js" -o -name "*.test.jsx" -o -name "*.test.mjs" -o -name "*.test.cjs" \) -print; }
# an npm package's files (JS7.7): every file but git's and those never read (teapot's image, listed by name only)
corpus_find_npm() { find . -path ./.git -prune -o -type f -print | sed "s|^\./||" | grep -vxF -e "$(n=${JSC_NPM_NEVER[$1]:-}; echo "${n#package/}")" -e "__none__"; }

corpus_list_one() {
  local id=$1 d st
  case $id in
    test262|typescript-cases|typescript-baselines|typescript-go|gpuweb|webgpu-samples|bun)
      st=$(corpus_store_name "$id"); d=$(jscorp_root "$st") || return 1
      case $id in
        gpuweb) corpus_list_generic "$id" "$d" find_gpuweb
                echo "  the IDL: $(jscorp_gpuweb_idl "$d" | wc -l) lines of $JSC_GPUWEB_IDL_BLOCKS <script type=idl> blocks (index.bs, its includes in place)" ;;
        test262) corpus_list_test262 "$d" ;;
        typescript-cases) corpus_list_generic "$id" "$d" find_ts ;;
        typescript-baselines) corpus_list_generic "$id" "$d" find_tsb ;;
        typescript-go) corpus_list_generic "$id" "$d" find_tsgo ;;
        webgpu-samples) corpus_list_generic "$id" "$d" find_wgsl ;;
        bun) corpus_list_generic "$id" "$d" find_bun ;;
      esac ;;
    quickjs)
      d=$(jscorp_quickjs_root); [ -d "$d" ] || { echo "repr-js corpus: no QuickJS at $d (GOMODCACHE: modernc.org/ccorpus2 v1.6.0)" >&2; return 1; }
      corpus_list_generic quickjs "$d" find_qjs ;;
    npm-*)
      d=$(jscorp_npm_dir "${id#npm-}") || return 1
      corpus_list_generic "$id" "$d" corpus_find_npm "${id#npm-}" ;;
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
    npm-*) jscorp_check_npm "${1#npm-}" ;;
    gpuweb) jscorp_check_gpuweb ;;
    test262|typescript-cases|typescript-baselines|typescript-go|webgpu-samples|bun) jscorp_check "$(corpus_store_name "$1")" ;;
    quickjs) jscorp_check_quickjs ;;
    arbace-own) jscorp_check_own ;;
  esac
}

corpus_fetch_one() {
  case $1 in
    npm-*) echo "js corpora: $1 is placed by hand by its pin: ${JSC_NPM_URL[${1#npm-}]} into $(jscorp_store)/npm (a tarball into dl/, unpacked beside; a git dependency cloned at its commit), then bin/repr-js corpus check $1" ;;
    test262|typescript-cases|typescript-baselines|typescript-go|webgpu-samples|bun) jscorp_fetch "$(corpus_store_name "$1")" "${2:-}" ;;
    gpuweb) jscorp_fetch gpuweb "${2:-}" && jscorp_check_gpuweb ;;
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
    jscorp_fetch $n "$t/repo" > "$t/o" 2>&1 && grep -q 'at the pin already' "$t/o" && ok "a second fetch does nothing" || bad "second fetch"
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
  # gpuweb's IDL extractor (JS7.5) on a fabricated spec/index.bs: three blocks in order, the second in an included file read
  # in its place, the text between them left out; a block left open, and a count not the pin's, refused
  mkdir -p "$t/g/spec/sections" && printf 'text\n<script type=idl>\ninterface A {};\n</script>\n<pre class=include>\npath: sections/s.bs\n</pre>\n<pre>x</pre>\n<script type=idl>\nenum E { "e" };\n  // c\n</script>\n' > "$t/g/spec/index.bs"
  printf 's\n<script type=idl>\ntypedef long L;\n</script>\n' > "$t/g/spec/sections/s.bs"
  [ "$(JSC_GPUWEB_IDL_BLOCKS=3 jscorp_gpuweb_idl "$t/g" 2>&1)" = "$(printf 'interface A {};\ntypedef long L;\nenum E { "e" };\n  // c')" ] \
    && ok "the IDL: the blocks' lines in order, an include in its place" || bad "the IDL: $(JSC_GPUWEB_IDL_BLOCKS=3 jscorp_gpuweb_idl "$t/g" 2>&1 | tr '\n' '|')"
  (JSC_GPUWEB_IDL_BLOCKS=2 jscorp_gpuweb_idl "$t/g" > "$t/o" 2>&1) && bad "the IDL: a count not the pin's passed" || ok "the IDL: a count not the pin's refused"
  printf '<script type=idl>\ninterface A {};\n' > "$t/g/spec/index.bs"
  (JSC_GPUWEB_IDL_BLOCKS=1 jscorp_gpuweb_idl "$t/g" > "$t/o" 2>&1) && bad "the IDL: an open block passed" || ok "the IDL: an open block refused"
  # JS7.7: an npm package by its tarball's sha512 (a fabricated package, its tarball unpacked beside), a member never read, and a
  # git dependency by its commit and tree
  (
    export ARBACE_JS_CORPORA=$t/npmstore JSC_NO_CORPORA_EDN=1
    mkdir -p "$t/pk/package" "$ARBACE_JS_CORPORA/npm/dl" && printf '{\n  "name": "fake",\n  "main": "index.js"\n}\n' > "$t/pk/package/package.json"
    echo 'exports.a = 1;' > "$t/pk/package/index.js"; echo 'not read' > "$t/pk/package/secret.jpg"
    tar -C "$t/pk" -czf "$ARBACE_JS_CORPORA/npm/dl/fake-1.0.0.tgz" package
    mkdir -p "$ARBACE_JS_CORPORA/npm/fake-1.0.0" && tar -C "$ARBACE_JS_CORPORA/npm/fake-1.0.0" -xzf "$ARBACE_JS_CORPORA/npm/dl/fake-1.0.0.tgz"
    JSC_NPM="fake gitdep"; JSC_NPM_VERSION[fake]=1.0.0; JSC_NPM_URL[fake]=file://fake
    JSC_NPM_INTEGRITY[fake]=$(jscorp_sri "$ARBACE_JS_CORPORA/npm/dl/fake-1.0.0.tgz"); JSC_NPM_NEVER[fake]=package/secret.jpg
    jscorp_check_npm fake > "$t/o" 2>&1 && ok "npm: a tarball at its sha512, its members unpacked" || bad "npm: the fabricated package ($(cat "$t/o"))"
    [ "$(jscorp_npm_entry fake)" = "index.js cjs" ] && ok "npm: a main with no module and no type is CommonJS" || bad "npm: entry $(jscorp_npm_entry fake 2>&1)"
    echo 'changed' > "$ARBACE_JS_CORPORA/npm/fake-1.0.0/package/secret.jpg"
    jscorp_check_npm fake > "$t/o" 2>&1 && ok "npm: a member never read is not compared" || bad "npm: the never-read member was read ($(cat "$t/o"))"
    ( JSC_NPM_INTEGRITY[fake]=sha512-$(printf 'x%.0s' $(seq 86))==; rm -f "$ARBACE_JS_CORPORA/npm/fake-1.0.0.verified"; jscorp_check_npm fake > "$t/o" 2>&1 ) \
      && bad "npm: a wrong sha512 passed" || { [ ! -e "$ARBACE_JS_CORPORA/npm/fake-1.0.0.verified" ] && ok "npm: a wrong sha512 refused, nothing stamped" || bad "npm: a wrong sha512 stamped"; }
    ( JSC_NPM_INTEGRITY[fake]=sha512-$(printf 'x%.0s' $(seq 86))==; jscorp_npm_dir fake > "$t/o" 2>&1 ) && bad "npm: a stamp of another pin accepted" || ok "npm: a stamp of another pin refused"
    echo 'exports.a = 2;' > "$ARBACE_JS_CORPORA/npm/fake-1.0.0/package/index.js"
    jscorp_check_npm fake > "$t/o" 2>&1 && bad "npm: a changed member passed" || ok "npm: a changed member refused"
    echo extra > "$ARBACE_JS_CORPORA/npm/fake-1.0.0/package/extra.js"; tar -C "$ARBACE_JS_CORPORA/npm/fake-1.0.0" -xzf "$ARBACE_JS_CORPORA/npm/dl/fake-1.0.0.tgz"
    jscorp_check_npm fake > "$t/o" 2>&1 && bad "npm: a file not of the tarball passed" || ok "npm: a file not of the tarball refused"
    git clone -q "$t/repo" "$ARBACE_JS_CORPORA/npm/gitdep-$c" 2> /dev/null
    JSC_NPM_COMMIT[gitdep]=$c; JSC_NPM_TREE[gitdep]=$tr
    jscorp_check_npm gitdep > "$t/o" 2>&1 && ok "npm: a git dependency at its commit and tree" || bad "npm: the git dependency ($(cat "$t/o"))"
    ( JSC_NPM_TREE[gitdep]=$(printf '%040d' 0); jscorp_check_npm gitdep > "$t/o" 2>&1 ) && bad "npm: a git dependency's wrong tree passed" || ok "npm: a git dependency's wrong tree refused"
  ) || st=1
  rm -rf "$t"
  [ $st = 0 ] && echo "repr-js corpus test: ok" || echo "repr-js corpus test: FAILED"
  return $st
}

sub=${1:-}
[ $# -gt 0 ] && shift
case $sub in
  list|check|fetch)
    if [ "$sub" = fetch ] && [ "${1:-}" = --from ]; then from=${2:?--from SRC}; shift 2; else from=""; fi
    # one ID or several (each checked by name; none: every one), --from SRC for one ID alone
    if [ $# -gt 0 ]; then
      ids="$*"
      for i in $ids; do corpus_valid "$i" || exit 2; done
      [ -z "$from" ] || [ $# = 1 ] || { echo "repr-js corpus: fetch --from SRC takes one ID" >&2; exit 2; }
    else
      ids=$corpus_ids
      [ "$sub" = fetch ] && ids="test262 typescript-cases typescript-baselines typescript-go gpuweb webgpu-samples"
    fi
    id=${1:-}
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
