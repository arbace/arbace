// lowered: Linalg's elementwise named ops of the YAML (add, sub, mul, div, div_unsigned, max, min, square, select, negf
// here; exp, abs and the rest alike) as linalg.generic of identity maps over the output's rank, the payload the op's own region (the body
// LinalgNamedStructuredOps.yaml gives it, which the reader builds; doc/core/SPEC.md §35.2; mlir-ops-1225), on memrefs and on
// tensors. Refused before by name (op:linalg.add). a = (7, -3, 10, 4), b = (2, 5, -6, 4): sub ( 5, -8, 16, 0 ), mul ( 14, -15,
// -60, 16 ), div ( 3, 0, -1, 1 ), div_unsigned of a by b as unsigned: 7/2 = 3, (2^32-3)/5 = 858993458, 10/(2^32-6) = 0, 1;
// max ( 7, 5, 10, 4 ), min ( 2, -3, -6, 4 ); on tensors add ( 9, 2, 4, 8 ); negf of (1.5, -2) ( -1.5, 2 ), its square
// ( 2.25, 4 ) (square takes floats alone: buildUnaryFn); select by (1, 0, 0, 1) of a, b: ( 7, 5, -6, 4 ).
// RUN: mlir-opt %s -one-shot-bufferize="bufferize-function-boundaries" -test-lower-to-llvm | mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils,%mlir_runner_utils | FileCheck %s
func.func @show(%m: memref<4xi32>) {
  %c0 = arith.constant 0 : index
  %z = arith.constant 0 : i32
  %v = vector.transfer_read %m[%c0], %z : memref<4xi32>, vector<4xi32>
  vector.print %v : vector<4xi32>
  return
}
func.func @main() {
  %a = memref.alloc() : memref<4xi32>
  %b = memref.alloc() : memref<4xi32>
  %o = memref.alloc() : memref<4xi32>
  %c0 = arith.constant 0 : index
  %va = arith.constant dense<[7, -3, 10, 4]> : vector<4xi32>
  %vb = arith.constant dense<[2, 5, -6, 4]> : vector<4xi32>
  vector.transfer_write %va, %a[%c0] : vector<4xi32>, memref<4xi32>
  vector.transfer_write %vb, %b[%c0] : vector<4xi32>, memref<4xi32>
  linalg.sub ins(%a, %b : memref<4xi32>, memref<4xi32>) outs(%o : memref<4xi32>)
  // CHECK: ( 5, -8, 16, 0 )
  call @show(%o) : (memref<4xi32>) -> ()
  linalg.mul ins(%a, %b : memref<4xi32>, memref<4xi32>) outs(%o : memref<4xi32>)
  // CHECK: ( 14, -15, -60, 16 )
  call @show(%o) : (memref<4xi32>) -> ()
  linalg.div ins(%a, %b : memref<4xi32>, memref<4xi32>) outs(%o : memref<4xi32>)
  // CHECK: ( 3, 0, -1, 1 )
  call @show(%o) : (memref<4xi32>) -> ()
  linalg.div_unsigned ins(%a, %b : memref<4xi32>, memref<4xi32>) outs(%o : memref<4xi32>)
  // CHECK: ( 3, 858993458, 0, 1 )
  call @show(%o) : (memref<4xi32>) -> ()
  linalg.max ins(%a, %b : memref<4xi32>, memref<4xi32>) outs(%o : memref<4xi32>)
  // CHECK: ( 7, 5, 10, 4 )
  call @show(%o) : (memref<4xi32>) -> ()
  linalg.min ins(%a, %b : memref<4xi32>, memref<4xi32>) outs(%o : memref<4xi32>)
  // CHECK: ( 2, -3, -6, 4 )
  call @show(%o) : (memref<4xi32>) -> ()
  %k = memref.alloc() : memref<4xi1>
  %vk = arith.constant dense<[true, false, false, true]> : vector<4xi1>
  vector.transfer_write %vk, %k[%c0] : vector<4xi1>, memref<4xi1>
  linalg.select ins(%k, %a, %b : memref<4xi1>, memref<4xi32>, memref<4xi32>) outs(%o : memref<4xi32>)
  // CHECK: ( 7, 5, -6, 4 )
  call @show(%o) : (memref<4xi32>) -> ()
  %c7 = arith.constant 7 : i32
  %cm3 = arith.constant -3 : i32
  %c10 = arith.constant 10 : i32
  %c4 = arith.constant 4 : i32
  %ta = tensor.from_elements %c7, %cm3, %c10, %c4 : tensor<4xi32>
  %tb = bufferization.to_tensor %b restrict : memref<4xi32> to tensor<4xi32>
  %e = tensor.empty() : tensor<4xi32>
  %sum = linalg.add ins(%ta, %tb : tensor<4xi32>, tensor<4xi32>) outs(%e : tensor<4xi32>) -> tensor<4xi32>
  %zi = arith.constant 0 : i32
  %vs = vector.transfer_read %sum[%c0], %zi : tensor<4xi32>, vector<4xi32>
  // CHECK: ( 9, 2, 4, 8 )
  vector.print %vs : vector<4xi32>
  %f15 = arith.constant 1.5 : f32
  %fm2 = arith.constant -2.0 : f32
  %f = tensor.from_elements %f15, %fm2 : tensor<2xf32>
  %ef = tensor.empty() : tensor<2xf32>
  %neg = linalg.negf ins(%f : tensor<2xf32>) outs(%ef : tensor<2xf32>) -> tensor<2xf32>
  %zf = arith.constant 0.0 : f32
  %vn = vector.transfer_read %neg[%c0], %zf : tensor<2xf32>, vector<2xf32>
  // CHECK: ( -1.5, 2 )
  vector.print %vn : vector<2xf32>
  %sq = linalg.square ins(%f : tensor<2xf32>) outs(%ef : tensor<2xf32>) -> tensor<2xf32>
  %vq = vector.transfer_read %sq[%c0], %zf : tensor<2xf32>, vector<2xf32>
  // CHECK: ( 2.25, 4 )
  vector.print %vq : vector<2xf32>
  memref.dealloc %a : memref<4xi32>
  memref.dealloc %o : memref<4xi32>
  memref.dealloc %k : memref<4xi1>
  return
}
