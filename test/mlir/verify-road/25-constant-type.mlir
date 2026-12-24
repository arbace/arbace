// mlir-verify-road-1224's fixture (Arbace's own, LICENSE.md): arith.constant's value type against its result (generic form)
// mlir-opt, by reading its source at llvmorg-23.1.5 (no mlir-opt here): error 9:8: 'arith.constant' op failed to verify that all of {value, result} have same type (mlir/tools/mlir-tblgen/OpDefinitionsGen.cpp:3881, the AllTypesMatch predicate of ArithOps.td's ConstantOp)
// RUN: mlir-opt %s -test-lower-to-llvm | \
// RUN: mlir-runner -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s
// CHECK: mlir-opt refuses this module
func.func @main() {
  %a = "arith.constant"() <{value = 7 : i32}> : () -> i64
  vector.print %a : i64
  return
}
