// lowered: affine.prefetch, which changes no value (LowerAffine makes it memref.prefetch, which the lowering takes as nothing;
// doc/core/SPEC.md §35.2; mlir-ops-1225). Refused before by name (op:affine.prefetch).
// RUN: mlir-opt %s -test-lower-to-llvm | mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils,%mlir_runner_utils | FileCheck %s
func.func @main() {
  %m = memref.alloc() : memref<4xi32>
  %c1 = arith.constant 1 : index
  %v = arith.constant 7 : i32
  memref.store %v, %m[%c1] : memref<4xi32>
  affine.prefetch %m[%c1 + 2], read, locality<3>, data : memref<4xi32>
  affine.prefetch %m[0], write, locality<0>, instr : memref<4xi32>
  %x = memref.load %m[%c1] : memref<4xi32>
  // CHECK: 7
  vector.print %x : i32
  memref.dealloc %m : memref<4xi32>
  return
}
