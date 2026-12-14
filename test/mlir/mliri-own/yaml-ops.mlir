// mliri's own test (queue 633, N2; doc/mlir/MLIRI.md §4, "Linalg's YAML ops"): Linalg's YAML ops outside the Integration
// tests' top level, their indexing maps and index attributes from the driver's table (LinalgNamedStructuredOps.yaml at the
// pin through arbace.mlir.linalg-yaml), their bodies the generic print's regions. The CHECK lines are computed by hand:
// pooling_nhwc_max over 1..16 (4x4, a 2x2 window, stride 1), pooling_nhwc_sum (stride 2), depthwise_conv_1d_nwc_wc
// (out[w] = in[w] * 1 + in[w + 1] * 10), quantized_matmul ((a - 1) * (b - 2)). Arbace's own (LICENSE.md).
// RUN: mlir-opt %s -one-shot-bufferize="bufferize-function-boundaries" -convert-linalg-to-loops -test-lower-to-llvm | \
// RUN: mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils,%mlir_runner_utils | FileCheck %s

func.func @main() {
  %in = arith.constant dense<[[[[1.0], [2.0], [3.0], [4.0]], [[5.0], [6.0], [7.0], [8.0]], [[9.0], [10.0], [11.0], [12.0]], [[13.0], [14.0], [15.0], [16.0]]]]> : tensor<1x4x4x1xf32>
  %win = tensor.empty() : tensor<2x2xf32>
  %z = arith.constant 0.0 : f32
  %e = tensor.empty() : tensor<1x3x3x1xf32>
  %o0 = linalg.fill ins(%z : f32) outs(%e : tensor<1x3x3x1xf32>) -> tensor<1x3x3x1xf32>
  %max = linalg.pooling_nhwc_max {dilations = dense<1> : tensor<2xi64>, strides = dense<1> : tensor<2xi64>}
    ins(%in, %win : tensor<1x4x4x1xf32>, tensor<2x2xf32>) outs(%o0 : tensor<1x3x3x1xf32>) -> tensor<1x3x3x1xf32>
  %u = tensor.cast %max : tensor<1x3x3x1xf32> to tensor<*xf32>
  call @printMemrefF32(%u) : (tensor<*xf32>) -> ()
  %e1 = tensor.empty() : tensor<1x2x2x1xf32>
  %o1 = linalg.fill ins(%z : f32) outs(%e1 : tensor<1x2x2x1xf32>) -> tensor<1x2x2x1xf32>
  %sum = linalg.pooling_nhwc_sum {dilations = dense<1> : tensor<2xi64>, strides = dense<2> : tensor<2xi64>}
    ins(%in, %win : tensor<1x4x4x1xf32>, tensor<2x2xf32>) outs(%o1 : tensor<1x2x2x1xf32>) -> tensor<1x2x2x1xf32>
  %u2 = tensor.cast %sum : tensor<1x2x2x1xf32> to tensor<*xf32>
  call @printMemrefF32(%u2) : (tensor<*xf32>) -> ()
  %k = arith.constant dense<[[1.0], [10.0]]> : tensor<2x1xf32>
  %e3 = tensor.empty() : tensor<1x3x1xf32>
  %o3 = linalg.fill ins(%z : f32) outs(%e3 : tensor<1x3x1xf32>) -> tensor<1x3x1xf32>
  %in1 = arith.constant dense<[[[1.0], [2.0], [3.0], [4.0]]]> : tensor<1x4x1xf32>
  %dw = linalg.depthwise_conv_1d_nwc_wc {dilations = dense<1> : tensor<1xi64>, strides = dense<1> : tensor<1xi64>}
    ins(%in1, %k : tensor<1x4x1xf32>, tensor<2x1xf32>) outs(%o3 : tensor<1x3x1xf32>) -> tensor<1x3x1xf32>
  %u3 = tensor.cast %dw : tensor<1x3x1xf32> to tensor<*xf32>
  call @printMemrefF32(%u3) : (tensor<*xf32>) -> ()
  %a = arith.constant dense<[[3, 4], [5, 6]]> : tensor<2x2xi8>
  %b = arith.constant dense<[[1, 2], [3, 4]]> : tensor<2x2xi8>
  %azp = arith.constant 1 : i32
  %bzp = arith.constant 2 : i32
  %zi = arith.constant 0 : i32
  %e4 = tensor.empty() : tensor<2x2xi32>
  %o4 = linalg.fill ins(%zi : i32) outs(%e4 : tensor<2x2xi32>) -> tensor<2x2xi32>
  %q = linalg.quantized_matmul ins(%a, %b, %azp, %bzp : tensor<2x2xi8>, tensor<2x2xi8>, i32, i32) outs(%o4 : tensor<2x2xi32>) -> tensor<2x2xi32>
  %u4 = tensor.cast %q : tensor<2x2xi32> to tensor<*xi32>
  call @printMemrefI32(%u4) : (tensor<*xi32>) -> ()
  return
}
func.func private @printMemrefF32(%ptr : tensor<*xf32>)
func.func private @printMemrefI32(%ptr : tensor<*xi32>)

// CHECK: Unranked Memref {{.*}} sizes = [1, 3, 3, 1]
// CHECK-NEXT: {{\[\[\[\[}}6],
// CHECK-NEXT:    [7],
// CHECK-NEXT:    [8]],
// CHECK-NEXT:   {{\[\[}}10],
// CHECK-NEXT:    [11],
// CHECK-NEXT:    [12]],
// CHECK-NEXT:   {{\[\[}}14],
// CHECK-NEXT:    [15],
// CHECK-NEXT:    [16]]]]
// CHECK: Unranked Memref {{.*}} sizes = [1, 2, 2, 1]
// CHECK-NEXT: {{\[\[\[\[}}14],
// CHECK-NEXT:    [22]],
// CHECK-NEXT:   {{\[\[}}46],
// CHECK-NEXT:    [54]]]]
// CHECK: Unranked Memref {{.*}} sizes = [1, 3, 1]
// CHECK-NEXT: {{\[\[\[}}21],
// CHECK-NEXT:   [32],
// CHECK-NEXT:   [43]]]
// CHECK: Unranked Memref {{.*}} sizes = [2, 2]
// CHECK-NEXT: {{\[\[}}1,   6],
// CHECK-NEXT:  [1,   10]]
