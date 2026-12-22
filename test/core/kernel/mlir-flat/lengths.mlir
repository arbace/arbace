// the vector lengths on the core (doc/core/SPEC.md §35.9): 512 bits at the start, a function called at three lengths, one of them
// set through a function's argument
// RUN: mlir-opt %s -test-lower-to-llvm | mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils,%mlir_runner_utils,%mlir_arm_runner_utils | FileCheck %s
func.func private @setArmVLBits(%bits : i32)
func.func @set(%bits : i32) {
  func.call @setArmVLBits(%bits) : (i32) -> ()
  return
}
func.func @step() {
  %n = vector.vscale
  vector.print %n : index
  %s = vector.step : vector<[2]xindex>
  %m = vector.constant_mask [2] : vector<[2]xi1>
  %z = arith.constant dense<0> : vector<[2]xindex>
  %r = arith.select %m, %s, %z : vector<[2]xi1>, vector<[2]xindex>
  vector.print %r : vector<[2]xindex>
  return
}
func.func @main() {
  %c128 = arith.constant 128 : i32
  %c256 = arith.constant 256 : i32
  // CHECK: 4
  // CHECK-NEXT: ( 0, 1, 2, 3, 4, 5, 6, 7 )
  func.call @step() : () -> ()
  // CHECK-NEXT: 1
  // CHECK-NEXT: ( 0, 1 )
  func.call @setArmVLBits(%c128) : (i32) -> ()
  func.call @step() : () -> ()
  // CHECK-NEXT: 2
  // CHECK-NEXT: ( 0, 1, 2, 3 )
  func.call @set(%c256) : (i32) -> ()
  func.call @step() : () -> ()
  %n = vector.vscale
  // CHECK-NEXT: 2
  vector.print %n : index
  return
}
