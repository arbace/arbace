// mliri's own test (mlir-words-1224; doc/mlir/MLIRI.md §19, "The words it read and dropped"): refused by name, in the words
// mlirflat refuses it with, where mliri once read the attribute and dropped it in silence. The CHECK line is Arbace's own
// (LICENSE.md):
//   a memory space that is not an integer: no address space for it (TypeConverter.cpp:498-506), mlir-opt fails.
// RUN: mlir-opt %s -convert-to-llvm | not mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils 2>&1 | FileCheck %s
// CHECK: mliri: memory-space: a memref in the memory space #gpu.address_space<workgroup>, not an integer
func.func @main() {
  %m = memref.alloc() : memref<2xf32, #gpu.address_space<workgroup>>
  %c0 = arith.constant 0 : index
  %f = arith.constant 1.0 : f32
  memref.store %f, %m[%c0] : memref<2xf32, #gpu.address_space<workgroup>>
  %x = memref.load %m[%c0] : memref<2xf32, #gpu.address_space<workgroup>>
  vector.print %x : f32
  return
}
