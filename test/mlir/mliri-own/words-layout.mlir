// mliri's own test (mlir-words-1224; doc/mlir/MLIRI.md §19, "The words it read and dropped"): refused by name, in the words
// mlirflat refuses it with, where mliri once read the attribute and dropped it in silence. The CHECK line is Arbace's own
// (LICENSE.md):
//   a memref layout that is not strided: MLIR's lowering cannot make its descriptor (TypeConverter.cpp:488-493,
//   BuiltinAttributeInterfaces.cpp:114-117, 161-200) and mlir-opt fails.
// RUN: mlir-opt %s -convert-to-llvm | not mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils 2>&1 | FileCheck %s
// CHECK: mliri: layout: a memref of the layout affine_map<(d0, d1) -> (d1, d0)>
func.func @main() {
  %m = memref.alloc() : memref<2x2xf32, affine_map<(d0, d1) -> (d1, d0)>>
  %c0 = arith.constant 0 : index
  %c1 = arith.constant 1 : index
  %f = arith.constant 1.0 : f32
  memref.store %f, %m[%c0, %c1] : memref<2x2xf32, affine_map<(d0, d1) -> (d1, d0)>>
  %x = memref.load %m[%c0, %c1] : memref<2x2xf32, affine_map<(d0, d1) -> (d1, d0)>>
  vector.print %x : f32
  return
}
