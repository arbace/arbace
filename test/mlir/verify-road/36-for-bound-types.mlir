// mlir-verify-road-1224's fixture (Arbace's own, LICENSE.md): scf.for's bounds of differing types (generic form)
// mlir-opt, by reading its source at llvmorg-23.1.5 (no mlir-opt here): error 14:8: 'scf.for' op failed to verify that all of {lowerBound, upperBound, step} have same type (mlir/tools/mlir-tblgen/OpDefinitionsGen.cpp:3881, the AllTypesMatch predicate of SCFOps.td's ForOp)
// RUN: mlir-opt %s -test-lower-to-llvm | \
// RUN: mlir-runner -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s
// CHECK: mlir-opt refuses this module
func.func @main() {
  %c0 = arith.constant 0 : index
  %c1 = arith.constant 1 : index
  %c4 = arith.constant 4 : i64
  %z = arith.constant 0 : i64
  %one = arith.constant 1 : i64
  %r = "scf.for"(%c0, %c4, %c1, %z) ({
  ^bb0(%i: index, %acc: i64):
    %n = arith.addi %acc, %one : i64
    scf.yield %n : i64
  }) : (index, i64, index, i64) -> i64
  vector.print %r : i64
  return
}
