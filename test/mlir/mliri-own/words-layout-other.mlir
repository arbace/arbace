// mliri's own test (mlir-words-1224; doc/mlir/MLIRI.md §19, "The words it read and dropped"): refused by name, as a layout that
// is not strided is. The CHECK line is Arbace's own (LICENSE.md):
//   a memref whose layout is an attribute of no layout kind mliri knows (neither an affine map nor strided; here the test
//   dialect's TestMemRefLayoutAttr, test-one-shot-module-bufferize.mlir:9-10) with a memory space after it: MLIR takes a layout's
//   strides from its interface (BuiltinAttributeInterfaces.cpp:161-200), which mliri has not; it ran with the identity's before.
// RUN: mlir-opt %s -convert-to-llvm | not mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils 2>&1 | FileCheck %s
// CHECK: mliri: layout: a memref of the layout #test.memref_layout<"hello">
func.func @main() {
  %m = memref.alloc() : memref<2x2xf32, #test.memref_layout<"hello">, 1>
  %c0 = arith.constant 0 : index
  %c1 = arith.constant 1 : index
  %f = arith.constant 1.0 : f32
  memref.store %f, %m[%c0, %c1] : memref<2x2xf32, #test.memref_layout<"hello">, 1>
  %x = memref.load %m[%c0, %c1] : memref<2x2xf32, #test.memref_layout<"hello">, 1>
  vector.print %x : f32
  return
}
