// lowered: scf.forall as loops one after another, its bounds static and dynamic, a step of 2 (SCFToControlFlow's
// ForallLowering makes one with no shared outputs scf.parallel, whose points the lowering runs in order); and one with shared
// outputs on a tensor, which one-shot bufferization makes the same loop writing the buffer in place, each
// tensor.parallel_insert_slice of scf.forall.in_parallel written into its output in place (doc/core/SPEC.md §35.2;
// mlir-ops-1225). Refused before by name (op:scf.forall). A 2x6 memref: (i, j) for i in [0, 2), j in [1, n) step 2 with
// n = 6 gets i * 10 + j, the rest 0: ( ( 0, 1, 0, 3, 0, 5 ), ( 0, 11, 0, 13, 0, 15 ) ); the tensor: squares of 0..3.
// RUN: mlir-opt %s -one-shot-bufferize="bufferize-function-boundaries" -test-lower-to-llvm | mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils,%mlir_runner_utils | FileCheck %s
func.func @main() {
  %m = memref.alloc() : memref<2x6xi32>
  %z = arith.constant 0 : i32
  linalg.fill ins(%z : i32) outs(%m : memref<2x6xi32>)
  %c1 = arith.constant 1 : index
  %n = arith.constant 6 : index
  scf.forall (%i, %j) = (0, %c1) to (2, %n) step (1, 2) {
    %ii = arith.index_cast %i : index to i32
    %jj = arith.index_cast %j : index to i32
    %ten = arith.constant 10 : i32
    %t = arith.muli %ii, %ten : i32
    %v = arith.addi %t, %jj : i32
    memref.store %v, %m[%i, %j] : memref<2x6xi32>
  }
  %c0 = arith.constant 0 : index
  %r = vector.transfer_read %m[%c0, %c0], %z : memref<2x6xi32>, vector<2x6xi32>
  // CHECK: ( ( 0, 1, 0, 3, 0, 5 ), ( 0, 11, 0, 13, 0, 15 ) )
  vector.print %r : vector<2x6xi32>
  memref.dealloc %m : memref<2x6xi32>
  %init = tensor.empty() : tensor<4xi32>
  %out = scf.forall (%i) in (4) shared_outs(%o = %init) -> (tensor<4xi32>) {
    %ii = arith.index_cast %i : index to i32
    %sq = arith.muli %ii, %ii : i32
    %one = tensor.from_elements %sq : tensor<1xi32>
    scf.forall.in_parallel {
      tensor.parallel_insert_slice %one into %o[%i] [1] [1] : tensor<1xi32> into tensor<4xi32>
    }
  }
  %tv = vector.transfer_read %out[%c0], %z : tensor<4xi32>, vector<4xi32>
  // CHECK: ( 0, 1, 4, 9 )
  vector.print %tv : vector<4xi32>
  return
}
