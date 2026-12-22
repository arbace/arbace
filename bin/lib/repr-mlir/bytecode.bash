# bin/repr-mlir bytecode ...: ML7's bytecode verbs (doc/mlir/BYTECODE.md), sourced by bin/repr-mlir with its variables (root, main,
# src, llvm_project, mlir_dir) and the arguments after `bytecode`. Not run on its own.
#
#   bin/repr-mlir bytecode read FILE.mlirbc [-o OUT.ae]   the file's MLIR forms as .ae text, its layer (version, producer, the
#                                               dialects' versions, use-list orders) in the last line; a read error as mlir-opt
#                                               prints it (FILE:0:0: error: ... and the producer's note), exit 1
#   bin/repr-mlir bytecode write IN.ae|IN.mlir [-o OUT.mlirbc] [--version N] [--producer P] [--elide-resource-data]
#                                               the forms written as bytecode (an .ae from read with its layer: the file's own
#                                               version, producer and orders unless given), as mlir-opt -emit-bytecode writes them
#   bin/repr-mlir bytecode roundtrip [--record] [FILE...]   each .mlirbc of the pin's mlir/test (default all 34) read, written back
#                                               byte for byte, its generic print read again to the same forms and that text written
#                                               to the same bytes; the controls of kinds bytes, print and version
#   bin/repr-mlir bytecode td [--record]           mlir/bytecode-builtin.edn, mlir/bytecode-llvm.edn and mlir/bytecode-quant.edn
#                                               regenerated from the pin's BuiltinDialectBytecode.td, LLVMDialectBytecode.td and
#                                               QuantDialectBytecode.td (L4), and mlir/bytecode-props.edn
#                                               (L3: the native properties' bytecode code) from the op records, compared byte
#                                               for byte, each with its negative control (--record writes them)
#   bin/repr-mlir bytecode check [--record] [--version N] [--only REGEX] [--controls FILE] [runs] [samples] [bytecode-tests] [core-tier]
#                                               (default runs samples bytecode-tests; --only: the text corpora's sections whose
#                                               ID it finds, those rows alone recorded; --controls: another controls file)
#                                               runs: the RUN lines of test/Bytecode, test/Dialect/Builtin/Bytecode, the LLVM
#                                               dialect's --verify-roundtrip tests (arbace.repr.mlir.bytecode/llvm-run-files) and
#                                               the pin's other bytecode tests (L3: other-run-files) as lit runs
#                                               them (mlir-opt simulated, FileCheck by arbace.filecheck); the others: each section's
#                                               text written to bytecode and read back to the same normal form and written again to
#                                               the same bytes (core-tier: test/mlir/corpus-tier.tsv's sections with no
#                                               expected diagnostic; --version N: at N)
#
# Rows against test/mlir/bytecode-results.edn (--record rewrites the run's kinds of rows), every non-pass in a class of
# test/mlir/divergences-bytecode.edn, the negative controls of test/mlir/controls-bytecode.edn failing and their checks passing.
# REPR_MLIR_THREADS (default 4): the files or sections judged at once in the one process.
. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
bc_verb=${1:-}; [ $# -gt 0 ] && shift
bc_threads=${REPR_MLIR_THREADS:-4}
export ARBACE_ROOT=$root
bc_tool() { arbace_tool -m arbace.repr.mlir.bytecode "$@" --mlir "$mlir_dir" --threads "$bc_threads"; }
case $bc_verb in
  read|write) bc_tool "$bc_verb" "$@" ;;
  td)
    # mlir/bytecode-builtin.edn, -llvm.edn and -quant.edn regenerated from the pin's BuiltinDialectBytecode.td, LLVMDialectBytecode.td
    # and QuantDialectBytecode.td (L4)
    # and compared byte for byte (--record writes them), with their negative controls: a copy with one code changed must not
    # pass; then mlir/bytecode-props.edn (L3)
    bc_td() { arbace_tool -m arbace.repr.mlir.bytecode-td "$@"; }
    for bc_d in builtin llvm quant; do
      if [ "${1:-}" = --record ]; then
        bc_td table "$mlir_dir/include" "$root/mlir/bytecode-$bc_d.edn" "$bc_d"
      else
        bc_td check "$mlir_dir/include" "$root/mlir/bytecode-$bc_d.edn" "$bc_d" || exit 1
        mkdir -p "$root/.tmp/repr-mlir/bytecode"
        sed '0,/:index 1 /s//:index 9 /' "$root/mlir/bytecode-$bc_d.edn" > "$root/.tmp/repr-mlir/bytecode/td-control.edn"
        if bc_td check "$mlir_dir/include" "$root/.tmp/repr-mlir/bytecode/td-control.edn" "$bc_d" >/dev/null; then
          echo "FAIL: control: the $bc_d table checked against a copy with one code changed passes"; exit 1
        fi
        echo "control: the $bc_d table against a copy with one code changed fails, as it must"
      fi
    done
    # mlir/bytecode-props.edn (L3): the native properties' bytecode code from the op records; its control a copy with one
    # property's name changed
    bc_test=$mlir_dir/test/lib/Dialect/Test
    if [ "${1:-}" = --record ]; then
      bc_td props "$mlir_dir/include" "$bc_test" "$root/mlir/bytecode-props.edn"
    else
      bc_td props-check "$mlir_dir/include" "$bc_test" "$root/mlir/bytecode-props.edn" || exit 1
      sed '0,/:name "overflowFlags"/s//:name "overflowFlag"/' "$root/mlir/bytecode-props.edn" > "$root/.tmp/repr-mlir/bytecode/td-control.edn"
      if bc_td props-check "$mlir_dir/include" "$bc_test" "$root/.tmp/repr-mlir/bytecode/td-control.edn" >/dev/null; then
        echo "FAIL: control: the properties table checked against a copy with one name changed passes"; exit 1
      fi
      echo "control: the properties table against a copy with one name changed fails, as it must"
    fi ;;
  roundtrip) [ -d "$mlir_dir/test" ] || { echo "repr-mlir bytecode: $mlir_dir/test missing" >&2; exit 1; }
             bc_tool roundtrip "$@" ;;
  check)
    [ -d "$mlir_dir/test" ] || { echo "repr-mlir bytecode: $mlir_dir/test missing" >&2; exit 1; }
    bc_flags=() bc_parts=() bc_version=()
    while [ $# -gt 0 ]; do
      case $1 in
        --record|--trace) bc_flags+=("$1"); shift ;;
        --version) bc_version=(--version "$2"); shift 2 ;;
        --only) bc_flags+=(--only "$2"); shift 2 ;;
        --controls) bc_flags+=(--controls "$2"); shift 2 ;;
        runs|samples|bytecode-tests|core-tier) bc_parts+=("$1"); shift ;;
        *) echo "repr-mlir bytecode check: unknown argument $1" >&2; exit 2 ;;
      esac
    done
    [ ${#bc_parts[@]} -gt 0 ] || bc_parts=(runs samples bytecode-tests)
    bc_fails=0
    for bc_part in "${bc_parts[@]}"; do
      echo "== bytecode check $bc_part"
      case $bc_part in
        runs) bc_tool runs "${bc_flags[@]}" || bc_fails=$((bc_fails + 1)) ;;
        core-tier)
          mkdir -p "$root/.tmp/repr-mlir/bytecode"
          # the sections mlir-opt takes as input: those with no expected-* directive (an expected diagnostic's input is invalid
          # IR, or the pass's own error: the read level judges those)
          awk -F'\t' -v t="$mlir_dir/test" 'NR > 1 && $8 == 0 { printf "%s#%s\t%s/%s\t%s\t%s\n", $1, $2, t, $1, $4, $5 }' \
            "$root/test/mlir/corpus-tier.tsv" > "$root/.tmp/repr-mlir/bytecode/core-tier.tsv"
          # in parts, one process each (each about 2 GB at its peak), unless --only names the sections
          # (a here-string: printf writes one argument a write into a pipe, and grep -q's exit on an --only before the last flag
          # broke it under pipefail)
          if grep -qx -- --only <<< "$(printf '%s\n' "${bc_flags[@]}")"; then
            bc_tool text core-tier --list "$root/.tmp/repr-mlir/bytecode/core-tier.tsv" "${bc_version[@]}" "${bc_flags[@]}" \
              || bc_fails=$((bc_fails + 1))
          else
            for bc_group in '(IR|Bytecode|Dialect/(Builtin|Complex|ControlFlow|Func|Index|LLVM|UB|Math|Arith))/' \
                            'Dialect/(Affine|Bufferization|MemRef)/' 'Dialect/(SCF|Tensor)/' 'Dialect/Vector/' 'Dialect/Linalg/' \
                            'Dialect/LLVMIR/' 'Target/LLVMIR/'; do
              bc_tool text core-tier --list "$root/.tmp/repr-mlir/bytecode/core-tier.tsv" "${bc_version[@]}" "${bc_flags[@]}" \
                --only "^core-tier/$bc_group" || bc_fails=$((bc_fails + 1))
            done
          fi ;;
        *) bc_tool text "$bc_part" "${bc_version[@]}" "${bc_flags[@]}" || bc_fails=$((bc_fails + 1)) ;;
      esac
    done
    [ $bc_fails -eq 0 ] || { echo "repr-mlir bytecode check: $bc_fails part(s) failed" >&2; exit 1; } ;;
  ""|-h|--help|help) sed -n '2,/^bc_verb=/p' "$root/bin/lib/repr-mlir/bytecode.bash" | sed '$d' | sed 's/^# \{0,1\}//' ;;
  *) echo "repr-mlir bytecode: unknown verb '$bc_verb' (read, write, roundtrip, check)" >&2; exit 2 ;;
esac
