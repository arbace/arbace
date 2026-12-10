# bin/repr-mlir print-check: ML7's canonical printer judged by the parse-and-print files' own CHECK lines (queue 633, track
# E2b; doc/mlir/ASMPRINTER.md), sourced by bin/repr-mlir with its variables (root, main, src, llvm_project, mlir_dir) and the
# verb's arguments. Not run on its own.
#
#   bin/repr-mlir print-check [--record] [--only ID,...] [--no-controls] [--logs DIR]
#       the corpus's parse-and-print files (test/mlir/corpus-files.tsv, kind parse-print: RUN lines of mlir-opt with no pass
#       named) run through arbace.mlir.lit with arbace.repr.mlir.asmprinter as mlir-opt and arbace.filecheck as FileCheck, each
#       file's lit verdict against test/mlir/print-results.edn (--record writes it), every non-pass in a class of
#       test/mlir/divergences-print.edn, and the negative controls of test/mlir/controls-print.edn (each must fail: a file's
#       output against another file's CHECK lines, the printer with one of its rules broken); logs of the non-passes in
#       .tmp/mlir-print-check/logs/
. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
cd "$root" || exit 1
pc_args=""
for a in "$@"; do pc_args="$pc_args \"${a//\"/\\\"}\""; done
ARBACE_ROOT=$root arbace_tool -e "(do (load-file \"$root/test/mlir/print_check.ae\") nil)" -e "(mlir.print-check/main \"$mlir_dir\"$pc_args)"
