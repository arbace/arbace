// mlir-verify-road-1224's fixture (Arbace's own, LICENSE.md): scf.yield's type in scf.for against its iter_args
// mlir-opt, by reading its source at llvmorg-23.1.5 (no mlir-opt here): error 14:8: 'scf.for' op along control flow edge from Operation scf.yield to Region #0: successor operand type #0 'i32' should match successor input type #0 'i64' (mlir/lib/Interfaces/ControlFlowInterfaces.cpp:216, detail::verifyRegionBranchOpInterface)
// RUN: mlir-opt %s -test-lower-to-llvm | \
// RUN: mlir-runner -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s
// CHECK: mlir-opt refuses this module
func.func @main() {
  %c0 = arith.constant 0 : index
  %c1 = arith.constant 1 : index
  %c4 = arith.constant 4 : index
  %z = arith.constant 0 : i64
  %one = arith.constant 1 : i32
  %r = scf.for %i = %c0 to %c4 step %c1 iter_args(%acc = %z) -> (i64) {
    scf.yield %one : i32
  }
  vector.print %r : i64
  return
}
