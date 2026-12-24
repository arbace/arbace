# bin/repr-mlir eval: mliri, MLIR's programs run at their own level (ML8's foundation; doc/mlir/MLIRI.md, doc/mlir/MLIR-SURVEY.md §7,
# MLS11 (a)). Sourced by bin/repr-mlir with the verb's arguments:
#
#   bin/repr-mlir eval [--record] [--only LIST] [--keep]   the Integration tests of test/mlir/mliri-files.txt (or LIST: paths under
#       mlir/test, one a line) read by repr/mlir, each module's generic print handed to the light driver, which prints it back
#       (the :beside check, with its walk of the ops: the runtime verification's side tables' keys) and runs each RUN line's
#       mlir-runner entry with the pipeline skipped (-generate-runtime-verification's checks from Arbace's side table
#       gen/NAME.rv.tsv); the outputs judged by the tests'
#       own CHECK lines (arbace.filecheck), against test/mlir/eval-results.edn and test/mlir/eval-beside.edn (--record writes them),
#       every non-pass in a class of test/mlir/divergences-eval.edn, the negative controls of test/mlir/controls-eval.edn as they
#       must be; work in .tmp/mliri/eval (--keep: not cleared first)
#   bin/repr-mlir eval run [DRIVER ARGS...] FILE           the driver on one generic print (mliridriver run -e NAME ... FILE)
#   bin/repr-mlir eval build                               the driver built (light: go/arbace/mliri with go/arbace/libm and go/arbace/gomath, x86i's
#       go/arbace/{x86i,emu,crt} and test/mlir/mliri-driver printed by bin/build-go --print-only, built by TamaGo's go), unless current
#   bin/repr-mlir eval --aot [--record] [--only LIST | --essential] [--keep]   m2g, the AOT level (bin/repr-mlir aot; ML10, N6):
#       bin/lib/repr-mlir/aot.bash
#   bin/repr-mlir eval m2g gen|check                       m2g's case table, go/arbace/mliri/m2gcases.ae (bin/lib/repr-mlir/aot.bash)
#   bin/repr-mlir eval passes                              the math passes' IR level (queue 633, D-math): the RUN lines of
#       test/mlir/math-passes.edn's files (Dialect/Math's polynomial-approximation and expand-math) run through
#       arbace.mlir.math-approx and arbace.mlir.math-expand on the shared greedy driver (arbace.mlir.greedy), printed by the
#       asmprinter, judged by their FileCheck lines (arbace.filecheck); the negative controls must fail (test/mlir/math_passes_check.ae)
#
# The driver (MLIRI_EXE names another): .tmp/mliri/mliridriver, keyed by its Go forms' digest and Go's VERSION.
. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
set -euo pipefail
goroot=${ARBACE_GOROOT:-/root/tamago-go}
mliri_dir=$root/.tmp/mliri
mliri_exe=${MLIRI_EXE:-$mliri_dir/mliridriver}
eval_files=$root/test/mlir/mliri-files.txt
eval_results=$root/test/mlir/eval-results.edn
eval_beside=$root/test/mlir/eval-beside.edn
eval_classes=$root/test/mlir/divergences-eval.edn
eval_controls=$root/test/mlir/controls-eval.edn
mlir_test=$mlir_dir/test

mliri_key() {
  { (cd "$root" && find go/arbace/mliri.ae go/arbace/mliri go/arbace/libm.ae go/arbace/libm go/arbace/gomath.ae go/arbace/gomath go/arbace/x86i.ae go/arbace/x86i \
       go/arbace/emu.ae go/arbace/emu go/arbace/crt.ae go/arbace/crt test/mlir/mliri-driver -type f |
       LC_ALL=C sort | xargs sha256sum)
    (. "$root/bin/lib/repr-go-host.bash" && repr_go_printer_key); head -1 "$goroot/VERSION"; } | sha256sum | cut -c1-64
}

# one build at a time under .tmp/mliri/mliri.lock, the key read again once the lock is ours (queue 723: two unlocked builds, each
# beginning with rm -rf .tmp/mliri/print, failed each other's, as rv64i's in GG5's fourth clean run; mlir-full's and mlir-weekly's
# chains both build it)
mliri_current() { [ -x "$mliri_exe" ] && [ -d "$mliri_dir/print/mod" ] && [ "$(cat "$mliri_dir/key" 2>"$TMPDIR/mliri-key.err")" = "$1" ]; }
mliri_build() {
  [ -z "${MLIRI_EXE:-}" ] || return 0
  local key; key=$(mliri_key)
  mliri_current "$key" && return 0
  mkdir -p "$mliri_dir"
  ( flock 9
    mliri_current "$key" && exit 0
    rm -f "$mliri_dir/key"
    mliri_build_locked && echo "$key" > "$mliri_dir/key" ) 9> "$mliri_dir/mliri.lock"
}
mliri_build_locked() {
  local out=$mliri_dir/print src=$mliri_dir/print-root
  rm -rf "$out" "$src"; mkdir -p "$src/go/arbace"
  # x86i with emu and crt (queue 633, N13): llvm.inline_asm's snippets run on x86i (go/arbace/mliri/ops_asm.go)
  ln -s "$root/go/arbace/mliri.ae" "$root/go/arbace/mliri" "$root/go/arbace/libm.ae" "$root/go/arbace/libm" \
    "$root/go/arbace/gomath.ae" "$root/go/arbace/gomath" \
    "$root/go/arbace/x86i.ae" "$root/go/arbace/x86i" "$root/go/arbace/emu.ae" "$root/go/arbace/emu" \
    "$root/go/arbace/crt.ae" "$root/go/arbace/crt" \
    "$root/test/mlir/mliri-driver/go/arbace/mliridriver.ae" "$root/test/mlir/mliri-driver/go/arbace/mliridriver" "$src/go/arbace/" || return 1
  ARBACE_PRINT_GOMEMLIMIT=${ARBACE_PRINT_GOMEMLIMIT:-2500MiB} "$root/bin/build-go" --print-only --module arbace --work "$out" "$src" >&2 || return 1
  (cd "$out/mod" && export GOROOT="$goroot" GOTOOLCHAIN=local GOFLAGS= GOWORK=off GO111MODULE=on GOPROXY=off CGO_ENABLED=0 \
     GOCACHE="${MLIRI_GOCACHE:-${GOCACHE:-$mliri_dir/gocache}}" GOMAXPROCS=${GOMAXPROCS:-4} &&
     "$goroot/bin/go" build -p 2 -trimpath -o "$mliri_exe.new" ./mliridriver/) &&
  mv -f "$mliri_exe.new" "$mliri_exe"
}

