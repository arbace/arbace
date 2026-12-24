// mlir-verify-road-1224's fixture (Arbace's own, LICENSE.md): scf.if with results and no else region
// mlir-opt, by reading its source at llvmorg-23.1.5 (no mlir-opt here): error 11:8: 'scf.if' op must have an else block if defining values (mlir/lib/Dialect/SCF/IR/SCF.cpp:2036, IfOp::verify)
// RUN: mlir-opt %s -test-lower-to-llvm | \
// RUN: mlir-runner -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s
// CHECK: mlir-opt refuses this module
func.func @main() {
  %t = arith.constant true
  %a = arith.constant 1 : i64
  %r = scf.if %t -> (i64) {
    scf.yield %a : i64
  }
  vector.print %r : i64
  return
}
