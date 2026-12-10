# bin/repr-mlir ops-test-p: track P's unit cases (queue 633, ML7's print cell; doc/mlir/OPS-P.md), sourced by bin/repr-mlir with
# its variables (root, main, src, llvm_project, mlir_dir) and the verb's arguments. Not run on its own.
#
#   bin/repr-mlir ops-test-p    test/mlir/ops_p.ae: sections in the C++ custom syntax of the ops P ports (the test dialect's,
#                               PDL's, SMT's, WasmSSA's, TOSA's, OpenMP's loop transformations, AMDGPU's, MLProgram's,
#                               SparseTensor's, Shape's, Async's and SPIR-V's parsers and printers) read and judged by the read
#                               level's judges (:full byte for byte, the .ae, the generic and the canonical prints read again),
#                               the generic texts' forms where given, the parsers' diagnostics against MLIR's messages, and the
#                               negative controls of test/mlir/controls-ops-p.edn (each must fail)
. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
cd "$root" || exit 1
arbace_tool -e "(do (load-file \"$root/test/mlir/ops_p.ae\") nil)" -e "(mlir.ops-p/main \"$mlir_dir/test\")"
