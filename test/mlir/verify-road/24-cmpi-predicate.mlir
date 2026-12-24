// mlir-verify-road-1224's fixture (Arbace's own, LICENSE.md): arith.cmpi's predicate attribute out of its enum's range (generic form)
// mlir-opt, by reading its source at llvmorg-23.1.5 (no mlir-opt here): error 11:8: invalid properties {predicate = 12 : i64} for op arith.cmpi: Invalid attribute `predicate` in property conversion: 12 : i64 (mlir/lib/AsmParser/Parser.cpp:1608 and mlir/tools/mlir-tblgen/OpDefinitionsGen.cpp:1522, the properties' conversion)
// RUN: mlir-opt %s -test-lower-to-llvm | \
// RUN: mlir-runner -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s
// CHECK: mlir-opt refuses this module
func.func @main() {
  %a = arith.constant 40 : i64
  %b = arith.constant 2 : i64
  %p = "arith.cmpi"(%a, %b) <{predicate = 12 : i64}> : (i64, i64) -> i1
  vector.print %p : i1
  return
}
