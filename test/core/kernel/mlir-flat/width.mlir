// a coordinate past the width its encoding gives it stops the program (doc/core/SPEC.md §35.8; Storage.h's checkOverflowCast
// asserts there); 255 is the largest of 8 bits, and is stored
// RUN: mlir-opt %s --sparsifier | not --crash mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils,%mlir_runner_utils 2>&1 | FileCheck %s
#SV8 = #sparse_tensor.encoding<{ map = (i) -> (i : compressed), posWidth = 8, crdWidth = 8 }>
func.func @main() {
  %c255 = arith.constant 255 : index
  %c300 = arith.constant 300 : index
  %f1 = arith.constant 1.0 : f32
  %d = arith.constant dense<0.0> : tensor<400xf32>
  %a = tensor.insert %f1 into %d[%c255] : tensor<400xf32>
  %s = sparse_tensor.convert %a : tensor<400xf32> to tensor<400xf32, #SV8>
  %n = sparse_tensor.number_of_entries %s : tensor<400xf32, #SV8>
  // CHECK: {{^}}1{{$}}
  vector.print %n : index
  %b = tensor.insert %f1 into %a[%c300] : tensor<400xf32>
  // CHECK-NEXT: sparse_tensor: a coordinate of 300, past its width of 8 bits
  %t = sparse_tensor.convert %b : tensor<400xf32> to tensor<400xf32, #SV8>
  %m = sparse_tensor.number_of_entries %t : tensor<400xf32, #SV8>
  vector.print %m : index
  return
}
