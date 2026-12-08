# bin/repr-mlir synth: MLIR's synthetic corpus (ML8's last deliverable; doc/mlir/SYNTH.md, doc/mlir/MLIR-SURVEY.md §7.5, MLS10 (a)).
# Sourced by bin/repr-mlir with the verb's arguments:
#
#   bin/repr-mlir synth gen [--check]     the corpus test/mlir/synth/FAMILY/*.mlir written by its generator (arbace.mlir.synth on the
#       tools' host: every program's CHECK lines computed from the ops' definitions at llvmorg-23.1.5, not from a run); --check:
#       written into .tmp/mlir-synth/gen and compared with the committed corpus byte for byte, nothing written in the tree
#   bin/repr-mlir synth eval [--record]   every program read by repr/mlir, its generic print run by mliri's light driver (as
#       bin/repr-mlir eval runs the Integration programs: arbace.mlir.mliri's prepare, `mliridriver run`), judged by its CHECK lines
#       (arbace.filecheck, --match-full-lines) and its exit status, against test/mlir/synth-results.edn (--record writes it), every
#       non-pass in a class of test/mlir/divergences-synth.edn, the negative controls of test/mlir/controls-synth.edn as they must be
#       (the broken rules' corpora generated into the work directory); work in .tmp/mlir-synth/eval
#
# The driver: bin/repr-mlir eval build's (MLIRI_EXE names another).
set -euo pipefail
synth_dir=$root/test/mlir/synth
synth_results=$root/test/mlir/synth-results.edn
synth_classes=$root/test/mlir/divergences-synth.edn
synth_controls=$root/test/mlir/controls-synth.edn
synth_work=$root/.tmp/mlir-synth

synth_gen() {
  local out
  if [ "${1:-}" = check ]; then
    out=$synth_work/gen
    rm -rf "$out"; mkdir -p "$out"
    (cd "$root" && arbace_tool -m arbace.mlir.synth gen "$out")
    if diff -r -q "$synth_dir" "$out" > "$synth_work/gen.diff" 2>&1; then
      echo "synth gen --check: the committed corpus is the generator's, byte for byte ($(wc -l < "$out/files.txt") programs)"
    else
      echo "synth gen --check: the committed corpus differs from the generator's ($(wc -l < "$synth_work/gen.diff") files):" >&2
      head -20 "$synth_work/gen.diff" >&2
      return 1
    fi
  else
    # the families' directories and the list made afresh
    find "$synth_dir" -mindepth 1 -maxdepth 1 \( -type d -o -name files.txt \) -exec rm -rf {} + 2>/dev/null || true
    mkdir -p "$synth_dir"
    (cd "$root" && arbace_tool -m arbace.mlir.synth gen "$synth_dir")
  fi
}

synth_eval() {
  local record=$1 work=$synth_work/eval exe id name args rule
  exe=$("$root/bin/repr-mlir" eval build)
  rm -rf "$work"; mkdir -p "$work/gen" "$work/out" "$work/broken"
  (cd "$root" && arbace_tool -m arbace.mlir.synth list "$synth_dir" "$work/files.list")
  # read by repr/mlir, the generic prints and the runs planned by mliri's harness (no Integration source: the programs are the
  # checkout's, `@test/mlir/synth/...`; no controls of mliri's)
  (cd "$root" && arbace_tool -m arbace.mlir.mliri prepare "$work/files.list" "$work/no-src" "$work" "$work/no-controls.edn")
  while IFS=$'\t' read -r id name args; do
    local b=$work/out/$(printf '%s' "$id" | tr '/#:' '___') rc=0
    # shellcheck disable=SC2086
    timeout "${MLIRI_TIMEOUT:-60}" "$exe" run $args "$work/gen/$name.mlir" < /dev/null > "$b.out" 2> "$b.err" || rc=$?
    echo "$rc" > "$b.code"
  done < "$work/runs.tsv"
  # the negative controls' broken generator rules
  for rule in $(sed -n 's/.*:kind :broken-rule.*:rule :\([a-z0-9-]*\).*/\1/p' "$synth_controls" | sort -u); do
    (cd "$root" && arbace_tool -m arbace.mlir.synth broken "$rule" "$work/broken/$rule") > "$work/broken/$rule.log"
  done
  (cd "$root" && arbace_tool -m arbace.mlir.synth judge "$work" "$synth_results" "$synth_classes" "$synth_controls" "$record")
}

case ${1:-} in
  gen)
    shift
    case ${1:-} in
      --check) synth_gen check ;;
      "") synth_gen ;;
      *) echo "repr-mlir synth gen: unknown argument '$1'" >&2; exit 2 ;;
    esac ;;
  eval)
    shift
    synth_record=
    while [ $# -gt 0 ]; do
      case $1 in
        --record) synth_record=record ;;
        *) echo "repr-mlir synth eval: unknown argument '$1'" >&2; exit 2 ;;
      esac
      shift
    done
    synth_eval "$synth_record" ;;
  *) echo "repr-mlir synth: gen [--check] | eval [--record]" >&2; exit 2 ;;
esac
