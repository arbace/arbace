// mliri's own test (mlir-words-1224; doc/mlir/MLIRI.md §19, "The words it read and dropped"): refused by name, in the words
// mlirflat refuses it with, where mliri once read the attribute and dropped it in silence. The CHECK line is Arbace's own
// (LICENSE.md):
//   an index of 32 bits in the module's data layout (dlti's index entry: ConvertToLLVMPass.cpp:176-178,
//   func-to-llvm-datalayout.mlir:10-17, convert-static-memref-ops.mlir:218-233): MLIR runs it with a 32-bit index (2^31 - 1 + 1
//   is -2^31), which mliri does not model.
// RUN: mlir-opt %s -convert-to-llvm | not mlir-runner -e main -entry-point-result=void -shared-libs=%mlir_c_runner_utils 2>&1 | FileCheck %s
// CHECK: mliri: attr: builtin.module's attribute dlti.dl_spec, an index of 32 bits
module attributes {dlti.dl_spec = #dlti.dl_spec<#dlti.dl_entry<index, 32>>} {
  func.func @main() {
    %c = arith.constant 2147483647 : index
    %one = arith.constant 1 : index
    %s = arith.addi %c, %one : index
    %w = arith.index_cast %s : index to i64
    vector.print %w : i64
    return
  }
}
