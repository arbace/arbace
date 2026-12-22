// refused by name: a scalable value used at another vector length than its own (doc/core/SPEC.md §35.9)
// RUN: mlir-opt %s -test-lower-to-llvm | mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils,%mlir_runner_utils,%mlir_arm_runner_utils | FileCheck %s
func.func private @setArmVLBits(%bits : i32)
func.func @main() {
  %c128 = arith.constant 128 : i32
  %s = vector.step : vector<[2]xindex>
  func.call @setArmVLBits(%c128) : (i32) -> ()
  // CHECK: ( 0, 1 )
  vector.print %s : vector<[2]xindex>
  return
}
