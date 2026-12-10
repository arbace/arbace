# The JavaScript crop's corpora by their pins (doc/js/JS-SURVEY.md §8, §13; JS0, queue 658): the resolver bin/repr-js's `corpus`
# verbs share for where test262, TypeScript's cases and typescript-go are, and for QuickJS's and Arbace's own files. Sourced; reads
# nothing until called. Modelled on bin/lib/jdk26u.bash and bin/lib/crops/gowhim.bash. The pins are git's own object ids (the
# commit and HEAD^{tree}), the same in test/js/corpora.edn, which `corpus check` holds them to. Defines:
#
#   JSC_NAMES                      the fetched corpora's store names: test262 typescript typescript-baselines typescript-go
#   JSC_URL, JSC_COMMIT, JSC_TREE  (associative arrays, by store name) the pin; JSC_SPARSE the sparse paths ("" = the whole tree)
#   jscorp_store                   where the fetched trees are: $ARBACE_JS_CORPORA, else the main checkout's .tmp/js-corpora,
#                                  shared by its worktrees and its clean runs' clones; the layout STORE/NAME/COMMIT
#   jscorp_fetched NAME            STORE/NAME/COMMIT
#   jscorp_root NAME               the verified tree (its stamp STORE/NAME/COMMIT.verified, its HEAD the commit), else status 1
#                                  naming `bin/repr-js corpus fetch`
#   jscorp_fetch NAME [SRC]        the pinned commit fetched shallow (blob:none and sparse where the pin says) into
#                                  STORE/NAME/COMMIT.part from SRC (default the pin's URL), checked, moved to STORE/NAME/COMMIT,
#                                  stamped; nothing when verified already
#   jscorp_check NAME [DIR]        DIR (default the fetched tree) is the pin: a git work tree whose HEAD and HEAD^{tree} are the
#                                  pinned ids and whose tracked files are unchanged; the corpora file names the same ids; the stamp
#                                  written when DIR is the fetched place
#   jscorp_quickjs_root            QuickJS's directory in Go's module cache ($GOMODCACHE, else TamaGo's `go env GOMODCACHE`)
#   jscorp_check_quickjs           the module's ziphash (when the cache has it) and the selected files' digest as pinned
#   jscorp_check_own               Arbace's own files' digests as pinned
#
# Out of every key: bin/lib/repr-js/ is the crop's script library (bin/lib/version.bash's arbace_crop_paths).

JSC_NAMES="test262 typescript typescript-baselines typescript-go"
declare -A JSC_URL=([test262]=https://github.com/tc39/test262.git
                    [typescript]=https://github.com/microsoft/TypeScript.git
                    [typescript-baselines]=https://github.com/microsoft/TypeScript.git
                    [typescript-go]=https://github.com/microsoft/typescript-go.git)
declare -A JSC_COMMIT=([test262]=3cd87557820ed0ddc5570f4ce0db09b7dc45e8d9
                       [typescript]=4d4f005c8541e0255a9d8791205fdce326e462bc
                       [typescript-baselines]=4d4f005c8541e0255a9d8791205fdce326e462bc
                       [typescript-go]=2bd066d87f5bafd315be9f40889d0a60b9e58e0b)
declare -A JSC_TREE=([test262]=0542a9d2c0df2c7324b50328a4945fb9c03e311b
                     [typescript]=52d822feb4a8e997f866296b960402e97b0ed49b
                     [typescript-baselines]=52d822feb4a8e997f866296b960402e97b0ed49b
                     [typescript-go]=ed2c2c12c401b84bd5888d0b889737495aa93a20)
declare -A JSC_SPARSE=([test262]=""
                       [typescript]="/tests/cases/ /LICENSE.txt /ThirdPartyNoticeText.txt /README.md"
                       [typescript-baselines]="/tests/baselines/reference/*.errors.txt /LICENSE.txt /ThirdPartyNoticeText.txt"
                       [typescript-go]="/internal/parser/ /internal/scanner/ /internal/ast/ /internal/core/ /internal/diagnostics/ /LICENSE /NOTICE.txt /README.md /go.mod")
# QuickJS (the C crop's :ccorpus2-v1.6.0) and Arbace's own files
JSC_QJS_H1="h1:JODbahvmixwZDoF1kZs/9Rj6aHA2vAPP7HKiNDq//xo="
JSC_QJS_PATH="modernc.org/ccorpus2@v1.6.0/assets/github.com/bellard/quickjs"
JSC_QJS_FILES_SHA256=fbff7caace2f88fb752f1a061a7fc8d472c39377fcc1fc1e2751a20928eb5ccd
JSC_ARBACE_JS_SHA256=d9452add2634c312a08b1d4d3dbfb4fb4709d4db91bc7da85af5b241f87fb9ed
JSC_WASM_EXEC_SHA256=0c949f4996f9a89698e4b5c586de32249c3b69b7baadb64d220073cc04acba14

jscorp_lib_root=$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)
jscorp_corpora_edn=${JSC_CORPORA_EDN:-$jscorp_lib_root/test/js/corpora.edn}

