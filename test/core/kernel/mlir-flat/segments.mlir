// a coordinate stored twice where a level is not unique (doc/core/SPEC.md §35.8): MLIR's loops, a kernel's, foreach's and a
// conversion's, stand at the first of a segment of equal coordinates and step over the others (SparseTensorIterator.cpp's
// DedupIterator, which makeSimpleIterator gives every such level); the storage holds both
// RUN: mlir-opt %s --sparsifier | mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils,%mlir_runner_utils | FileCheck %s
#COON = #sparse_tensor.encoding<{ map = (i, j) -> (i : compressed(nonunique), j : singleton(nonunique)) }>
#CSR = #sparse_tensor.encoding<{ map = (i, j) -> (i : dense, j : compressed) }>
#rr = { indexing_maps = [affine_map<(i, j) -> (i, j)>, affine_map<(i, j) -> ()>], iterator_types = ["reduction", "reduction"] }
func.func @sum(%a: tensor<3x3xf32, #COON>, %i: tensor<f32>) -> tensor<f32> {
  %0 = linalg.generic #rr ins(%a : tensor<3x3xf32, #COON>) outs(%i : tensor<f32>) {
  ^bb0(%x: f32, %z: f32):
    %1 = arith.addf %x, %z : f32
    linalg.yield %1 : f32
  } -> tensor<f32>
  return %0 : tensor<f32>
}
func.func @main() {
  %f0 = arith.constant 0.0 : f32
  %p = arith.constant dense<[0, 4]> : tensor<2xindex>
  %c = arith.constant dense<[0, 2, 1, 1, 1, 1, 2, 0]> : tensor<8xindex>
  %v = arith.constant dense<[1.0, 10.0, 100.0, 1000.0]> : tensor<4xf32>
  %s = sparse_tensor.assemble (%p, %c), %v : (tensor<2xindex>, tensor<8xindex>), tensor<4xf32> to tensor<3x3xf32, #COON>
  // CHECK: nse = 4
  // CHECK: values : ( 1, 10, 100, 1000 )
  sparse_tensor.print %s : tensor<3x3xf32, #COON>
  // CHECK: {{^}}1011{{$}}
  %z = arith.constant dense<0.0> : tensor<f32>
  %1 = call @sum(%s, %z) : (tensor<3x3xf32, #COON>, tensor<f32>) -> tensor<f32>
  %e1 = tensor.extract %1[] : tensor<f32>
  vector.print %e1 : f32
  // CHECK-NEXT: {{^}}1011{{$}}
  %n = sparse_tensor.foreach in %s init(%f0) : tensor<3x3xf32, #COON>, f32 -> f32 do {
  ^bb0(%i: index, %j: index, %x: f32, %t: f32):
    %u = arith.addf %t, %x : f32
    sparse_tensor.yield %u : f32
  }
  vector.print %n : f32
  // CHECK: nse = 3
  // CHECK: values : ( 1, 10, 1000 )
  %r = sparse_tensor.convert %s : tensor<3x3xf32, #COON> to tensor<3x3xf32, #CSR>
  sparse_tensor.print %r : tensor<3x3xf32, #CSR>
  return
}
