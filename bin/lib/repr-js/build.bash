# jsi, the JavaScript crop's driver (doc/js/SPEC.md §7; JS1, queue 658): its Go forms (go/arbace/js, the front end, and
# go/arbace/jsi, the command) printed by bin/build-go into a module and built by TamaGo's go alone, not into Arbace's
# executable (as mliri's driver is, bin/lib/repr-mlir/eval.bash). Sourced by bin/repr-js's verbs after corpora.bash. Defines:
#
#   jsi_key     the SHA-256 of the forms and Go's VERSION (the shim's packages left out, JS7.3; the Bun host's, JS10.1; the WHATWG classes', JS10.6, the Bun host's alone so far; with go/arbace/libm since queue 675: musl's pow, which arbace/js/jsmath's Math.pow calls)
#   jsi_build   .tmp/repr-js/jsi/jsi built when its key changed ($JSI_EXE: that executable instead); prints nothing
#   jsi_exe     the executable's path
#   jsi_wasm, jsi_wasm_build, jsi_wasm_link   jsi.wasm, jsi in the page (JS8.1, below)
#
# Memory: the print about 1 GB, go build about 1 GB, one at a time; about 40 s cold, nothing when the key is unchanged.

. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout

jsi_dir=$root/.tmp/repr-js/jsi

jsi_exe() { echo "${JSI_EXE:-$jsi_dir/jsi}"; }

jsi_key() {
  local goroot; goroot=$(jscorp_goroot)
  { (cd "$root" && find go/arbace/js.ae go/arbace/js go/arbace/jsi.ae go/arbace/jsi go/arbace/libm.ae go/arbace/libm -type f \
       -not -path "go/arbace/js/page/wasm*" -not -path "go/arbace/jsi/shim*" \
       -not -path "go/arbace/js/bun*" -not -path "go/arbace/jsi/bun*" \
       -not -path "go/arbace/js/whatwg*" | LC_ALL=C sort | xargs sha256sum)
    (. "$root/bin/lib/repr-go-host.bash" && repr_go_printer_key); head -1 "$goroot/VERSION"; } | sha256sum | cut -c1-64
}

# one build at a time under .tmp/repr-js/jsi/jsi.lock, the key read again once the lock is ours (queue 723: two unlocked builds,
# each beginning with rm -rf .tmp/repr-js/jsi/print, failed each other's, as rv64i's in GG5's fourth clean run; js-full's, js-bun's
# and js-weekly's chains all build it)
jsi_current() { [ -x "$jsi_dir/jsi" ] && [ -d "$jsi_dir/print/mod" ] && [ "$(cat "$jsi_dir/key" 2>/dev/null)" = "$1" ]; }
jsi_build() {
  [ -z "${JSI_EXE:-}" ] || return 0
  local key; key=$(jsi_key)
  jsi_current "$key" && return 0
  mkdir -p "$jsi_dir"
  ( flock 9
    jsi_current "$key" && exit 0
    rm -f "$jsi_dir/key"
    jsi_build_locked && echo "$key" > "$jsi_dir/key" ) 9> "$jsi_dir/jsi.lock"
}
jsi_build_locked() {
  local goroot out=$jsi_dir/print src=$jsi_dir/print-root exe=$jsi_dir/jsi
  goroot=$(jscorp_goroot)
  rm -rf "$out" "$src"; mkdir -p "$src/go/arbace"
  # a tree of links without the shim's packages (JS7.3: WebAssembly's API over wai and the shim's driver, bin/lib/jsi/shim.bash's
  # build; JS10.1: the Bun host and its driver, bin/lib/jsi/bun.bash's): jsi never prints, compiles or keys wai or the Bun host
  ln -s "$root/go/arbace/js.ae" "$root/go/arbace/jsi.ae" "$src/go/arbace/"
  # queue 675: musl's libm port, whose pow arbace/js/jsmath calls (V8's Math.pow)
  ln -s "$root/go/arbace/libm.ae" "$root/go/arbace/libm" "$src/go/arbace/"
  cp -rs "$root/go/arbace/js" "$root/go/arbace/jsi" "$src/go/arbace/"
  rm -rf "$src/go/arbace/js/page/wasm" "$src/go/arbace/js/page/wasm.ae" "$src/go/arbace/jsi/shim" "$src/go/arbace/jsi/shim.ae" \
    "$src/go/arbace/js/bun" "$src/go/arbace/js/bun.ae" "$src/go/arbace/jsi/bun" "$src/go/arbace/jsi/bun.ae"
  rm -rf "$src/go/arbace/js/whatwg" "$src/go/arbace/js/whatwg.ae"
  ARBACE_PRINT_GOMEMLIMIT=${ARBACE_PRINT_GOMEMLIMIT:-1500MiB} "$root/bin/build-go" --print-only --module arbace --work "$out" "$src" >&2 || return 1
  (cd "$out/mod" && export GOROOT="$goroot" GOTOOLCHAIN=local GOFLAGS= GOWORK=off GO111MODULE=on GOPROXY=off CGO_ENABLED=0 \
     GOCACHE="${JSI_GOCACHE:-${GOCACHE:-$jsi_dir/gocache}}" GOMAXPROCS=${GOMAXPROCS:-4} &&
     "$goroot/bin/go" build -p 2 -trimpath -buildvcs=false -o "$exe.new" ./jsi/) &&
  mv -f "$exe.new" "$exe"
}