# the main checkout: a worktree's or a clean run's clone's is its main checkout's
jscorp_main() {
  local r=$jscorp_lib_root
  r=${r%%/.tmp/gate-clean/*}; r=${r%%/.tmp/worktrees/*}
  echo "$r"
}

jscorp_store() {
  if [ -n "${ARBACE_JS_CORPORA:-}" ]; then echo "$ARBACE_JS_CORPORA"; return 0; fi
  echo "$(jscorp_main)/.tmp/js-corpora"
}

jscorp_fetched() { echo "$(jscorp_store)/$1/${JSC_COMMIT[$1]}"; }

# jscorp_head DIR: DIR's HEAD commit, or nothing
jscorp_head() {
  [ -e "$1/.git" ] || return 1
  git -C "$1" rev-parse -q --verify 'HEAD^{commit}' 2>&1 | grep -x '[0-9a-f]\{40\}'
}

# jscorp_stamped NAME DIR: DIR is a tree verified at the pin (its stamp DIR.verified), its HEAD still the commit
jscorp_stamped() {
  [ -f "$2.verified" ] && [ "$(cat "$2.verified")" = "${JSC_COMMIT[$1]} ${JSC_TREE[$1]}" ] \
    && [ "$(jscorp_head "$2")" = "${JSC_COMMIT[$1]}" ]
}

jscorp_root() {
  local f; f=$(jscorp_fetched "$1")
  if jscorp_stamped "$1" "$f"; then echo "$f"; return 0; fi
  echo "js corpora: no tree of $1 at the pin ${JSC_COMMIT[$1]} (nothing verified at $f): bin/repr-js corpus fetch $1" >&2
  return 1
}

jscorp_die() { echo "js corpora: $*" >&2; return 1; }

jscorp_check() {
  local n=$1 d=${2:-} h t dirty want
  [ -n "$d" ] || d=$(jscorp_fetched "$n")
  [ -d "$d" ] || { jscorp_die "no tree of $n at $d (bin/repr-js corpus fetch $n)"; return 1; }
  h=$(jscorp_head "$d") || { jscorp_die "$d: no git HEAD"; return 1; }
  [ "$h" = "${JSC_COMMIT[$n]}" ] || { jscorp_die "$d is at $h, not the pin ${JSC_COMMIT[$n]}"; return 1; }
  t=$(git -C "$d" rev-parse -q --verify 'HEAD^{tree}' 2>/dev/null) || t=none
  [ "$t" = "${JSC_TREE[$n]}" ] || { jscorp_die "$d's tree is $t, the pin's ${JSC_TREE[$n]}"; return 1; }
  dirty=$(git --no-optional-locks -C "$d" status --porcelain --untracked-files=no 2>&1 | head -5)
  [ -z "$dirty" ] || { jscorp_die "$d has changes to tracked files: $(echo "$dirty" | tr '\n' ' ')"; return 1; }
  if [ -z "${JSC_NO_CORPORA_EDN:-}" ]; then
    for want in "${JSC_COMMIT[$n]}" "${JSC_TREE[$n]}"; do
      grep -q "\"$want\"" "$jscorp_corpora_edn" 2>/dev/null \
        || { jscorp_die "$jscorp_corpora_edn does not name $want ($n's pin): sync bin/lib/repr-js/corpora.bash and the file"; return 1; }
    done
  fi
  if [ "$d" = "$(jscorp_fetched "$n")" ]; then
    echo "${JSC_COMMIT[$n]} ${JSC_TREE[$n]}" > "$d.verified.new" && mv "$d.verified.new" "$d.verified"
  fi
  echo "js corpora: $n: $d at ${JSC_COMMIT[$n]}, tree ${JSC_TREE[$n]}, tracked files unchanged"
}

# the fetch under a lock of its own per corpus (fd 9 closed again when it returns): a second fetch waits and then finds it verified
jscorp_fetch() {
  local n=$1 store rc
  store=$(jscorp_store)
  mkdir -p "$store/$n" || { jscorp_die "cannot make $store/$n"; return 1; }
  { flock 9; jscorp_fetch_locked "$@"; rc=$?; } 9> "$store/$n/.lock"
  return $rc
}

jscorp_fetch_locked() {
  local n=$1 src=${2:-${JSC_URL[$1]}} store d p t0 sp
  store=$(jscorp_store); d=$store/$n/${JSC_COMMIT[$n]}; p=$d.part
  if jscorp_stamped "$n" "$d"; then echo "js corpora: $n: $d at the pin already (verified)"; return 0; fi
  [ ! -e "$d" ] || { jscorp_die "$d is there but not verified: bin/repr-js corpus check $n, or remove it"; return 1; }
  t0=$(date +%s)
  rm -rf "$p"
  git init -q "$p" || { jscorp_die "git init $p"; return 1; }
  # fetched through the remote origin (a partial clone's lazy fetches go to it), which is the pin's URL once SRC has served
  git -C "$p" remote add origin "$src"
  sp=${JSC_SPARSE[$n]}
  echo "js corpora: $n: fetching ${JSC_COMMIT[$n]} from $src (shallow${sp:+, blob:none, sparse}) into $p"
  if [ -n "$sp" ]; then
    git -C "$p" config extensions.partialClone origin
    git -C "$p" config remote.origin.promisor true
    git -C "$p" config remote.origin.partialclonefilter blob:none
    # shellcheck disable=SC2086
    git -C "$p" sparse-checkout set --no-cone $sp || { jscorp_die "sparse-checkout in $p failed"; return 1; }
    GIT_TERMINAL_PROMPT=0 git -C "$p" fetch -q --depth 1 --no-tags --filter=blob:none origin "${JSC_COMMIT[$n]}" \
      || { jscorp_die "the fetch of $n from $src failed ($p left)"; return 1; }
  else
    GIT_TERMINAL_PROMPT=0 git -C "$p" fetch -q --depth 1 --no-tags origin "${JSC_COMMIT[$n]}" \
      || { jscorp_die "the fetch of $n from $src failed ($p left)"; return 1; }
  fi
  git -C "$p" remote set-url origin "${JSC_URL[$n]}"
  git -C "$p" -c advice.detachedHead=false checkout -q --detach "${JSC_COMMIT[$n]}" \
    || { jscorp_die "the checkout of ${JSC_COMMIT[$n]} in $p failed"; return 1; }
  # checked where it is (no stamp: not the fetched place yet), then moved: a refusal leaves nothing at $d
  jscorp_check "$n" "$p" > /dev/null || { jscorp_die "the fetched tree of $n is not the pin's ($p left)"; return 1; }
  mv "$p" "$d" || { jscorp_die "cannot move $p to $d"; return 1; }
  jscorp_check "$n" || return 1
  echo "js corpora: $n: fetched in $(( $(date +%s) - t0 )) s: $(du -sh "$d/.git" | cut -f1) of git objects, $(du -sh --exclude=.git "$d" | cut -f1) of files"
}

# ---- QuickJS, in Go's module cache at the C crop's pin; Arbace's own files

jscorp_gomodcache() {
  if [ -n "${GOMODCACHE:-}" ]; then echo "$GOMODCACHE"; return 0; fi
  GOFLAGS= "$(jscorp_goroot)/bin/go" env GOMODCACHE
}

jscorp_quickjs_root() { echo "$(jscorp_gomodcache)/$JSC_QJS_PATH"; }

# the files the corpus selects, under the root, one a line, LC_ALL=C sorted
jscorp_quickjs_files() { (cd "$1" && ls tests/*.js repl.js examples/*.js 2>/dev/null | LC_ALL=C sort); }

jscorp_check_quickjs() {
  local mc root zh have
  mc=$(jscorp_gomodcache) || { jscorp_die "quickjs: no Go module cache (GOMODCACHE, or ARBACE_GOROOT's go)"; return 1; }
  root=$mc/$JSC_QJS_PATH
  [ -d "$root" ] || { jscorp_die "quickjs: no $root (modernc.org/ccorpus2 v1.6.0 in the module cache, test/c/corpora.edn's :ccorpus2-v1.6.0)"; return 1; }
  zh=$mc/cache/download/modernc.org/ccorpus2/@v/v1.6.0.ziphash
  if [ -f "$zh" ]; then
    [ "$(cat "$zh")" = "$JSC_QJS_H1" ] || { jscorp_die "quickjs: ccorpus2's ziphash $(cat "$zh") is not the pin $JSC_QJS_H1"; return 1; }
  fi
  [ "$(cat "$root/VERSION" 2>/dev/null)" = 2025-09-13 ] || { jscorp_die "quickjs: $root/VERSION is not 2025-09-13"; return 1; }
  have=$(cd "$root" && jscorp_quickjs_files . | xargs sha256sum | sha256sum | cut -d' ' -f1)
  [ "$have" = "$JSC_QJS_FILES_SHA256" ] || { jscorp_die "quickjs: the selected files' digest $have is not the pin $JSC_QJS_FILES_SHA256"; return 1; }
  echo "js corpora: quickjs: $root, 2025-09-13, $(jscorp_quickjs_files "$root" | wc -l) files as pinned${zh:+, ziphash $([ -f "$zh" ] && echo checked || echo absent)}"
}

# TamaGo's Go: $ARBACE_GOROOT, else the repository's default (bin/lib/seed-go.bash's seed_go_goroot)
jscorp_goroot() {
  if [ -n "${ARBACE_GOROOT:-}" ]; then echo "$ARBACE_GOROOT"; return 0; fi
  (root=$jscorp_lib_root; . "$jscorp_lib_root/bin/lib/seed-go.bash" > /dev/null 2>&1; seed_go_goroot)
}

jscorp_check_own() {
  local a=$jscorp_lib_root/wasm/web/arbace.js w=$(jscorp_goroot)/lib/wasm/wasm_exec.js h
  h=$(sha256sum < "$a" 2>/dev/null | cut -d' ' -f1)
  [ "$h" = "$JSC_ARBACE_JS_SHA256" ] || { jscorp_die "arbace-own: wasm/web/arbace.js is $h, the pin's $JSC_ARBACE_JS_SHA256"; return 1; }
  h=$(sha256sum < "$w" 2>/dev/null | cut -d' ' -f1)
  [ "$h" = "$JSC_WASM_EXEC_SHA256" ] || { jscorp_die "arbace-own: $w is ${h:-missing}, the pin's $JSC_WASM_EXEC_SHA256 (TamaGo's go1.27.1)"; return 1; }
  echo "js corpora: arbace-own: wasm/web/arbace.js and TamaGo's lib/wasm/wasm_exec.js as pinned"
}
