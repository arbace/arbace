// mlir-verify-road-1224's fixture (Arbace's own, LICENSE.md): func.return before the block's last operation
// mlir-opt, by reading its source at llvmorg-23.1.5 (no mlir-opt here): error 10:3: 'func.return' op must be the last operation in the parent block (mlir/lib/IR/Operation.cpp:1193, OpTrait::impl::verifyIsTerminator)
// RUN: mlir-opt %s -test-lower-to-llvm | \
// RUN: mlir-runner -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s
// CHECK: mlir-opt refuses this module
func.func @main() {
  %c = arith.constant 7 : i64
  return
  vector.print %c : i64
}