# jsi.wasm (doc/js/SPEC.md §16.2, JS8.1): jsi's engine in the page, go/arbace/jsi/web, built for js/wasm from jsi's print
# (jsi_build's, which prints it with jsi's packages: jsi's key covers it) when jsi's key changed, the key linked in
# (main.key, which the page's must equal) and kept beside it in jsi.wasm.key ($JSI_WASM: that module instead)
#
#   jsi_wasm             the module's path
#   jsi_wasm_build       built when jsi's key changed (jsi built first); prints nothing
#   jsi_wasm_link KEY OUT  the same module linked with another key into OUT (a negative control's)

jsi_wasm() { echo "${JSI_WASM:-$jsi_dir/jsi.wasm}"; }

jsi_wasm_link() {
  local goroot; goroot=$(jscorp_goroot)
  [ "$(cat "$jsi_dir/key" 2>/dev/null)" = "$(jsi_key)" ] && [ -d "$jsi_dir/print/mod/jsi/web" ] ||
    { echo "jsi build --wasm: jsi's print is not at jsi's key (JSI_EXE set? bin/jsi build first)" >&2; return 1; }
  (cd "$jsi_dir/print/mod" && export GOROOT="$goroot" GOTOOLCHAIN=local GOFLAGS= GOWORK=off GO111MODULE=on GOPROXY=off \
     CGO_ENABLED=0 GOOS=js GOARCH=wasm GOCACHE="${JSI_GOCACHE:-${GOCACHE:-$jsi_dir/gocache}}" GOMAXPROCS=${GOMAXPROCS:-4} &&
     "$goroot/bin/go" build -p 2 -trimpath -buildvcs=false -ldflags="-X main.key=$1" -o "$2.new" ./jsi/web/) &&
  mv -f "$2.new" "$2"
}

jsi_wasm_build() {
  [ -z "${JSI_WASM:-}" ] || return 0
  local key
  jsi_build || return 1
  key=$(jsi_key)
  if [ -f "$jsi_dir/jsi.wasm" ] && [ "$(cat "$jsi_dir/jsi.wasm.key" 2>/dev/null)" = "$key" ]; then return 0; fi
  # under its own lock (queue 723: two links wrote the same jsi.wasm.new), the key read again once the lock is ours
  ( flock 9
    [ -f "$jsi_dir/jsi.wasm" ] && [ "$(cat "$jsi_dir/jsi.wasm.key" 2>/dev/null)" = "$key" ] && exit 0
    jsi_wasm_link "$key" "$jsi_dir/jsi.wasm" && echo "$key" > "$jsi_dir/jsi.wasm.key" ) 9> "$jsi_dir/jsi.wasm.lock"
}
