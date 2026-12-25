// refused by name: a memory space that is not an integer, which MLIR's lowering to LLVM has no address space for
// (TypeConverter.cpp:498-506; mlir-opt fails), in mliri's words (doc/core/SPEC.md §35.3; mlir-words-1224)
// RUN: mlir-opt %s -test-lower-to-llvm | mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils,%mlir_runner_utils | FileCheck %s
func.func @main() {
  %m = memref.alloc() : memref<2xf32, #gpu.address_space<workgroup>>
  %c0 = arith.constant 0 : index
  %f = arith.constant 1.0 : f32
  memref.store %f, %m[%c0] : memref<2xf32, #gpu.address_space<workgroup>>
  %x = memref.load %m[%c0] : memref<2xf32, #gpu.address_space<workgroup>>
  // CHECK: 1
  vector.print %x : f32
  return
}
