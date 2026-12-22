// vector.constant_mask and vector.create_mask at 0-d, beside 1-d and 2-d ones, on the core (doc/core/SPEC.md §35; mlir-mask-1222:
// a 0-d constant_mask's size was walked beside its dimensions, none, and lost, the mask all on)
// RUN: mlir-opt %s -test-lower-to-llvm | mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils | FileCheck %s
func.func @main() {
  %c0 = arith.constant 0 : index
  %c1 = arith.constant 1 : index
  // CHECK: ( 0 )
  %m0 = vector.constant_mask [0] : vector<i1>
  vector.print %m0 : vector<i1>
  // CHECK-NEXT: ( 1 )
  %m1 = vector.constant_mask [1] : vector<i1>
  vector.print %m1 : vector<i1>
  // CHECK-NEXT: ( 0 )
  %c0m = vector.create_mask %c0 : vector<i1>
  vector.print %c0m : vector<i1>
  // CHECK-NEXT: ( 1 )
  %c1m = vector.create_mask %c1 : vector<i1>
  vector.print %c1m : vector<i1>
  // CHECK-NEXT: ( 1, 1, 0, 0 )
  %m2 = vector.constant_mask [2] : vector<4xi1>
  vector.print %m2 : vector<4xi1>
  // CHECK-NEXT: ( ( 1, 1, 1 ), ( 0, 0, 0 ) )
  %m3 = vector.constant_mask [1, 3] : vector<2x3xi1>
  vector.print %m3 : vector<2x3xi1>
  // a 0-d mask selecting: the masked-off lane's passthrough
  // CHECK-NEXT: ( 7 )
  %a = arith.constant dense<5> : vector<i32>
  %b = arith.constant dense<7> : vector<i32>
  %s = arith.select %m0, %a, %b : vector<i1>, vector<i32>
  vector.print %s : vector<i32>
  return
}
