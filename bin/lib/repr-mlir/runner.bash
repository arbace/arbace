# bin/repr-mlir runner: ML9's last exit item, MLIR's test/mlir-runner programs (queue 633, R2; doc/mlir/RUNNER.md), sourced by
# bin/repr-mlir with its variables (root, main, src, llvm_project, mlir_dir) and the verb's arguments. Not run on its own.
#
#   bin/repr-mlir runner FILE [OPTION...]
#       Arbace's mlir-runner on a module in the llvm dialect (arbace.mlir.runner: JitRunner's checks, the wrapper main with ORC's
#       constructors and destructors, Q's translation to LLVM IR, llvmi's lowering to C, run by ci with the runner utilities
#       arbace/mlir/runner/{utils,jit}.c.ae): the program's output, its status; an option of the JIT's own refused (status 3);
#       -dump-object-file writes the module's object as Arbace compiles it, Go's (633-D26 (a); doc/mlir/RUNNER.md, "The object
#       file"): the run's C translated by cf2g, its package's archive built by TamaGo's go, at -object-filename or FILE.o
#   bin/repr-mlir runner check [--record] [--only FILE,...] [--no-controls]
#       test/mlir/runner-files.txt's files (mlir/test/mlir-runner's programs but the five async ones eval runs): each RUN line's
#       mlir-runner run, a module in the llvm dialect on Arbace's mlir-runner (llvmi), any other at its own level on mliri
#       (eval's harness: arbace.mlir.mliri's prepare, its driver), judged by the file's own CHECK lines (arbace.filecheck) and
#       lit's status, against test/mlir/runner-results.edn (--record writes it), every non-pass in a class of
#       test/mlir/divergences-runner.edn, the controls of test/mlir/controls-runner.edn; work in .tmp/mlir-runner
. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
caller=$PWD
cd "$root" || exit 1
runner_work=$root/.tmp/mlir-runner

# runner_ci WORKDIR OUT: the prepared run in WORKDIR (run.c, utils.c, jit.c) run by ci: OUT.out, OUT.err, OUT.code
runner_ci() {
  local d=$1 o=$2 rc=0
  # (unbound, as the JIT links: c-words-1224's bin/ci run binds the link's rule of an unresolved name, CI_RUN_LINK_ID)
  CI_RUN_LINK_ID= timeout "${RUNNER_TIMEOUT:-300}" "$root/bin/ci" run "$d/run.c" "$d/utils.c" "$d/jit.c" > "$o.out" 2> "$o.err" || rc=$?
  echo "$rc" > "$o.code"
}

