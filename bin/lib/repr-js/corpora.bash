# The JavaScript crop's corpora by their pins (doc/js/JS-SURVEY.md §8, §13; JS0, queue 658): the resolver bin/repr-js's `corpus`
# verbs share for where test262, TypeScript's cases and typescript-go are, and for QuickJS's and Arbace's own files. Sourced; reads
# nothing until called. Modelled on bin/lib/jdk26u.bash and bin/lib/crops/gowhim.bash. The pins are git's own object ids (the
# commit and HEAD^{tree}), the same in test/js/corpora.edn, which `corpus check` holds them to. Defines:
#
#   JSC_NAMES                      the fetched corpora's store names: test262 typescript typescript-baselines typescript-go
#                                  gpuweb webgpu-samples (JS7.5: WebGPU's IDL; JS7.6: WGSL's specification and the samples' WGSL)
#                                  bun (JS11.1: oven-sh/bun at bun-v1.4.5, its test/ read in place: doc/js/SPEC.md §17.3)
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
#   jscorp_gpuweb_idl [DIR]        JS7.5: WebGPU's IDL (the <script type=idl> blocks of spec/index.bs, its includes in place)
#   jscorp_check_gpuweb            gpuweb's tree at the pin (jscorp_check) and the IDL extracted from it at its digest
#
# Out of every key: bin/lib/repr-js/ is the crop's script library (bin/lib/version.bash's arbace_crop_paths).

. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout

