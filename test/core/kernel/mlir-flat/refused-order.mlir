// refused by name: an order of sparse_tensor.foreach on a tensor that is not a sparse constant (SparseTensorRewriting.cpp's
// ForeachRewriter: "not yet implemented on non-constant input tensors"; doc/core/SPEC.md §35.8)
// RUN: mlir-opt %s --sparsifier | mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils,%mlir_runner_utils | FileCheck %s
#COO = #sparse_tensor.encoding<{ map = (i, j) -> (i : compressed(nonunique), j : singleton) }>
func.func @main() {
  %da = arith.constant sparse<[[0, 1], [1, 0]], [5, 6]> : tensor<2x2xi32>
  %a = sparse_tensor.convert %da : tensor<2x2xi32> to tensor<2x2xi32, #COO>
  // CHECK: 5
  sparse_tensor.foreach in %a {order = affine_map<(i, j) -> (j, i)>} : tensor<2x2xi32, #COO> do {
  ^bb0(%i: index, %j: index, %x: i32):
    vector.print %x : i32
  }
  return
}
