# jsi, the JavaScript crop's driver (doc/js/SPEC.md §7; JS1, queue 658): its Go forms (go/arbace/js, the front end, and
# go/arbace/jsi, the command) printed by bin/build-go into a module and built by TamaGo's go alone, not into Arbace's
# executable (as mliri's driver is, bin/lib/repr-mlir/eval.bash). Sourced by bin/repr-js's verbs after corpora.bash. Defines:
#
#   jsi_key     the SHA-256 of the forms and Go's VERSION
#   jsi_build   .tmp/repr-js/jsi/jsi built when its key changed ($JSI_EXE: that executable instead); prints nothing
#   jsi_exe     the executable's path
#
# Memory: the print about 1 GB, go build about 1 GB, one at a time; about 40 s cold, nothing when the key is unchanged.

jsi_dir=$root/.tmp/repr-js/jsi

jsi_exe() { echo "${JSI_EXE:-$jsi_dir/jsi}"; }

jsi_key() {
  local goroot; goroot=$(jscorp_goroot)
  { (cd "$root" && find go/arbace/js.ae go/arbace/js go/arbace/jsi.ae go/arbace/jsi -type f | LC_ALL=C sort | xargs sha256sum)
    head -1 "$goroot/VERSION"; } | sha256sum | cut -c1-64
}

jsi_build() {
  [ -z "${JSI_EXE:-}" ] || return 0
  local key goroot out=$jsi_dir/print src=$jsi_dir/print-root exe=$jsi_dir/jsi
  goroot=$(jscorp_goroot)
  key=$(jsi_key)
  if [ -x "$exe" ] && [ "$(cat "$jsi_dir/key" 2>/dev/null)" = "$key" ]; then return 0; fi
  rm -rf "$out" "$src"; mkdir -p "$src/go/arbace"
  ln -s "$root/go/arbace/js.ae" "$root/go/arbace/js" "$root/go/arbace/jsi.ae" "$root/go/arbace/jsi" "$src/go/arbace/"
  ARBACE_PRINT_GOMEMLIMIT=${ARBACE_PRINT_GOMEMLIMIT:-1500MiB} "$root/bin/build-go" --print-only --module arbace --work "$out" "$src" >&2
  (cd "$out/mod" && export GOROOT="$goroot" GOTOOLCHAIN=local GOFLAGS= GOWORK=off GO111MODULE=on GOPROXY=off CGO_ENABLED=0 \
     GOCACHE="${JSI_GOCACHE:-${GOCACHE:-$jsi_dir/gocache}}" GOMAXPROCS=${GOMAXPROCS:-4} &&
     "$goroot/bin/go" build -p 2 -trimpath -o "$exe.new" ./jsi/)
  mv -f "$exe.new" "$exe"
  echo "$key" > "$jsi_dir/key"
}
