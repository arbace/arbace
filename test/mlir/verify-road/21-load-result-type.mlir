// mlir-verify-road-1224's fixture (Arbace's own, LICENSE.md): memref.load's result type against the element type (generic form)
// mlir-opt, by reading its source at llvmorg-23.1.5 (no mlir-opt here): error 13:8: 'memref.load' op failed to verify that result type matches element type of 'memref' (mlir/tools/mlir-tblgen/OpDefinitionsGen.cpp:3881, the TypesMatchWith predicate of MemRefOps.td's LoadOp)
// RUN: mlir-opt %s -test-lower-to-llvm | \
// RUN: mlir-runner -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s
// CHECK: mlir-opt refuses this module
func.func @main() {
  %m = memref.alloc() : memref<4xi64>
  %c0 = arith.constant 0 : index
  %c5 = arith.constant 5 : i64
  memref.store %c5, %m[%c0] : memref<4xi64>
  %v = "memref.load"(%m, %c0) : (memref<4xi64>, index) -> i32
  vector.print %v : i32
  memref.dealloc %m : memref<4xi64>
  return
}
