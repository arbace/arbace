// mlir-verify-road-1224's fixture (Arbace's own, LICENSE.md): memref.store with more indices than the memref's rank
// mlir-opt, by reading its source at llvmorg-23.1.5 (no mlir-opt here): error 13:3: 'memref.store' op invalid number of indices for accessed memref, expected 1 but got 2 (mlir/lib/Dialect/MemRef/IR/MemoryAccessOpInterfaces.cpp:34, detail::verifyIndexedAccessOpInterface)
// RUN: mlir-opt %s -test-lower-to-llvm | \
// RUN: mlir-runner -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s
// CHECK: mlir-opt refuses this module
func.func @main() {
  %m = memref.alloc() : memref<4xi64>
  %c0 = arith.constant 0 : index
  %c1 = arith.constant 1 : index
  %c5 = arith.constant 5 : i64
  memref.store %c5, %m[%c0, %c1] : memref<4xi64>
  %v = memref.load %m[%c0] : memref<4xi64>
  vector.print %v : i64
  memref.dealloc %m : memref<4xi64>
  return
}
