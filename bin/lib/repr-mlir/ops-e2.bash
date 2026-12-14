# bin/repr-mlir ops-test-e2: track E2's unit cases (queue 633, ML4; doc/mlir/OPS-E2.md), sourced by bin/repr-mlir with its
# variables (root, main, src, llvm_project, mlir_dir) and the verb's arguments. Not run on its own.
#
#   bin/repr-mlir ops-test-e2   test/mlir/ops_e2.ae: sections in the custom syntax of the ops E2 ports (scf's, affine's,
#                               linalg's C++ parsers and printers) read and judged by the read level's judges (:full byte for
#                               byte, the .ae, the generic and the canonical prints read again), the regions linalg's parsers
#                               build against their expected forms, the parsers' diagnostics against MLIR's messages, and the
#                               negative controls of test/mlir/controls-ops-e2.edn (each must fail); a case that needs another
#                               track's part not there is left, and said so
. "${BASH_SOURCE[0]%/*}/../root-guard.bash" && arbace_root_guard || return 1 # queue 638: refuses a $root that is not the checkout
cd "$root" || exit 1
arbace_tool -e "(do (load-file \"$root/test/mlir/ops_e2.ae\") nil)" -e "(mlir.ops-e2/main \"$mlir_dir/test\")"
