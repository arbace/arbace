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
caller=$PWD
cd "$root" || exit 1
case ${1:-} in
  check)
    shift
    tc_args=""
    for a in "$@"; do tc_args="$tc_args \"${a//\"/\\\"}\""; done
    ARBACE_ROOT=$root arbace_tool -e "(do (load-file \"$root/test/mlir/translate_check.ae\") nil)" -e "(mlir.translate-check/main \"$mlir_dir\"$tc_args)"
    ;;
  ""|-h|--help)
    sed -n '4,16p' "$root/bin/lib/repr-mlir/translate.bash" | sed 's/^# \{0,1\}//'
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
