# bin/repr-mlir runner: ML9's last exit item, MLIR's test/mlir-runner programs (queue 633, R2; doc/mlir/RUNNER.md), sourced by
# bin/repr-mlir with its variables (root, main, src, llvm_project, mlir_dir) and the verb's arguments. Not run on its own.
#
#   bin/repr-mlir runner FILE [OPTION...]
#       Arbace's mlir-runner on a module in the llvm dialect (arbace.mlir.runner: JitRunner's checks, the wrapper main with ORC's
#       constructors and destructors, Q's translation to LLVM IR, llvmi's lowering to C, run by ci with the runner utilities
#       arbace/mlir/runner/{utils,jit}.c.ae): the program's output, its status; an option of the JIT's own refused (status 3)
#   bin/repr-mlir runner check [--record] [--only FILE,...] [--no-controls]
#       test/mlir/runner-files.txt's files (mlir/test/mlir-runner's programs but the five async ones eval runs): each RUN line's
#       mlir-runner run, a module in the llvm dialect on Arbace's mlir-runner (llvmi), any other at its own level on mliri
#       (eval's harness: arbace.mlir.mliri's prepare, its driver), judged by the file's own CHECK lines (arbace.filecheck) and
#       lit's status, against test/mlir/runner-results.edn (--record writes it), every non-pass in a class of
#       test/mlir/divergences-runner.edn, the controls of test/mlir/controls-runner.edn; work in .tmp/mlir-runner
caller=$PWD
cd "$root" || exit 1
runner_work=$root/.tmp/mlir-runner

# runner_ci WORKDIR OUT: the prepared run in WORKDIR (run.c, utils.c, jit.c) run by ci: OUT.out, OUT.err, OUT.code
runner_ci() {
  local d=$1 o=$2 rc=0
  timeout "${RUNNER_TIMEOUT:-300}" "$root/bin/ci" run "$d/run.c" "$d/utils.c" "$d/jit.c" > "$o.out" 2> "$o.err" || rc=$?
  echo "$rc" > "$o.code"
}

case ${1:-} in
  check)
    shift
    rc_record= rc_only= rc_controls=1
    while [ $# -gt 0 ]; do
      case $1 in
        --record) rc_record=record ;;
        --only) rc_only=$2; shift ;;
        --no-controls) rc_controls= ;;
        *) echo "repr-mlir runner check: unknown argument '$1'" >&2; exit 2 ;;
      esac
      shift
    done
    [ -d "$mlir_dir/test" ] || { echo "repr-mlir runner check: $mlir_dir/test missing: bin/repr-mlir corpus src" >&2; exit 1; }
    rm -rf "$runner_work"; mkdir -p "$runner_work/llvmi" "$runner_work/out" "$runner_work/mliri/gen" "$runner_work/mliri/out"
    # prepare: the files read, their runs planned, the llvm dialect's runs made into C (WORK/llvmi/ID/), the others' handed to
    # mliri's prepare (WORK/mliri/runs.tsv)
    ARBACE_ROOT=$root arbace_tool -p "$root" -e "(do (load-file \"$root/test/mlir/runner_check.ae\") nil)" \
      -e "(mlir.runner-check/main \"prepare\" \"$mlir_dir/test\" \"$runner_work\" \"$rc_only\" \"$rc_controls\")"
    # the llvmi runs: ci, the program's stdout, stderr and status
    while IFS=$'\t' read -r id dir; do
      runner_ci "$dir" "$runner_work/out/$(printf '%s' "$id" | tr '/#:' '___')"
    done < "$runner_work/llvmi/runs.tsv"
    # the mliri runs: eval's driver
    if [ -s "$runner_work/mliri/runs.tsv" ]; then
      . "$root/bin/lib/repr-mlir/eval.bash" build > /dev/null
      while IFS=$'\t' read -r id name args; do
        b=$runner_work/mliri/out/$(printf '%s' "$id" | tr '/#:' '___') rc=0
        # shellcheck disable=SC2086
        timeout "${MLIRI_TIMEOUT:-60}" "$mliri_exe" run $args "$runner_work/mliri/gen/$name.mlir" > "$b.out" 2> "$b.err" || rc=$?
        echo "$rc" > "$b.code"
      done < "$runner_work/mliri/runs.tsv"
    fi
    ARBACE_ROOT=$root arbace_tool -p "$root" -e "(do (load-file \"$root/test/mlir/runner_check.ae\") nil)" \
      -e "(mlir.runner-check/main \"judge\" \"$mlir_dir/test\" \"$runner_work\" \"$rc_only\" \"$rc_controls\" \"$rc_record\")"
    ;;
  ""|-h|--help)
    sed -n '4,18p' "$root/bin/lib/repr-mlir/runner.bash" | sed 's/^# \{0,1\}//'
    ;;
  *)
    file=$1; shift
    case $file in /*) abs=$file ;; *) abs=$caller/$file ;; esac
    d=$(mktemp -d "$TMPDIR/mlir-runner.XXXXXX")
    rc=0; arbace_tool -p "$root" -m arbace.mlir.runner prepare "$abs" "$d" "$@" || rc=$?
    case $rc in
      0) "$root/bin/ci" run "$d/run.c" "$d/utils.c" "$d/jit.c" || rc=$? ;;
      4) cat "$d/result.out"; cat "$d/result.err" >&2; rc=$(cat "$d/result.code") ;;
    esac
    rm -rf "$d"; exit "$rc"
    ;;
esac