# runner_object WORKDIR OBJ [OUT]: -dump-object-file (JitRunner.cpp:211-214, ExecutionEngine::dumpToObjectFile; 633-D26 (a), the
# user 2026-12-09): the module's object as Arbace compiles it, Go's. The prepared run's C (run.c with the runner's units, as the
# JIT links the module with its -shared-libs) linked with musl's forms into its node program (bin/ci nodes), translated by cf2g
# into the Go package arbace/progs/mlirobj (arbace.c.cf2g translate) over go/arbace/ci and go/arbace/crt (bin/ci cirun-build's
# printed packages), and compiled by TamaGo's go: the package's archive (go's object file: __.PKGDEF and _go_.o) written to OBJ.
# With OUT, a main calling the package is linked and run, the program the object holds: OUT.aot.out, .err, .code (a step that
# fails gives its log as .err and status 1). Work in WORKDIR/obj.
runner_object() {
  local d=$1 obj=$2 o=${3:-} w=$1/obj rc=0 go=${ARBACE_GOROOT:-/root/tamago-go}/bin/go
  rm -rf "$w"; mkdir -p "$w/mod/progs/mlirobj" "$w/mod/runmain"
  fail() { cat "$w/log" > "$o.aot.err" 2>/dev/null; : > "$o.aot.out"; echo 1 > "$o.aot.code"; }
  {
    "$root/bin/ci" nodes --host-natives -o "$w/prog.nodes" "$d/run.c" "$d/utils.c" "$d/jit.c" \
    && "$root/bin/ci" cirun-build --ensure \
    && arbace_tool -m arbace.c.cf2g translate "$w/prog.nodes" "$w/mod/progs/mlirobj" mlirobj arbace/progs/mlirobj
  } > "$w/log" 2>&1 || { [ -z "$o" ] || fail; cat "$w/log" >&2; return 1; }
  # .tmp/ci/go read under cirun-build's lock, shared (bin/lib/atomic-build.bash; no caller holds a builder's lock)
  . "$root/bin/lib/atomic-build.bash" && ab_read "$root/.tmp/ci/build.lock" repr-mlir cp -r "$root/.tmp/ci/go/ci" "$root/.tmp/ci/go/crt" "$root/.tmp/ci/go/emu" "$root/.tmp/ci/go/x86i" "$root/.tmp/ci/go/cix86" "$w/mod/" || return 1
  printf 'module arbace\n\ngo 1.27\n' > "$w/mod/go.mod"
  printf 'package main\n\nimport (\n\t"os"\n\n\t"arbace/progs/mlirobj"\n)\n\nfunc main() { mlirobj.Main(os.Args[1:]) }\n' > "$w/mod/runmain/main.go"
  mkdir -p "$(dirname "$obj")"
  (cd "$w/mod" && GOROOT=${ARBACE_GOROOT:-/root/tamago-go} GOTOOLCHAIN=local GOFLAGS=-mod=mod GOWORK=off GOPROXY=off CGO_ENABLED=0 \
     "$go" build -trimpath -o "$obj" ./progs/mlirobj) >> "$w/log" 2>&1 || { [ -z "$o" ] || fail; cat "$w/log" >&2; return 1; }
  [ -n "$o" ] || return 0
  (cd "$w/mod" && GOROOT=${ARBACE_GOROOT:-/root/tamago-go} GOTOOLCHAIN=local GOFLAGS=-mod=mod GOWORK=off GOPROXY=off CGO_ENABLED=0 \
     "$go" build -trimpath -o "$w/prog" ./runmain) >> "$w/log" 2>&1 || { fail; return 1; }
  timeout "${RUNNER_TIMEOUT:-300}" "$w/prog" > "$o.aot.out" 2> "$o.aot.err" || rc=$?
  echo "$rc" > "$o.aot.code"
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
    while IFS=$'\t' read -r id dir obj; do
      runner_ci "$dir" "$runner_work/out/$(printf '%s' "$id" | tr '/#:' '___')"
      [ -z "$obj" ] || runner_object "$dir" "$obj" "$runner_work/out/$(printf '%s' "$id" | tr '/#:' '___')" < /dev/null || true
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
    sed -n '4,13p' "$root/bin/lib/repr-mlir/runner.bash" | sed 's/^# \{0,1\}//'
    ;;
  *)
    file=$1; shift
    case $file in /*) abs=$file ;; *) abs=$caller/$file ;; esac
    d=$(mktemp -d "$TMPDIR/mlir-runner.XXXXXX")
    rc=0; arbace_tool -p "$root" -m arbace.mlir.runner prepare "$abs" "$d" "$@" || rc=$?
    case $rc in
      0) if [ -f "$d/object" ]; then
           obj=$(cat "$d/object"); case $obj in /*) ;; *) obj=$caller/$obj ;; esac
           runner_object "$d" "$obj" || { rm -rf "$d"; exit 1; }
         fi
         CI_RUN_LINK_ID= "$root/bin/ci" run "$d/run.c" "$d/utils.c" "$d/jit.c" || rc=$? ;;
      4) cat "$d/result.out"; cat "$d/result.err" >&2; rc=$(cat "$d/result.code") ;;
    esac
    rm -rf "$d"; exit "$rc"
    ;;
esac
