// mlir-verify-road-1224's fixture (Arbace's own, LICENSE.md): a function's block with no terminator
// mlir-opt, by reading its source at llvmorg-23.1.5 (no mlir-opt here): error 13:3: block with no terminator, has "llvm.call"() <{CConv = #llvm.cconv<ccc>, TailCallKind = #llvm.tailcallkind<none>, callee = @printNewline, fastmathFlags = #llvm.fastmath<none>, op_bundle_sizes = array<i32>, operandSegmentSizes = array<i32: 0, 0>}> : () -> () (mlir/lib/IR/Verifier.cpp:266, OperationVerifier::verifyOnExit)
// RUN: mlir-runner %s -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s
// RUN: mlir-translate -mlir-to-llvmir %s
// CHECK: mlir-opt refuses this module
llvm.func @printI64(i64)
llvm.func @printNewline()
llvm.func @main() {
  %c = llvm.mlir.constant(7 : i64) : i64
  llvm.call @printI64(%c) : (i64) -> ()
  llvm.call @printNewline() : () -> ()
}
