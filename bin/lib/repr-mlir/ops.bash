# bin/repr-mlir ops-test: track E1's unit cases (queue 633, ML4; doc/mlir/OPS-E1.md), sourced by bin/repr-mlir with its variables
# (root, main, src, llvm_project, mlir_dir) and the verb's arguments. Not run on its own.
#
#   bin/repr-mlir ops-test     test/mlir/ops_e1.ae: sections in the custom syntax of the ops E1 ports (func.func, builtin.module,
#                              llvm's, memref's, vector's, bufferization's, arith.select; since E1b transform's, gpu's, omp's,
#                              nvvm's mma ops, rocdl's cache policies, test.region_if) read and judged by the read level's
#                              judges (:full byte for byte, the .ae, the generic and the canonical prints read again), the parsers'
#                              diagnostics against MLIR's messages, the registrations' :verify against the C++ verifiers'
#                              messages, and the negative controls of test/mlir/controls-ops-e1.edn
#                              (each must fail); a case whose op needs another track's port not loaded is left, and said so
. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
cd "$root" || exit 1
arbace_tool -e "(do (load-file \"$root/test/mlir/ops_e1.ae\") nil)" -e "(mlir.ops-e1/main)"
