// mlir-runner's own checks of the entry before anything runs (doc/core/SPEC.md §35.12; JitRunner.cpp): the error on stderr,
// status 1; a func.func entry is the llvm.func func-to-llvm makes of it. The control runner-status exits 0 after the error
// RUN: mlir-opt %s -test-lower-to-llvm | mlir-runner -e ok -entry-point-result=i32 | FileCheck %s --check-prefix=OK
// RUN: mlir-opt %s -test-lower-to-llvm | not mlir-runner -e ok -entry-point-result=i64 2>&1 | FileCheck %s --check-prefix=I64
// RUN: mlir-opt %s -test-lower-to-llvm | not mlir-runner -e two -entry-point-result=i32 2>&1 | FileCheck %s --check-prefix=TWO
// RUN: mlir-opt %s -test-lower-to-llvm | not mlir-runner -e takes -entry-point-result=void 2>&1 | FileCheck %s --check-prefix=ARGS
// RUN: mlir-opt %s -test-lower-to-llvm | not mlir-runner -e nobody -entry-point-result=void 2>&1 | FileCheck %s --check-prefix=NONE
// RUN: mlir-opt %s -test-lower-to-llvm | not mlir-runner -e ok -entry-point-result=f64 2>&1 | FileCheck %s --check-prefix=TYPE
// RUN: mlir-opt %s -test-lower-to-llvm | not mlir-runner -e ok -entry-point-result=f32 2>&1 | FileCheck %s --check-prefix=F32

// OK: 7
// I64: Error: only single i64 function result supported
// TWO: Error: only single i32 function result supported
// ARGS: Error: JIT can't invoke a main function expecting arguments
// NONE: Error: entry point not found
// TYPE: Error: unsupported function type
// F32: Error: only single f32 function result supported
func.func @ok() -> i32 {
  %c = arith.constant 7 : i32
  return %c : i32
}
func.func @two() -> (i32, i32) {
  %c = arith.constant 7 : i32
  return %c, %c : i32, i32
}
func.func @takes(%a: i32) {
  return
}
func.func private @nobody()
