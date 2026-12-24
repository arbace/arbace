// mlir-verify-road-1224's fixture (Arbace's own, LICENSE.md): an integer literal past its type
// mlir-opt, by reading its source at llvmorg-23.1.5 (no mlir-opt here): error 9:23: integer constant out of range for attribute (mlir/lib/AsmParser/AttributeParser.cpp:441, the parser)
// RUN: mlir-opt %s -test-lower-to-llvm | \
// RUN: mlir-runner -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s
// CHECK: mlir-opt refuses this module
func.func @main() {
  %c = arith.constant 300 : i8
  vector.print %c : i8
  return
}