mliri_eval() {
  local record=$1 list=$2 keep=$3 work=$mliri_dir/eval id name args
  [ -d "$mlir_test" ] || { echo "repr-mlir eval: $mlir_test missing: bin/repr-mlir corpus src" >&2; return 1; }
  mliri_build
  [ -n "$keep" ] || rm -rf "$work"
  mkdir -p "$work/gen" "$work/out" "$work/rt"
  grep -v '^#' "$list" | sed '/^$/d' > "$work/files.list"
  # from the checkout's root: mlir/linalg-named-ops.edn and mliri's own tests (`@PATH`) are paths in it
  (cd "$root" && arbace_tool -m arbace.mlir.mliri prepare "$work/files.list" "$mlir_test" "$work" "$eval_controls")
  # the driver: each module printed back, each run run (stdout, stderr, the exit status), under a CPU and wall limit each
  while IFS=$'\t' read -r name _; do
    "$mliri_exe" print "$work/gen/$name.mlir" > "$work/rt/$name.mlir" 2> "$work/rt/$name.err" || rm -f "$work/rt/$name.mlir"
    "$mliri_exe" walk "$work/gen/$name.mlir" > "$work/rt/$name.walk" 2>> "$work/rt/$name.err" || rm -f "$work/rt/$name.walk"
  done < <(awk -F'\t' '$3 == "read" {print $1}' "$work/files.tsv")
  # Linalg's YAML ops' table as the driver reads it (the :beside check's)
  if [ -f "$work/linalg-yaml.tsv" ]; then
    "$mliri_exe" linalg-yaml "$work/linalg-yaml.tsv" > "$work/rt/linalg-yaml.tsv" 2> "$work/rt/linalg-yaml.err" || rm -f "$work/rt/linalg-yaml.tsv"
  fi
  # the floats: the driver's semantics table and the conversions of each type of at most 8 bits (the :beside check's)
  "$mliri_exe" semantics > "$work/rt/semantics.tsv" 2> "$work/rt/semantics.err" || rm -f "$work/rt/semantics.tsv"
  for name in $(awk -F'\t' '$5 <= 8 {print $1}' "$work/rt/semantics.tsv" 2>/dev/null); do
    "$mliri_exe" floats "$name" > "$work/rt/floats-$name.tsv" 2> "$work/rt/floats-$name.err" || rm -f "$work/rt/floats-$name.tsv"
  done
  while IFS=$'\t' read -r id name args; do
    local b=$work/out/$(printf '%s' "$id" | tr '/#:' '___') rc=0
    # shellcheck disable=SC2086
    timeout "${MLIRI_TIMEOUT:-60}" "$mliri_exe" run $args "$work/gen/$name.mlir" > "$b.out" 2> "$b.err" || rc=$?
    echo "$rc" > "$b.code"
  done < "$work/runs.tsv"
  (cd "$root" && arbace_tool -m arbace.mlir.mliri judge "$work" "$mlir_test" "$eval_results" "$eval_beside" "$eval_classes" "$eval_controls" "$record")
}

case " $* " in
  *" --aot "*|" m2g "*)
    aot_args=(); for a in "$@"; do [ "$a" = --aot ] || aot_args+=("$a"); done
    # the verb's arguments without --aot (set: sourcing with no arguments would keep this file's)
    set -- "${aot_args[@]}"
    . "$root/bin/lib/repr-mlir/aot.bash"
    return 0 ;;
esac
eval_record= eval_list=$eval_files eval_keep=
case ${1:-} in
  build) mliri_build; echo "$mliri_exe" ;;
  run) shift; mliri_build; exec "$mliri_exe" run "$@" ;;
  passes)
    [ -d "$mlir_test" ] || { echo "repr-mlir eval passes: $mlir_test missing: bin/repr-mlir corpus src" >&2; exit 1; }
    (cd "$root" && arbace_tool -p "$root" -e "(do (load-file \"$root/test/mlir/math_passes_check.ae\") nil)" \
       -e "(mlir.math-passes-check/main \"$mlir_test\")") ;;
  *)
    while [ $# -gt 0 ]; do
      case $1 in
        --record) eval_record=record ;;
        --only) eval_list=$2; shift ;;
        --keep) eval_keep=1 ;;
        *) echo "repr-mlir eval: unknown argument '$1'" >&2; exit 2 ;;
      esac
      shift
    done
    mliri_eval "$eval_record" "$eval_list" "$eval_keep" ;;
esac
