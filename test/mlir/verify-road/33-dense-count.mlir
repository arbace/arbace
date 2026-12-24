// mlir-verify-road-1224's fixture (Arbace's own, LICENSE.md): a dense attribute's element count against its type's shape
// mlir-opt, by reading its source at llvmorg-23.1.5 (no mlir-opt here): error 9:23: inferred shape of elements literal ([3]) does not match type ([4]) (mlir/lib/AsmParser/AttributeParser.cpp:553, the parser)
// RUN: mlir-opt %s -test-lower-to-llvm | \
// RUN: mlir-runner -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s
// CHECK: mlir-opt refuses this module
func.func @main() {
  %v = arith.constant dense<[1, 2, 3]> : vector<4xi64>
  vector.print %v : vector<4xi64>
  return
}
