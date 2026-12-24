// mlir-verify-road-1224's fixture (Arbace's own, LICENSE.md): memref.alloc's dynamic size operands against the type's dynamic dimensions
// mlir-opt, by reading its source at llvmorg-23.1.5 (no mlir-opt here): error 10:8: 'memref.alloc' op incorrect number of dynamic sizes, has 1, expected 0 (mlir/lib/Dialect/Utils/VerificationUtils.cpp:18, verifyDynamicDimensionCount)
// RUN: mlir-opt %s -test-lower-to-llvm | \
// RUN: mlir-runner -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s
// CHECK: mlir-opt refuses this module
func.func @main() {
  %c4 = arith.constant 4 : index
  %m = memref.alloc(%c4) : memref<4xi64>
  %c0 = arith.constant 0 : index
  %c5 = arith.constant 5 : i64
  memref.store %c5, %m[%c0] : memref<4xi64>
  %v = memref.load %m[%c0] : memref<4xi64>
  vector.print %v : i64
  memref.dealloc %m : memref<4xi64>
  return
}
