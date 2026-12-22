// refused by name: a slice of a sparse tensor that drops a dimension (doc/core/SPEC.md §35.8)
// RUN: mlir-opt %s --sparsifier | mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils,%mlir_runner_utils | FileCheck %s
#CSR = #sparse_tensor.encoding<{ map = (d0, d1) -> (d0 : dense, d1 : compressed) }>
#SV = #sparse_tensor.encoding<{ map = (d0) -> (d0 : compressed) }>
func.func @main() {
  %d = arith.constant dense<[[1.0, 0.0, 2.0], [0.0, 0.0, 3.0]]> : tensor<2x3xf64>
  %a = sparse_tensor.convert %d : tensor<2x3xf64> to tensor<2x3xf64, #CSR>
  %s = tensor.extract_slice %a[0, 0] [1, 3] [1, 1] : tensor<2x3xf64, #CSR> to tensor<3xf64, #SV>
  // CHECK: nse = 2
  sparse_tensor.print %s : tensor<3xf64, #SV>
  return
}
