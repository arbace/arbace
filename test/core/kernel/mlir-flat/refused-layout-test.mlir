// refused by name: a memref layout of no kind the lowering knows (the test dialect's memref_layout, TestMemRefLayoutAttr,
// test-one-shot-module-bufferize.mlir:9-10), before a memory space; MLIR takes its strides from the layout's interface
// (BuiltinAttributeInterfaces.cpp:161-200), and taken as the identity's it was a silent wrong answer, in mliri's words
// (doc/core/SPEC.md §35.3; mlir-words-1224)
// RUN: mlir-opt %s -test-lower-to-llvm | mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils,%mlir_runner_utils | FileCheck %s
func.func @main() {
  %m = memref.alloc() : memref<2x2xf32, #test.memref_layout<"hello">, 1>
  %c0 = arith.constant 0 : index
  %c1 = arith.constant 1 : index
  %f = arith.constant 1.0 : f32
  memref.store %f, %m[%c0, %c1] : memref<2x2xf32, #test.memref_layout<"hello">, 1>
  %x = memref.load %m[%c0, %c1] : memref<2x2xf32, #test.memref_layout<"hello">, 1>
  // CHECK: 1
  vector.print %x : f32
  return
}
