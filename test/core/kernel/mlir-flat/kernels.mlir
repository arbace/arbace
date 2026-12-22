// what a sparse kernel leaves where nothing is stored (doc/core/SPEC.md §35.8; Sparsification.cpp's genBuffers and genInsertionStore)
// RUN: mlir-opt %s --sparsifier | mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils,%mlir_runner_utils | FileCheck %s
#SV = #sparse_tensor.encoding<{ map = (i) -> (i : compressed) }>
#CSR = #sparse_tensor.encoding<{ map = (i, j) -> (i : dense, j : compressed) }>
#v2 = { indexing_maps = [affine_map<(i) -> (i)>, affine_map<(i) -> (i)>], iterator_types = ["parallel"] }
#v3 = { indexing_maps = [affine_map<(i) -> (i)>, affine_map<(i) -> (i)>, affine_map<(i) -> (i)>], iterator_types = ["parallel"] }
#m2 = { indexing_maps = [affine_map<(i, j) -> (i, j)>, affine_map<(i, j) -> (i, j)>], iterator_types = ["parallel", "parallel"] }
#rows = { indexing_maps = [affine_map<(i, j) -> (i, j)>, affine_map<(i, j) -> (i)>], iterator_types = ["parallel", "reduction"] }
// the output not read: zero where nothing is stored
func.func @scale(%a: tensor<5xf32, #SV>, %o: tensor<5xf32>) -> tensor<5xf32> {
  %c = arith.constant 2.0 : f32
  %0 = linalg.generic #v2 ins(%a : tensor<5xf32, #SV>) outs(%o : tensor<5xf32>) {
  ^bb0(%x: f32, %z: f32):
    %1 = arith.mulf %x, %c : f32
    linalg.yield %1 : f32
  } -> tensor<5xf32>
  return %0 : tensor<5xf32>
}
// read: an update, its value kept
func.func @update(%a: tensor<5xf32, #SV>, %o: tensor<5xf32>) -> tensor<5xf32> {
  %0 = linalg.generic #v2 ins(%a : tensor<5xf32, #SV>) outs(%o : tensor<5xf32>) {
  ^bb0(%x: f32, %z: f32):
    %1 = arith.addf %z, %x : f32
    linalg.yield %1 : f32
  } -> tensor<5xf32>
  return %0 : tensor<5xf32>
}
func.func @stored(%a: tensor<2x2xi32, #CSR>, %o: tensor<2x2xi32>) -> tensor<2x2xi32> {
  %0 = linalg.generic #m2 ins(%a : tensor<2x2xi32, #CSR>) outs(%o : tensor<2x2xi32>) {
  ^bb0(%x: i32, %z: i32):
    %1 = sparse_tensor.unary %x : i32 to i32 present={ ^bb0(%p: i32): sparse_tensor.yield %p : i32 } absent={}
    linalg.yield %1 : i32
  } -> tensor<2x2xi32>
  return %0 : tensor<2x2xi32>
}
// dense operands alone into a sparse output: what is not zero is stored
func.func @product(%a: tensor<5xf32>, %b: tensor<5xf32>) -> tensor<5xf32, #SV> {
  %e = tensor.empty() : tensor<5xf32, #SV>
  %0 = linalg.generic #v3 ins(%a, %b : tensor<5xf32>, tensor<5xf32>) outs(%e : tensor<5xf32, #SV>) {
  ^bb0(%x: f32, %y: f32, %z: f32):
    %1 = arith.mulf %x, %y : f32
    linalg.yield %1 : f32
  } -> tensor<5xf32, #SV>
  return %0 : tensor<5xf32, #SV>
}
// a reduction over them inserts once a row, zero or not (isValidLexInsert's branch asks for a value, not for one that is not zero)
func.func @rows(%a: tensor<2x3xf32>) -> tensor<2xf32, #SV> {
  %e = tensor.empty() : tensor<2xf32, #SV>
  %0 = linalg.generic #rows ins(%a : tensor<2x3xf32>) outs(%e : tensor<2xf32, #SV>) {
  ^bb0(%x: f32, %z: f32):
    %1 = arith.addf %z, %x : f32
    linalg.yield %1 : f32
  } -> tensor<2xf32, #SV>
  return %0 : tensor<2xf32, #SV>
}
func.func @main() {
  %c0 = arith.constant 0 : index
  %f0 = arith.constant 0.0 : f32
  %i0 = arith.constant 0 : i32
  %da = arith.constant dense<[1.0, 0.0, 3.0, 0.0, 0.0]> : tensor<5xf32>
  %do = arith.constant dense<[10.0, 20.0, 30.0, 40.0, 50.0]> : tensor<5xf32>
  %a = sparse_tensor.convert %da : tensor<5xf32> to tensor<5xf32, #SV>
  // CHECK: ( 2, 0, 6, 0, 0 )
  %1 = call @scale(%a, %do) : (tensor<5xf32, #SV>, tensor<5xf32>) -> tensor<5xf32>
  %v1 = vector.transfer_read %1[%c0], %f0 : tensor<5xf32>, vector<5xf32>
  vector.print %v1 : vector<5xf32>
  // CHECK-NEXT: ( 11, 20, 33, 40, 50 )
  %2 = call @update(%a, %do) : (tensor<5xf32, #SV>, tensor<5xf32>) -> tensor<5xf32>
  %v2 = vector.transfer_read %2[%c0], %f0 : tensor<5xf32>, vector<5xf32>
  vector.print %v2 : vector<5xf32>
  // CHECK-NEXT: ( ( 0, 5 ), ( 6, 0 ) )
  %dm = arith.constant dense<[[0, 5], [6, 0]]> : tensor<2x2xi32>
  %m = sparse_tensor.convert %dm : tensor<2x2xi32> to tensor<2x2xi32, #CSR>
  %d7 = arith.constant dense<77> : tensor<2x2xi32>
  %3 = call @stored(%m, %d7) : (tensor<2x2xi32, #CSR>, tensor<2x2xi32>) -> tensor<2x2xi32>
  %v3 = vector.transfer_read %3[%c0, %c0], %i0 : tensor<2x2xi32>, vector<2x2xi32>
  vector.print %v3 : vector<2x2xi32>
  // CHECK: nse = 2
  // CHECK: crd[0] : ( 0, 2 )
  // CHECK: values : ( 10, 90 )
  %4 = call @product(%da, %do) : (tensor<5xf32>, tensor<5xf32>) -> tensor<5xf32, #SV>
  sparse_tensor.print %4 : tensor<5xf32, #SV>
  // CHECK: nse = 2
  // CHECK: values : ( 0, 6 )
  %dr = arith.constant dense<[[0.0, 0.0, 0.0], [1.0, 2.0, 3.0]]> : tensor<2x3xf32>
  %5 = call @rows(%dr) : (tensor<2x3xf32>) -> tensor<2xf32, #SV>
  sparse_tensor.print %5 : tensor<2xf32, #SV>
  return
}
