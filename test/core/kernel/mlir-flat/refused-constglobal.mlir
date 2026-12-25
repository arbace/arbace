// refused by name: a store to a constant memref.global, undefined (MemRefOps.td:1170-1173, 1202-1204) and in the lowered
// program a write to read-only memory, seen as the program is lowered, in mliri's words (doc/core/SPEC.md §35.3;
// mlir-words-1224)
// RUN: mlir-opt %s -test-lower-to-llvm | mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils,%mlir_runner_utils | FileCheck %s
memref.global "private" constant @c : memref<2xf32> = dense<[1.0, 2.0]>
func.func @main() {
  %g = memref.get_global @c : memref<2xf32>
  %c0 = arith.constant 0 : index
  %f = arith.constant 5.0 : f32
  memref.store %f, %g[%c0] : memref<2xf32>
  %x = memref.load %g[%c0] : memref<2xf32>
  // CHECK: 5
  vector.print %x : f32
  return
}
