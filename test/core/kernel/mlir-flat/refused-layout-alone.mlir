// refused by name: the test dialect's memref_layout alone in a memref's list is a layout (the reader's attr-role:
// MemRefLayoutAttrInterface), not a memory space, so it is refused as refused-layout-test.mlir's is, by the layout's word
// (doc/core/SPEC.md §35.3; mlir-words-1224)
// RUN: mlir-opt %s -test-lower-to-llvm | mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils,%mlir_runner_utils | FileCheck %s
func.func @main() {
  %m = memref.alloc() : memref<2xf32, #test.memref_layout<"alone">>
  %c0 = arith.constant 0 : index
  %f = arith.constant 1.0 : f32
  memref.store %f, %m[%c0] : memref<2xf32, #test.memref_layout<"alone">>
  %x = memref.load %m[%c0] : memref<2xf32, #test.memref_layout<"alone">>
  // CHECK: 1
  vector.print %x : f32
  return
}
