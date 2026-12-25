// lowered: discardable attributes of a dialect MLIR does not have (`my.`), on the module, a function, an argument, a result
// and an operation, which MLIR carries and no pass reads (attrs/foreign?; doc/core/SPEC.md §35.3; mlir-ops-1225). Refused
// before as "the lowering does not know"; one of a dialect MLIR has stays refused (refused-unknown.mlir's test.wraps).
// RUN: mlir-opt %s -test-lower-to-llvm | mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils,%mlir_runner_utils | FileCheck %s
module attributes {my.top = "t", my.unit} {
  func.func private @twice(%x: i32 {my.arg = 1 : i64}) -> (i32 {my.res = "r"}) attributes {my.list = [1, "two"], my.map = affine_map<(d0) -> (d0 * 2)>} {
    %y = arith.addi %x, %x {my.dict = {a = 1 : i8, b = true}} : i32
    return %y : i32
  }
  func.func @main() {
    %a = arith.constant 21 : i32
    %r = func.call @twice(%a) {my.site} : (i32) -> i32
    // CHECK: 42
    vector.print %r : i32
    return
  }
}
