// mlir-verify-road-1224's fixture (Arbace's own, LICENSE.md): scf.yield's type in scf.if against its results
// mlir-opt, by reading its source at llvmorg-23.1.5 (no mlir-opt here): error 12:8: 'scf.if' op along control flow edge from Operation scf.yield to Operation scf.if: successor operand type #0 'i32' should match successor input type #0 'i64' (mlir/lib/Interfaces/ControlFlowInterfaces.cpp:216, detail::verifyRegionBranchOpInterface)
// RUN: mlir-opt %s -test-lower-to-llvm | \
// RUN: mlir-runner -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s
// CHECK: mlir-opt refuses this module
func.func @main() {
  %t = arith.constant true
  %a = arith.constant 1 : i64
  %b = arith.constant 2 : i32
  %r = scf.if %t -> (i64) {
    scf.yield %a : i64
  } else {
    scf.yield %b : i32
  }
  vector.print %r : i64
  return
}
