// sparse tensors on the core (doc/core/SPEC.md §35.8): what is stored, by conversion, by a constant's list and by a kernel, whose
// product is stored where both operands are and whose difference where either is
// RUN: mlir-opt %s --sparsifier | mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils,%mlir_runner_utils | FileCheck %s
#CSR = #sparse_tensor.encoding<{ map = (d0, d1) -> (d0 : dense, d1 : compressed) }>
#CSC = #sparse_tensor.encoding<{ map = (d0, d1) -> (d1 : dense, d0 : compressed) }>
#SV = #sparse_tensor.encoding<{ map = (d0) -> (d0 : compressed) }>
#two = {
  indexing_maps = [affine_map<(i, j) -> (i, j)>, affine_map<(i, j) -> (i, j)>, affine_map<(i, j) -> (i, j)>],
  iterator_types = ["parallel", "parallel"]
}
#sum = { indexing_maps = [affine_map<(i, j) -> (i, j)>, affine_map<(i, j) -> ()>], iterator_types = ["reduction", "reduction"] }
func.func @mul(%a: tensor<2x3xf64, #CSR>, %b: tensor<2x3xf64, #CSC>) -> tensor<2x3xf64, #CSR> {
  %e = tensor.empty() : tensor<2x3xf64, #CSR>
  %0 = linalg.generic #two ins(%a, %b : tensor<2x3xf64, #CSR>, tensor<2x3xf64, #CSC>) outs(%e : tensor<2x3xf64, #CSR>) {
  ^bb0(%x: f64, %y: f64, %o: f64):
    %1 = arith.mulf %x, %y : f64
    linalg.yield %1 : f64
  } -> tensor<2x3xf64, #CSR>
  return %0 : tensor<2x3xf64, #CSR>
}
func.func @sub(%a: tensor<2x3xf64, #CSR>, %b: tensor<2x3xf64, #CSC>) -> tensor<2x3xf64, #CSR> {
  %e = tensor.empty() : tensor<2x3xf64, #CSR>
  %0 = linalg.generic #two ins(%a, %b : tensor<2x3xf64, #CSR>, tensor<2x3xf64, #CSC>) outs(%e : tensor<2x3xf64, #CSR>) {
  ^bb0(%x: f64, %y: f64, %o: f64):
    %1 = arith.subf %x, %y : f64
    linalg.yield %1 : f64
  } -> tensor<2x3xf64, #CSR>
  return %0 : tensor<2x3xf64, #CSR>
}
func.func @sum(%a: tensor<2x3xf64, #CSR>, %i: tensor<f64>) -> tensor<f64> {
  %0 = linalg.generic #sum ins(%a : tensor<2x3xf64, #CSR>) outs(%i : tensor<f64>) {
  ^bb0(%x: f64, %o: f64):
    %1 = arith.addf %o, %x : f64
    linalg.yield %1 : f64
  } -> tensor<f64>
  return %0 : tensor<f64>
}
func.func @main() {
  %c0 = arith.constant 0 : index
  %c1 = arith.constant 1 : index
  %c2 = arith.constant 2 : index
  %da = arith.constant dense<[[1.0, 0.0, 2.0], [0.0, 0.0, 3.0]]> : tensor<2x3xf64>
  %db = arith.constant dense<[[0.0, 4.0, 5.0], [0.0, 6.0, 0.0]]> : tensor<2x3xf64>
  %a = sparse_tensor.convert %da : tensor<2x3xf64> to tensor<2x3xf64, #CSR>
  %b = sparse_tensor.convert %db : tensor<2x3xf64> to tensor<2x3xf64, #CSC>
  // CHECK: nse = 3
  // CHECK-NEXT: dim = ( 2, 3 )
  // CHECK-NEXT: lvl = ( 3, 2 )
  // CHECK-NEXT: pos[1] : ( 0, 0, 2, 3 )
  // CHECK-NEXT: crd[1] : ( 0, 1, 0 )
  // CHECK-NEXT: values : ( 4, 6, 5 )
  sparse_tensor.print %b : tensor<2x3xf64, #CSC>
  // CHECK: nse = 1
  // CHECK-NEXT: dim = ( 2, 3 )
  // CHECK-NEXT: lvl = ( 2, 3 )
  // CHECK-NEXT: pos[1] : ( 0, 1, 1 )
  // CHECK-NEXT: crd[1] : ( 2 )
  // CHECK-NEXT: values : ( 10 )
  %m = call @mul(%a, %b) : (tensor<2x3xf64, #CSR>, tensor<2x3xf64, #CSC>) -> tensor<2x3xf64, #CSR>
  sparse_tensor.print %m : tensor<2x3xf64, #CSR>
  // CHECK: nse = 5
  // CHECK: pos[1] : ( 0, 3, 5 )
  // CHECK-NEXT: crd[1] : ( 0, 1, 2, 1, 2 )
  // CHECK-NEXT: values : ( 1, -4, -3, -6, 3 )
  %s = call @sub(%a, %b) : (tensor<2x3xf64, #CSR>, tensor<2x3xf64, #CSC>) -> tensor<2x3xf64, #CSR>
  sparse_tensor.print %s : tensor<2x3xf64, #CSR>
  // CHECK: ----
  // CHECK-NEXT: 16
  %i = arith.constant dense<10.0> : tensor<f64>
  %t = call @sum(%a, %i) : (tensor<2x3xf64, #CSR>, tensor<f64>) -> tensor<f64>
  %r = tensor.extract %t[] : tensor<f64>
  vector.print %r : f64
  // a value there is none of is zero
  // CHECK-NEXT: 0
  // CHECK-NEXT: 3
  %z = tensor.extract %a[%c1, %c1] : tensor<2x3xf64, #CSR>
  vector.print %z : f64
  %y = tensor.extract %a[%c1, %c2] : tensor<2x3xf64, #CSR>
  vector.print %y : f64
  // -0.0 is zero and a NaN is not
  // CHECK: crd[0] : ( 1 )
  // CHECK-NEXT: values : ( nan )
  %dn = arith.constant dense<[-0.0, 0x7FC00000, 0.0]> : tensor<3xf32>
  %n = sparse_tensor.convert %dn : tensor<3xf32> to tensor<3xf32, #SV>
  sparse_tensor.print %n : tensor<3xf32, #SV>
  // a constant's listed zero is stored
  // CHECK: nse = 2
  // CHECK: crd[0] : ( 0, 2 )
  // CHECK-NEXT: values : ( 0, 7 )
  %dl = arith.constant sparse<[[0], [2]], [0.0, 7.0]> : tensor<3xf32>
  %l = sparse_tensor.convert %dl : tensor<3xf32> to tensor<3xf32, #SV>
  sparse_tensor.print %l : tensor<3xf32, #SV>
  bufferization.dealloc_tensor %a : tensor<2x3xf64, #CSR>
  bufferization.dealloc_tensor %b : tensor<2x3xf64, #CSC>
  bufferization.dealloc_tensor %m : tensor<2x3xf64, #CSR>
  bufferization.dealloc_tensor %s : tensor<2x3xf64, #CSR>
  bufferization.dealloc_tensor %n : tensor<3xf32, #SV>
  bufferization.dealloc_tensor %l : tensor<3xf32, #SV>
  return
}
