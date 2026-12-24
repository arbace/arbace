// mlir-verify-road-1224's fixture (Arbace's own, LICENSE.md): a private function declaration (no body) called: mlir-opt verifies it; the JIT's link refuses
// mlir-opt, by reading its source at llvmorg-23.1.5 (no mlir-opt here): valid: mlir-opt verifies it (SymbolInterfaces.td:171-172 refuses public declarations only); the JIT's link would not find @ext
// RUN: mlir-opt %s -test-lower-to-llvm | \
// RUN: mlir-runner -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s
// CHECK: mlir-opt refuses this module
func.func private @ext(i64) -> i64
func.func @main() {
  %c = arith.constant 7 : i64
  %r = func.call @ext(%c) : (i64) -> i64
  vector.print %r : i64
  return
}
