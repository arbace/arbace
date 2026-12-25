// mliri's own test (mlir-words-1224; doc/mlir/MLIRI.md §19, "The words it read and dropped"): refused by name, as a layout of
// no kind mliri knows is (words-layout-other.mlir). The CHECK line is Arbace's own (LICENSE.md):
//   the test dialect's memref_layout alone in a memref's list is a layout (MemRefLayoutAttrInterface; the reader's attr-role),
//   not a memory space: 7f46602985 called it a memory space that is not an integer.
// RUN: mlir-opt %s -convert-to-llvm | not mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils 2>&1 | FileCheck %s
// CHECK: mliri: layout: a memref of the layout #test.memref_layout<"alone">
func.func @main() {
  %m = memref.alloc() : memref<2xf32, #test.memref_layout<"alone">>
  %c0 = arith.constant 0 : index
  %f = arith.constant 1.0 : f32
  memref.store %f, %m[%c0] : memref<2xf32, #test.memref_layout<"alone">>
  %x = memref.load %m[%c0] : memref<2xf32, #test.memref_layout<"alone">>
  vector.print %x : f32
  return
}
