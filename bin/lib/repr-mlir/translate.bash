# bin/repr-mlir translate: ML9, the llvm dialect translated to LLVM IR (queue 633, track Q; doc/mlir/TRANSLATE.md), sourced by
# bin/repr-mlir with its variables (root, main, src, llvm_project, mlir_dir) and the verb's arguments. Not run on its own.
#
#   bin/repr-mlir translate FILE [--split-input-file]
#       mlir-translate -mlir-to-llvmir on FILE (arbace.mlir.llvm.tool: the reader, arbace.mlir.llvm, repr/llvm's print): the
#       LLVM IR on stdout, a chunk's error on stderr (status 1), a construct the port does not take yet refused (status 3)
#   bin/repr-mlir translate check [--record] [--only FILE,...] [--part K/N --save OUT] [--judge OUT...] [--no-files]
#                                 [--no-controls] [--outputs DIR]
#       test/Target/LLVMIR's files whose RUN lines pipe `mlir-translate -mlir-to-llvmir %s` into FileCheck: each section judged
#       by its own CHECK lines and each file by lit (arbace.mlir.lit, the translation as mlir-translate), against
#       test/mlir/translate-results.edn (--record writes it), every non-pass in a class of test/mlir/divergences-translate.edn,
#       the negative controls of test/mlir/controls-translate.edn; --part K/N --save OUT runs one part of the files into OUT,
#       --judge OUT... judges (and with --record records) the parts together
#   bin/repr-mlir translate intrinsics [--record]
#       mlir/llvm-intrinsics.edn (the intrinsic ops' builders and the intrinsics' attributes, arbace.mlir.llvm.intrinsics-td) made
#       again from the pin's mlir/include and llvm/include/llvm/IR/Intrinsics*.td and compared byte for byte, with its negative
#       control, a copy with one intrinsic's memory effects changed (--record writes it); REPR_MLIR_LLVM_INCLUDE names another
#       llvm/include
#   bin/repr-mlir translate omp-runtime [--record]
#       mlir/omp-runtime.edn (the OpenMP runtime's structs, functions with their attributes and enums, arbace.mlir.llvm.omp-kinds)
#       made again from the pin's llvm/include/llvm/Frontend/OpenMP/OMPKinds.def and llvm/IR/Attributes.td and compared byte for
#       byte, with its negative control, a copy with __kmpc_barrier's convergent dropped (--record writes it);
#       REPR_MLIR_LLVM_INCLUDE names another llvm/include
. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
caller=$PWD
cd "$root" || exit 1
case ${1:-} in
  check)
    shift
    tc_args=""
    for a in "$@"; do tc_args="$tc_args \"${a//\"/\\\"}\""; done
    ARBACE_ROOT=$root arbace_tool -e "(do (load-file \"$root/test/mlir/translate_check.ae\") nil)" -e "(mlir.translate-check/main \"$mlir_dir\"$tc_args)"
    ;;
  intrinsics)
    shift
    li=${REPR_MLIR_LLVM_INCLUDE:-$llvm_project/llvm/include}
    [ -f "$li/llvm/IR/Intrinsics.td" ] ||
      { echo "repr-mlir translate intrinsics: no $li/llvm/IR/Intrinsics.td (the pinned sources: bin/repr-mlir corpus src)" >&2; exit 2; }
    if [ "${1:-}" = --record ]; then
      ARBACE_ROOT=$root arbace_tool -m arbace.mlir.llvm.intrinsics-td table "$mlir_dir/include" "$li" "$root/mlir/llvm-intrinsics.edn"
    else
      mkdir -p "$root/.tmp/repr-mlir/translate"
      sed '0,/:memory 3,/s//:memory 2,/' "$root/mlir/llvm-intrinsics.edn" > "$root/.tmp/repr-mlir/translate/intrinsics-control.edn"
      ARBACE_ROOT=$root arbace_tool -m arbace.mlir.llvm.intrinsics-td check "$mlir_dir/include" "$li" "$root/mlir/llvm-intrinsics.edn" \
        "$root/.tmp/repr-mlir/translate/intrinsics-control.edn"
    fi
    ;;
  omp-runtime)
    shift
    li=${REPR_MLIR_LLVM_INCLUDE:-$llvm_project/llvm/include}
    def=$li/llvm/Frontend/OpenMP/OMPKinds.def
    [ -f "$def" ] && [ -f "$li/llvm/IR/Attributes.td" ] ||
      { echo "repr-mlir translate omp-runtime: no $def or $li/llvm/IR/Attributes.td (the pinned sources: bin/repr-mlir corpus src)" >&2; exit 2; }
    if [ "${1:-}" = --record ]; then
      ARBACE_ROOT=$root arbace_tool -m arbace.mlir.llvm.omp-kinds table "$def" "$li/llvm/IR/Attributes.td" "$root/mlir/omp-runtime.edn"
    else
      mkdir -p "$root/.tmp/repr-mlir/translate"
      sed '0,/\["__kmpc_barrier" {:fn-attrs \[:nounwind :convergent\]/s//["__kmpc_barrier" {:fn-attrs [:nounwind]/' \
        "$root/mlir/omp-runtime.edn" > "$root/.tmp/repr-mlir/translate/omp-runtime-control.edn"
      ARBACE_ROOT=$root arbace_tool -m arbace.mlir.llvm.omp-kinds check "$def" "$li/llvm/IR/Attributes.td" "$root/mlir/omp-runtime.edn" \
        "$root/.tmp/repr-mlir/translate/omp-runtime-control.edn"
    fi
    ;;
  ""|-h|--help)
    sed -n '4,23p' "$root/bin/lib/repr-mlir/translate.bash" | sed 's/^# \{0,1\}//'
    ;;
  *)
    file=$1; shift
    tr_args="\"mlir-translate\" \"-mlir-to-llvmir\""
    for a in "$@"; do tr_args="$tr_args \"${a//\"/\\\"}\""; done
    case $file in /*) abs=$file ;; *) abs=$caller/$file ;; esac
    arbace_tool -e "(require 'arbace.mlir.llvm.tool)" -e "(let [r (try (arbace.mlir.llvm.tool/mlir-translate {:cwd \"$caller\"} [$tr_args \"$abs\"])
                     (catch arbace.lang.ExceptionInfo e (binding [*out* *err*] (println (str \"refused: \" (ex-message e)))) (System/exit 3)))]
        (.write System/out ^bytes (:stdout r)) (.flush System/out)
        (.write System/err ^bytes (:stderr r)) (.flush System/err)
        (System/exit (:exit r)))"
    ;;
esac
