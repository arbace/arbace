// a runtime verification's report between two lines of the program (doc/core/SPEC.md §35.5's control: without the check the
// report's CHECK line finds the program's own output)
// RUN: mlir-opt %s -generate-runtime-verification -test-cf-assert -test-lower-to-llvm | mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils,%mlir_runner_utils 2>&1 | FileCheck %s
func.func @at(%m: memref<?xi32>, %i: index) {
  %v = memref.load %m[%i] : memref<?xi32>
  return
}
func.func @main() {
  %c1 = arith.constant 1 : index
  %c5 = arith.constant 5 : index
  %a = memref.alloca() : memref<2xi32>
  %d = memref.cast %a : memref<2xi32> to memref<?xi32>
  %n = arith.constant 7 : i32
  // CHECK: 7
  vector.print %n : i32
  // CHECK-NOT: ERROR
  func.call @at(%d, %c1) : (memref<?xi32>, index) -> ()
  // CHECK: ERROR: Runtime op verification failed
  // CHECK: out-of-bounds access
  func.call @at(%d, %c5) : (memref<?xi32>, index) -> ()
  return
}
