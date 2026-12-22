// a masked outer product under -test-lower-to-arm-sme (doc/core/SPEC.md §35.9): without an accumulator a masked-off lane is zero
// (VectorToArmSME.cpp: the mask split over the operands, the tile zero before), with one it is the accumulator's
// RUN: mlir-opt %s -test-lower-to-arm-sme -test-lower-to-llvm | %mcr_aarch64_cmd -march=aarch64 -mattr=+sve,+sme -e main -entry-point-result=void -shared-libs=%native_mlir_runner_utils,%native_mlir_c_runner_utils,%native_arm_sme_abi_shlib | FileCheck %s
func.func @outer() {
  %c2 = arith.constant 2 : index
  %c3 = arith.constant 3 : index
  %s = llvm.intr.stepvector : vector<[4]xi32>
  %f = arith.sitofp %s : vector<[4]xi32> to vector<[4]xf32>
  %one = arith.constant dense<1.0> : vector<[4]xf32>
  %v = arith.addf %f, %one : vector<[4]xf32>
  %m = vector.create_mask %c2, %c3 : vector<[4]x[4]xi1>
  // CHECK: ( 1, 2, 3, 0
  // CHECK-NEXT: ( 2, 4, 6, 0
  // CHECK-NEXT: ( 0, 0, 0, 0
  %t = vector.mask %m { vector.outerproduct %v, %v : vector<[4]xf32>, vector<[4]xf32> } : vector<[4]x[4]xi1> -> vector<[4]x[4]xf32>
  vector.print %t : vector<[4]x[4]xf32>
  // CHECK: ( 101, 102, 103, 100
  // CHECK-NEXT: ( 102, 104, 106, 100
  // CHECK-NEXT: ( 100, 100, 100, 100
  %a = arith.constant dense<100.0> : vector<[4]x[4]xf32>
  %u = vector.mask %m { vector.outerproduct %v, %v, %a : vector<[4]xf32>, vector<[4]xf32> } : vector<[4]x[4]xi1> -> vector<[4]x[4]xf32>
  vector.print %u : vector<[4]x[4]xf32>
  return
}
func.func @main() {
  func.call @outer() : () -> ()
  return
}
