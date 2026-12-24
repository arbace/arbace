// linalg's payload casts on the core (doc/core/SPEC.md §35): cast_unsigned read, a copy's operand widened by its sign (a fill's value
// is of the output's element type, LinalgInterfaces.cpp:1146-1149, 1166: mlir-opt refuses the widening fill this file held until
// mlir-verify-road-1224)
// RUN: mlir-opt %s -test-lower-to-llvm | mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils,%mlir_runner_utils | FileCheck %s
func.func @main() {
  %c0 = arith.constant 0 : index
  %c1 = arith.constant 1 : index
  %x = arith.constant -56 : i8
  %one = arith.constant 1 : i8
  %z = arith.constant 0 : i32
  %a = memref.alloc() : memref<1x1xi8>
  %b = memref.alloc() : memref<1x1xi8>
  %c = memref.alloc() : memref<1x1xi32>
  memref.store %x, %a[%c0, %c0] : memref<1x1xi8>
  memref.store %one, %b[%c0, %c0] : memref<1x1xi8>
  memref.store %z, %c[%c0, %c0] : memref<1x1xi32>
  // CHECK: 200
  linalg.matmul {cast = #linalg.type_fn<cast_unsigned>} ins(%a, %b : memref<1x1xi8>, memref<1x1xi8>) outs(%c : memref<1x1xi32>)
  %0 = memref.load %c[%c0, %c0] : memref<1x1xi32>
  vector.print %0 : i32
  // accumulated: 200 - 56
  // CHECK-NEXT: 144
  linalg.matmul ins(%a, %b : memref<1x1xi8>, memref<1x1xi8>) outs(%c : memref<1x1xi32>)
  %1 = memref.load %c[%c0, %c0] : memref<1x1xi32>
  vector.print %1 : i32
  // CHECK-NEXT: ( -1, -1 )
  %m1 = arith.constant -1 : i32
  %d = memref.alloc() : memref<2xi64>
  // linalg.fill takes its value of the output's element type (LinalgInterfaces.cpp:1146-1149, 1166): widened first
  %m1w = arith.extsi %m1 : i32 to i64
  linalg.fill ins(%m1w : i64) outs(%d : memref<2xi64>)
  %2 = vector.load %d[%c0] : memref<2xi64>, vector<2xi64>
  vector.print %2 : vector<2xi64>
  %s = memref.alloc() : memref<2xi32>
  %c7 = arith.constant 7 : i32
  memref.store %m1, %s[%c0] : memref<2xi32>
  memref.store %c7, %s[%c1] : memref<2xi32>
  // CHECK-NEXT: ( -1, 7 )
  linalg.copy ins(%s : memref<2xi32>) outs(%d : memref<2xi64>)
  %3 = vector.load %d[%c0] : memref<2xi64>, vector<2xi64>
  vector.print %3 : vector<2xi64>
  // CHECK-NEXT: ( 4294967295, 7 )
  linalg.copy {cast = #linalg.type_fn<cast_unsigned>} ins(%s : memref<2xi32>) outs(%d : memref<2xi64>)
  %4 = vector.load %d[%c0] : memref<2xi64>, vector<2xi64>
  vector.print %4 : vector<2xi64>
  // CHECK-NEXT: ( 7, 7 )
  %f = memref.alloc() : memref<2xf32>
  %c7f = arith.sitofp %c7 : i32 to f32
  linalg.fill ins(%c7f : f32) outs(%f : memref<2xf32>)
  %5 = vector.load %f[%c0] : memref<2xf32>, vector<2xf32>
  vector.print %5 : vector<2xf32>
  // on i1 the sum is an or: true or (true and true)
  // CHECK-NEXT: 1
  %t = arith.constant true
  %p = memref.alloc() : memref<1x1xi1>
  memref.store %t, %p[%c0, %c0] : memref<1x1xi1>
  linalg.matmul ins(%p, %p : memref<1x1xi1>, memref<1x1xi1>) outs(%p : memref<1x1xi1>)
  %6 = memref.load %p[%c0, %c0] : memref<1x1xi1>
  vector.print %6 : i1
  return
}
