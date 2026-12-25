// lowered: affine.if, its integer set's constraints (>= 0 and == 0, on dimensions and symbols, a negated dimension) as compares
// joined by and, its results by its regions' affine.yield (LowerAffine's AffineIfLowering; doc/core/SPEC.md §35.2;
// mlir-ops-1225). Refused before by name (op:affine.if). For i in 0..6 and s = 4: inside [2, s] gives i * 10, else -1; the
// equality i == 3 prints 333; a set of a symbol alone (s - 4 == 0) holds.
// RUN: mlir-opt %s -test-lower-to-llvm | mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils,%mlir_runner_utils | FileCheck %s
#band = affine_set<(d0)[s0] : (d0 - 2 >= 0, -d0 + s0 >= 0)>
func.func @main() {
  %s = arith.constant 4 : index
  affine.for %i = 0 to 6 {
    %r = affine.if #band(%i)[%s] -> i64 {
      %v = arith.index_cast %i : index to i64
      %t = arith.constant 10 : i64
      %p = arith.muli %v, %t : i64
      affine.yield %p : i64
    } else {
      %m = arith.constant -1 : i64
      affine.yield %m : i64
    }
    vector.print %r : i64
    affine.if affine_set<(d0) : (d0 - 3 == 0)>(%i) {
      %k = arith.constant 333 : i64
      vector.print %k : i64
    }
  }
  affine.if affine_set<()[s0] : (s0 - 4 == 0)>()[%s] {
    %k = arith.constant 4444 : i64
    vector.print %k : i64
  }
  return
}
// CHECK:      -1
// CHECK-NEXT: -1
// CHECK-NEXT: 20
// CHECK-NEXT: 30
// CHECK-NEXT: 333
// CHECK-NEXT: 40
// CHECK-NEXT: -1
// CHECK-NEXT: 4444
