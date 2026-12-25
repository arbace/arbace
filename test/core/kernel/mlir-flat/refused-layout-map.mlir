// refused by name: a memref layout by an affine map that is not strided (a floordiv of a dimension), which MLIR's lowering
// to LLVM cannot convert either (getStridesAndOffset fails; doc/core/SPEC.md §35.3; mlir-ops-1225)
// RUN: mlir-opt %s -test-lower-to-llvm | mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils,%mlir_runner_utils | FileCheck %s
func.func @f(%m: memref<4xi32, affine_map<(d0) -> (d0 floordiv 2)>>) {
  return
}
func.func @main() {
  %a = arith.constant 1 : i32
  // CHECK: 1
  vector.print %a : i32
  return
}
