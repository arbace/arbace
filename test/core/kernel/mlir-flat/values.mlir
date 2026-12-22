// tensors' values, a vector's lanes, cf.switch, a global's alignment and a pointer cut on the core (doc/core/SPEC.md §35)
// RUN: mlir-opt %s -test-lower-to-llvm | mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils,%mlir_runner_utils | FileCheck %s
memref.global "private" @g : memref<2xi8> = dense<[3, 4]> {alignment = 256}
func.func @main() {
  %c0 = arith.constant 0 : index
  %c1 = arith.constant 1 : index
  %i5 = arith.constant 5 : i32
  %i9 = arith.constant 9 : i32
  // an insert leaves its operand
  // CHECK: 5
  // CHECK-NEXT: 9
  %t = tensor.from_elements %i5, %i5 : tensor<2xi32>
  %u = tensor.insert %i9 into %t[%c0] : tensor<2xi32>
  %0 = tensor.extract %t[%c0] : tensor<2xi32>
  %1 = tensor.extract %u[%c0] : tensor<2xi32>
  vector.print %0 : i32
  vector.print %1 : i32
  // CHECK-NEXT: ( ( 1, 4 ), ( 2, 5 ), ( 3, 6 ) )
  %v = arith.constant dense<[[1, 2, 3], [4, 5, 6]]> : vector<2x3xi32>
  %w = vector.transpose %v, [1, 0] : vector<2x3xi32> to vector<3x2xi32>
  vector.print %w : vector<3x2xi32>
  // CHECK-NEXT: 105
  %2 = func.call @sw(%i5) : (i32) -> i32
  vector.print %2 : i32
  // CHECK-NEXT: 101
  %3 = func.call @sw(%i9) : (i32) -> i32
  vector.print %3 : i32
  // CHECK-NEXT: 0
  %g = memref.get_global @g : memref<2xi8>
  %p = memref.extract_aligned_pointer_as_index %g : memref<2xi8> -> index
  %m = arith.constant 255 : index
  %q = arith.andi %p, %m : index
  vector.print %q : index
  // CHECK-NEXT: 1
  %k = arith.constant 4294967297 : i64
  %l = llvm.inttoptr %k : i64 to !llvm.ptr
  %n = llvm.ptrtoint %l : !llvm.ptr to i32
  vector.print %n : i32
  return
}
func.func @sw(%x: i32) -> i32 {
  %a = arith.constant 101 : i32
  %b = arith.constant 105 : i32
  cf.switch %x : i32, [
    default: ^d(%a : i32),
    5: ^d(%b : i32)
  ]
^d(%r: i32):
  return %r : i32
}
