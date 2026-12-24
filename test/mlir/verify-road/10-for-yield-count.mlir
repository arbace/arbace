// mlir-verify-road-1224's fixture (Arbace's own, LICENSE.md): scf.yield's count in scf.for against its iter_args
// mlir-opt, by reading its source at llvmorg-23.1.5 (no mlir-opt here): error 14:8: 'scf.for' op different number of region iter_args and yielded values: 1 != 2 (mlir/lib/Interfaces/LoopLikeInterface.cpp:68, detail::verifyLoopLikeOpInterface)
// RUN: mlir-opt %s -test-lower-to-llvm | \
// RUN: mlir-runner -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s
// CHECK: mlir-opt refuses this module
func.func @main() {
  %c0 = arith.constant 0 : index
  %c1 = arith.constant 1 : index
  %c4 = arith.constant 4 : index
  %z = arith.constant 0 : i64
  %one = arith.constant 1 : i64
  %r = scf.for %i = %c0 to %c4 step %c1 iter_args(%acc = %z) -> (i64) {
    %n = arith.addi %acc, %one : i64
    scf.yield %n, %n : i64, i64
  }
  vector.print %r : i64
  return
}
