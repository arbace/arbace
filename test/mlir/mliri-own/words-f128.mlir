// mliri's own test (mlir-words-1224; doc/mlir/MLIRI.md §19, "The words it read and dropped"): refused by name, in the words
// mlirflat refuses f128 with (arbace.kernel.mlirflat's narrow, class float). The CHECK line is Arbace's own (LICENSE.md):
//   mliri holds a value in 64 bits and held f128's as NaN; here the type is only a memref's element, carried and never read,
//   and the module is refused all the same, before its entry runs.
// RUN: mlir-opt %s -convert-to-llvm | not mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils 2>&1 | FileCheck %s
// CHECK: mliri: float: the float type f128
func.func @main() {
  %m = memref.alloc() : memref<2xf128>
  %n = memref.alloc() : memref<2xf128>
  memref.copy %m, %n : memref<2xf128> to memref<2xf128>
  %c0 = arith.constant 0 : index
  %d = memref.dim %n, %c0 : memref<2xf128>
  vector.print %d : index
  memref.dealloc %m : memref<2xf128>
  memref.dealloc %n : memref<2xf128>
  return
}
