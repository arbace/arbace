// mlir-diff int 169 (arbace.kernel.mlirdiff)
// RUN: mlir-runner %s -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils,%mlir_runner_utils | FileCheck %s --match-full-lines
func.func @k(%a0: i8, %a1: i32, %a2: i7, %a3: i33) {
  %v1 = arith.constant true
  %v2 = arith.select %v1, %a3, %a3 : i33
  %v3 = arith.index_cast %a2 : i7 to index
  %v4 = arith.xori %a2, %a2 : i7
  %v5, %v6 = arith.mulsi_extended %a3, %a3 : i33
  %v7 = arith.cmpi ne, %a0, %a0 : i8
  %v8 = arith.extui %v4 : i7 to i32
  %v9 = arith.minsi %a2, %v4 : i7
  %v10 = arith.constant 7 : i32
  %v11 = arith.andi %a1, %v10 : i32
  %v12 = math.ipowi %a1, %v11 : i32
  %v13 = arith.select %v7, %v4, %a2 : i7
  %v14 = arith.index_cast %v5 : i33 to index
  vector.print %v7 : i1
  vector.print %a0 : i8
  vector.print %a1 : i32
  vector.print %v8 : i32
  vector.print %v12 : i32
  vector.print %a2 : i7
  vector.print %v4 : i7
  vector.print %v9 : i7
  vector.print %v13 : i7
  vector.print %a3 : i33
  vector.print %v2 : i33
  vector.print %v5 : i33
  vector.print %v6 : i33
  vector.print %v3 : index
  vector.print %v14 : index
  return
}
func.func @main() {
  %v100001 = arith.constant 3 : i8
  %v100002 = arith.constant -1 : i32
  %v100003 = arith.constant -40 : i7
  %v100004 = arith.constant -4294967295 : i33
  func.call @k(%v100001, %v100002, %v100003, %v100004) : (i8, i32, i7, i33) -> ()
  %v100005 = arith.constant true
  %v100006 = arith.select %v100005, %v100004, %v100004 : i33
  %v100007 = arith.index_cast %v100003 : i7 to index
  %v100008 = arith.xori %v100003, %v100003 : i7
  %v100009, %v100010 = arith.mulsi_extended %v100004, %v100004 : i33
  %v100011 = arith.cmpi ne, %v100001, %v100001 : i8
  %v100012 = arith.extui %v100008 : i7 to i32
  %v100013 = arith.minsi %v100003, %v100008 : i7
  %v100014 = arith.constant 7 : i32
  %v100015 = arith.andi %v100002, %v100014 : i32
  %v100016 = math.ipowi %v100002, %v100015 : i32
  %v100017 = arith.select %v100011, %v100008, %v100003 : i7
  %v100018 = arith.index_cast %v100009 : i33 to index
  vector.print %v100011 : i1
  vector.print %v100001 : i8
  vector.print %v100002 : i32
  vector.print %v100012 : i32
  vector.print %v100016 : i32
  vector.print %v100003 : i7
  vector.print %v100008 : i7
  vector.print %v100013 : i7
  vector.print %v100017 : i7
  vector.print %v100004 : i33
  vector.print %v100006 : i33
  vector.print %v100009 : i33
  vector.print %v100010 : i33
  vector.print %v100007 : index
  vector.print %v100018 : index
  return
}
func.func private @printMemrefI16(memref<*xi16>) attributes { llvm.emit_c_interface }
func.func private @printMemrefI32(memref<*xi32>) attributes { llvm.emit_c_interface }
func.func private @printMemrefI64(memref<*xi64>) attributes { llvm.emit_c_interface }
// CHECK: 0
// CHECK-NEXT: 3
// CHECK-NEXT: -1
// CHECK-NEXT: 0
// CHECK-NEXT: -1
// CHECK-NEXT: -40
// CHECK-NEXT: 0
// CHECK-NEXT: -40
// CHECK-NEXT: -40
// CHECK-NEXT: -4294967295
// CHECK-NEXT: -4294967295
// CHECK-NEXT: 1
// CHECK-NEXT: 2147483647
// CHECK-NEXT: 18446744073709551576
// CHECK-NEXT: 1
// CHECK-NEXT: 0
// CHECK-NEXT: 3
// CHECK-NEXT: -1
// CHECK-NEXT: 0
// CHECK-NEXT: -1
// CHECK-NEXT: -40
// CHECK-NEXT: 0
// CHECK-NEXT: -40
// CHECK-NEXT: -40
// CHECK-NEXT: -4294967295
// CHECK-NEXT: -4294967295
// CHECK-NEXT: 1
// CHECK-NEXT: 2147483647
// CHECK-NEXT: 18446744073709551576
// CHECK-NEXT: 1
