// mlir-verify-road-1224's fixture (Arbace's own, LICENSE.md): a dense attribute's element past its element type
// mlir-opt, by reading its source at llvmorg-23.1.5 (no mlir-opt here): error 9:33: integer constant out of range for type (mlir/lib/AsmParser/AttributeParser.cpp:658, the parser)
// RUN: mlir-opt %s -test-lower-to-llvm | \
// RUN: mlir-runner -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s
// CHECK: mlir-opt refuses this module
func.func @main() {
  %v = arith.constant dense<[1, 300]> : vector<2xi8>
  vector.print %v : vector<2xi8>
  return
}