JSC_NAMES="test262 typescript typescript-baselines typescript-go gpuweb webgpu-samples bun"
declare -A JSC_URL=([test262]=https://github.com/tc39/test262.git
                    [typescript]=https://github.com/microsoft/TypeScript.git
                    [typescript-baselines]=https://github.com/microsoft/TypeScript.git
                    [typescript-go]=https://github.com/microsoft/typescript-go.git
                    [gpuweb]=https://github.com/gpuweb/gpuweb.git
                    [webgpu-samples]=https://github.com/webgpu/webgpu-samples.git
                    [bun]=https://github.com/oven-sh/bun.git)
declare -A JSC_COMMIT=([test262]=3cd87557820ed0ddc5570f4ce0db09b7dc45e8d9
                       [typescript]=4d4f005c8541e0255a9d8791205fdce326e462bc
                       [typescript-baselines]=4d4f005c8541e0255a9d8791205fdce326e462bc
                       [typescript-go]=2bd066d87f5bafd315be9f40889d0a60b9e58e0b
                       [gpuweb]=e868a14cc11c83fed872cbae9fefbe1b0a13560a
                       [webgpu-samples]=e040ec1a20dbbe01afed30c812e825b2639cfe5b
                       [bun]=a7733435cf40429e3b35c36072769df2052b80f1)
declare -A JSC_TREE=([test262]=0542a9d2c0df2c7324b50328a4945fb9c03e311b
                     [typescript]=52d822feb4a8e997f866296b960402e97b0ed49b
                     [typescript-baselines]=52d822feb4a8e997f866296b960402e97b0ed49b
                     [typescript-go]=ed2c2c12c401b84bd5888d0b889737495aa93a20
                     [gpuweb]=8758266bebd49f9da111cf7c6d5321ea389ce24e
                     [webgpu-samples]=b3cfb5c46102f51ca9c71e4ecc4300c63bafb20d
                     [bun]=07b8065b8d89d64ac30b2bb326b3a18b43450efc)
declare -A JSC_SPARSE=([test262]=""
                       [typescript]="/tests/cases/ /LICENSE.txt /ThirdPartyNoticeText.txt /README.md"
                       [typescript-baselines]="/tests/baselines/reference/*.errors.txt /LICENSE.txt /ThirdPartyNoticeText.txt"
                       [typescript-go]="/internal/parser/ /internal/scanner/ /internal/ast/ /internal/core/ /internal/diagnostics/ /LICENSE /NOTICE.txt /README.md /go.mod"
                       [gpuweb]=""
                       [webgpu-samples]=""
                       [bun]="")
# QuickJS (the C crop's :ccorpus2-v1.6.0) and Arbace's own files
JSC_QJS_H1="h1:JODbahvmixwZDoF1kZs/9Rj6aHA2vAPP7HKiNDq//xo="
JSC_QJS_PATH="modernc.org/ccorpus2@v1.6.0/assets/github.com/bellard/quickjs"
JSC_QJS_FILES_SHA256=fbff7caace2f88fb752f1a061a7fc8d472c39377fcc1fc1e2751a20928eb5ccd
JSC_ARBACE_JS_SHA256=011b17b9d62272155b31c16e337debc58735958c9b5dbe2765572898b120f142
JSC_WASM_EXEC_SHA256=0c949f4996f9a89698e4b5c586de32249c3b69b7baadb64d220073cc04acba14
# gpuweb (JS7.5): WebGPU's IDL, the <script type=idl> blocks of spec/index.bs with its includes, extracted by jscorp_gpuweb_idl
JSC_GPUWEB_IDL_SHA256=4633dd1c848ebb7688e2a0b64969c08267a556fe8efca4f4f22316f4022e971c
JSC_GPUWEB_IDL_BLOCKS=130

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
  dirty=$(git --no-optional-locks -C "$d" status --porcelain --untracked-files=no 2>&1 | sed -n 1,5p)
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

# ---- gpuweb (JS7.5, doc/js/SPEC.md §16.2): WebGPU's IDL, "webgpu.idl"

# jscorp_gpuweb_idl_awk: WebGPU's IDL as Bikeshed assembles the specification: spec/index.bs read with each `<pre class=include>`
# block's `path: FILE` read in its place (its own includes too), and of that text the lines between each `<script type=idl>`
# line and the `</script>` that ends it, in order, each block's lines as they are, nothing between the blocks. Run with
# -v dir=SPEC -v blocks=FILE (the blocks' count written there) on no input; -v noinc=1 (JSC_GPUWEB_NO_INCLUDES=1, a negative
# control's): the includes left out.
jscorp_gpuweb_idl_awk='
function scan(f,   l, p, r) {
  while ((r = (getline l < f)) > 0) {
    if (!noinc && l ~ /^<pre class=include>[ \t]*$/) {
      if ((getline p < f) <= 0 || p !~ /^path: /) { print "jscorp: " f ": an include without its path" > "/dev/stderr"; bad = 1; return }
      sub(/^path: /, "", p); sub(/[ \t]+$/, "", p)
      scan(dir "/" p)
      continue
    }
    if (l ~ /^<script type=idl>[ \t]*$/) { if (inb) { print "jscorp: " f ": a block opened inside a block" > "/dev/stderr"; bad = 1 } inb = 1; n++; continue }
    if (inb && l ~ /^<\/script>[ \t]*$/) { inb = 0; continue }
    if (inb) print l
  }
  if (r < 0) { print "jscorp: cannot read " f > "/dev/stderr"; bad = 1 }
  close(f)
}
BEGIN {
  scan(dir "/index.bs")
  if (inb) { print "jscorp: the last block is not closed" > "/dev/stderr"; bad = 1 }
  if (blocks != "") printf "%d\n", n > blocks
  exit bad
}'

# jscorp_gpuweb_idl [DIR]: the IDL on stdout from DIR/spec (default the verified tree); the blocks' count checked
jscorp_gpuweb_idl() {
  local d=${1:-} n
  [ -n "$d" ] || d=$(jscorp_root gpuweb) || return 1
  n=$(mktemp "${TMPDIR:-/tmp}/jscorp-idl.XXXXXX")
  awk -v dir="$d/spec" -v blocks="$n" -v noinc="${JSC_GPUWEB_NO_INCLUDES:-}" "$jscorp_gpuweb_idl_awk" < /dev/null || { rm -f "$n"; return 1; }
  [ "$(cat "$n")" = "$JSC_GPUWEB_IDL_BLOCKS" ] || { jscorp_die "gpuweb: $(cat "$n") IDL blocks in $d/spec/index.bs and its includes, the pin's $JSC_GPUWEB_IDL_BLOCKS"; rm -f "$n"; return 1; }
  rm -f "$n"
}

# jscorp_check_gpuweb: the tree at the pin (jscorp_check, which stamps it), then the IDL extracted from it at its digest
jscorp_check_gpuweb() {
  local d h
  d=$(jscorp_fetched gpuweb)
  # the IDL first, on the tree as it is (the stamp is written only once both hold)
  [ -f "$d/spec/index.bs" ] || { jscorp_die "gpuweb: no $d/spec/index.bs (bin/repr-js corpus fetch gpuweb)"; return 1; }
  h=$(jscorp_gpuweb_idl "$d" | sha256sum | cut -d' ' -f1)
  [ "$h" = "$JSC_GPUWEB_IDL_SHA256" ] || { jscorp_die "gpuweb: the IDL extracted from $d is $h, the pin's $JSC_GPUWEB_IDL_SHA256"; return 1; }
  if [ -z "${JSC_NO_CORPORA_EDN:-}" ]; then
    grep -q "\"$JSC_GPUWEB_IDL_SHA256\"" "$jscorp_corpora_edn" 2>/dev/null \
      || { jscorp_die "$jscorp_corpora_edn does not name the IDL's digest $JSC_GPUWEB_IDL_SHA256: sync bin/lib/repr-js/corpora.bash and the file"; return 1; }
  fi
  jscorp_check gpuweb || return 1
  echo "js corpora: gpuweb: the IDL, $JSC_GPUWEB_IDL_BLOCKS blocks of spec/index.bs and its includes, $(jscorp_gpuweb_idl "$d" | wc -l) lines, at $JSC_GPUWEB_IDL_SHA256"
}

# ---- the samples' npm packages (JS7.7, doc/js/SPEC.md §16.2; JSS68, the user 2026-12-12): read in place by their pins, never
# committed. The pins are webgpu-samples' own package-lock.json's (version, resolved URL, integrity); stats.js is a git dependency,
# pinned by its commit and tree. The store's layout: STORE/npm/dl/NAME-VERSION.tgz (the registry's tarball) unpacked beside as
# STORE/npm/NAME-VERSION/package/, and stats.js's clone STORE/npm/stats.js-COMMIT/; the stamp STORE/npm/DIR.verified.
#
#   JSC_NPM                        the packages' names (bare specifiers): dat.gui wgpu-matrix teapot stats.js
#   JSC_NPM_VERSION, JSC_NPM_URL, JSC_NPM_INTEGRITY (the tarballs' sha512, SRI), JSC_NPM_COMMIT, JSC_NPM_TREE (the git one's)
#   JSC_NPM_NEVER                  files of a package never read (teapot's CACMcover.512.jpg, a third-party image with no licence)
#   jscorp_npm_dir NAME            the package's directory (its package.json at its root): STORE/npm/NAME-VERSION/package or the
#                                  clone, when stamped; else status 1 naming `bin/repr-js corpus check npm-NAME`
#   jscorp_check_npm NAME          a tarball by its sha512, every member of it but JSC_NPM_NEVER's equal to the unpacked file
#                                  (and no other file there but those), the clone by its commit, tree and tracked files; the stamp
#   jscorp_npm_entry NAME          the package's entry module, relative to its directory, and its kind: "PATH esm" (package.json's
#                                  `module`, else `main` with "type": "module") or "PATH cjs" (`main` alone)

JSC_NPM="dat.gui wgpu-matrix teapot stats.js"
declare -A JSC_NPM_VERSION=([dat.gui]=0.7.9 [wgpu-matrix]=3.4.0 [teapot]=1.0.0 [stats.js]=0.17.0)
declare -A JSC_NPM_URL=([dat.gui]=https://registry.npmjs.org/dat.gui/-/dat.gui-0.7.9.tgz
                        [wgpu-matrix]=https://registry.npmjs.org/wgpu-matrix/-/wgpu-matrix-3.4.0.tgz
                        [teapot]=https://registry.npmjs.org/teapot/-/teapot-1.0.0.tgz
                        [stats.js]=https://github.com/mrdoob/stats.js.git)
declare -A JSC_NPM_INTEGRITY=([dat.gui]=sha512-sCNc1OHobc+Erc1HqiswYgHdVNpSJUlk/Hz8vzOCsER7rl+oF/4+v8GXFUyCgtXpoCX6+bnmg07DedLvBLwYKQ==
                              [wgpu-matrix]=sha512-kXHrbAPKEn9A32Wf4wVldyx9MmnzwhuB5p8GCqoJP3ItU5+iDT4J3aTQwPZWkfb153hwGtqZtUwR2M+ipJKadg==
                              [teapot]=sha512-tjFLPnJ5Dre9kIJaXcKG0VDufbsQwGVZrrGOCG4qStmXPjOySFJpmTE98ZW19LHddSQvjcC6VGVluVSR8Wc/eQ==)
declare -A JSC_NPM_COMMIT=([stats.js]=b235d9c1e9c90c95b59d69bba53565c65bb2f694)
declare -A JSC_NPM_TREE=([stats.js]=90885f4261ab250422f15997070d34f1fc1cac47)
declare -A JSC_NPM_NEVER=([teapot]="package/CACMcover.512.jpg")

jscorp_npm_valid() { case " $JSC_NPM " in *" $1 "*) return 0 ;; esac; jscorp_die "no npm package $1 (one of: $JSC_NPM)"; }

# jscorp_npm_place NAME: the directory the stamp names, STORE/npm/NAME-VERSION or the clone STORE/npm/NAME-COMMIT
jscorp_npm_place() {
  if [ -n "${JSC_NPM_COMMIT[$1]:-}" ]; then echo "$(jscorp_store)/npm/$1-${JSC_NPM_COMMIT[$1]}"
  else echo "$(jscorp_store)/npm/$1-${JSC_NPM_VERSION[$1]}"; fi
}

jscorp_npm_pin() { if [ -n "${JSC_NPM_COMMIT[$1]:-}" ]; then echo "${JSC_NPM_COMMIT[$1]} ${JSC_NPM_TREE[$1]}"; else echo "${JSC_NPM_INTEGRITY[$1]}"; fi; }

jscorp_npm_dir() {
  local n=$1 p; jscorp_npm_valid "$n" || return 1
  p=$(jscorp_npm_place "$n")
  if [ -f "$p.verified" ] && [ "$(cat "$p.verified")" = "$(jscorp_npm_pin "$n")" ]; then
    if [ -n "${JSC_NPM_COMMIT[$n]:-}" ]; then
      [ "$(jscorp_head "$p")" = "${JSC_NPM_COMMIT[$n]}" ] && { echo "$p"; return 0; }
    else echo "$p/package"; return 0; fi
  fi
  jscorp_die "no verified npm package $n at its pin (nothing stamped at $p): bin/repr-js corpus check npm-$n"
}

# jscorp_sri FILE: the file's sha512 as an SRI string
jscorp_sri() { printf 'sha512-%s' "$(openssl dgst -sha512 -binary "$1" | base64 -w0)"; }

jscorp_check_npm() {
  local n=$1 p tgz have t never m f st=0
  jscorp_npm_valid "$n" || return 1
  p=$(jscorp_npm_place "$n")
  if [ -z "${JSC_NO_CORPORA_EDN:-}" ]; then
    for m in $(jscorp_npm_pin "$n"); do
      grep -qF "\"$m\"" "$jscorp_corpora_edn" 2>/dev/null \
        || { jscorp_die "$jscorp_corpora_edn does not name $m (npm-$n's pin): sync bin/lib/repr-js/corpora.bash and the file"; return 1; }
    done
  fi
  if [ -n "${JSC_NPM_COMMIT[$n]:-}" ]; then
    # a git dependency: its clone's HEAD, tree and tracked files (jscorp_check's rules, by this package's pin)
    [ -d "$p" ] || { jscorp_die "npm-$n: no clone at $p"; return 1; }
    have=$(jscorp_head "$p") || { jscorp_die "npm-$n: $p has no git HEAD"; return 1; }
    [ "$have" = "${JSC_NPM_COMMIT[$n]}" ] || { jscorp_die "npm-$n: $p is at $have, not the pin ${JSC_NPM_COMMIT[$n]}"; return 1; }
    have=$(git -C "$p" rev-parse -q --verify 'HEAD^{tree}' 2>/dev/null) || have=none
    [ "$have" = "${JSC_NPM_TREE[$n]}" ] || { jscorp_die "npm-$n: $p's tree is $have, the pin's ${JSC_NPM_TREE[$n]}"; return 1; }
    have=$(git --no-optional-locks -C "$p" status --porcelain --untracked-files=no 2>&1 | sed -n 1,3p)
    [ -z "$have" ] || { jscorp_die "npm-$n: $p has changes to tracked files: $(echo "$have" | tr '\n' ' ')"; return 1; }
    echo "${JSC_NPM_COMMIT[$n]} ${JSC_NPM_TREE[$n]}" > "$p.verified.new" && mv "$p.verified.new" "$p.verified"
    echo "js corpora: npm-$n: $p at ${JSC_NPM_COMMIT[$n]}, tree ${JSC_NPM_TREE[$n]}, tracked files unchanged"
    return 0
  fi
  tgz=$(jscorp_store)/npm/dl/$n-${JSC_NPM_VERSION[$n]}.tgz
  [ -f "$tgz" ] || { jscorp_die "npm-$n: no tarball $tgz (${JSC_NPM_URL[$n]}, by its integrity)"; return 1; }
  have=$(jscorp_sri "$tgz")
  [ "$have" = "${JSC_NPM_INTEGRITY[$n]}" ] || { jscorp_die "npm-$n: $tgz is $have, the pin's ${JSC_NPM_INTEGRITY[$n]}"; return 1; }
  [ -d "$p/package" ] || { jscorp_die "npm-$n: no $p/package (the tarball unpacked)"; return 1; }
  # every member of the tarball but the files never read, against the unpacked file of its path; no other file unpacked
  never=" ${JSC_NPM_NEVER[$n]:-} "
  t=$(mktemp -d "${TMPDIR:-/tmp}/jscorp-npm.XXXXXX")
  tar -tzf "$tgz" | grep -v '/$' | LC_ALL=C sort > "$t/members"
  (cd "$p" && find package -type f | LC_ALL=C sort) > "$t/files"
  if ! cmp -s "$t/members" "$t/files"; then
    jscorp_die "npm-$n: $p's files are not the tarball's members: $(diff "$t/members" "$t/files" | grep '^[<>]' | head -3 | tr '\n' ' ')"; rm -rf "$t"; return 1
  fi
  while IFS= read -r m; do
    case $never in *" $m "*) continue ;; esac
    if ! tar -xzOf "$tgz" "$m" | cmp -s - "$p/$m"; then jscorp_die "npm-$n: $p/$m differs from the tarball's"; st=1; break; fi
  done < "$t/members"
  rm -rf "$t"
  [ $st = 0 ] || return 1
  echo "${JSC_NPM_INTEGRITY[$n]}" > "$p.verified.new" && mv "$p.verified.new" "$p.verified"
  echo "js corpora: npm-$n: $tgz at its integrity, $p/package its members${JSC_NPM_NEVER[$n]:+ (but ${JSC_NPM_NEVER[$n]}, never read)}"
}

jscorp_npm_entry() {
  local d pj m t
  d=$(jscorp_npm_dir "$1") || return 1
  pj=$d/package.json
  # package.json's top-level fields, each on its own line at two spaces' indent (as the four packages write them)
  m=$(sed -n 's/^  "module": *"\([^"]*\)".*/\1/p' "$pj" | sed -n 1p)
  if [ -n "$m" ]; then echo "$m esm"; return 0; fi
  m=$(sed -n 's/^  "main": *"\([^"]*\)".*/\1/p' "$pj" | sed -n 1p)
  t=$(sed -n 's/^  "type": *"\([^"]*\)".*/\1/p' "$pj" | sed -n 1p)
  [ -n "$m" ] || { jscorp_die "npm-$1: $pj names no module and no main"; return 1; }
  if [ "$t" = module ]; then echo "$m esm"; else echo "$m cjs"; fi
}
