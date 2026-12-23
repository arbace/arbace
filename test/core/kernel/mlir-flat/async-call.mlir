// an async.call's coroutine starts in its caller (doc/core/SPEC.md §35.13): it runs up to its first wait before the caller's
// next operation, so the callee's print, after a loop of calls, comes before the caller's; the control call-thread starts it
// on a thread of its own, the caller going on at once
// RUN: mlir-opt %s -pass-pipeline="builtin.module(async-func-to-async-runtime,async-to-async-runtime,convert-async-to-llvm,convert-scf-to-cf,convert-func-to-llvm,convert-arith-to-llvm,convert-cf-to-llvm,reconcile-unrealized-casts)" | mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils,%mlir_runner_utils,%mlir_async_runtime | FileCheck %s
func.func @idle(%i: index) -> index {
  return %i : index
}
async.func @callee(%t: !async.token) -> !async.value<i64> {
  %c0 = arith.constant 0 : index
  %c1 = arith.constant 1 : index
  %c64 = arith.constant 64 : index
  scf.for %i = %c0 to %c64 step %c1 {
    %x = func.call @idle(%i) : (index) -> index
  }
  %one = arith.constant 1 : i64
  vector.print %one : i64
  async.await %t : !async.token
  %three = arith.constant 3 : i64
  return %three : i64
}
func.func @main() {
  %t = async.execute { async.yield }
  %v = async.call @callee(%t) : (!async.token) -> !async.value<i64>
  %two = arith.constant 2 : i64
  vector.print %two : i64
  %r = async.await %v : !async.value<i64>
  vector.print %r : i64
  return
}
// CHECK: 1
// CHECK-NEXT: 2
// CHECK-NEXT: 3
