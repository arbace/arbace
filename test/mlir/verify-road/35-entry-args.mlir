// mlir-verify-road-1224's fixture (Arbace's own, LICENSE.md): a function's entry block arguments against its signature (generic form)
// mlir-opt, by reading its source at llvmorg-23.1.5 (no mlir-opt here): error 8:1: 'func.func' op type of entry block argument #0('i32') must match the type of the corresponding argument in function signature('i64') (mlir/include/mlir/Interfaces/FunctionInterfaces.td:104, FunctionOpInterface's verifyBody)
// RUN: mlir-opt %s -test-lower-to-llvm | \
// RUN: mlir-runner -e main -entry-point-result=void \
// RUN:   -shared-libs=%mlir_c_runner_utils | \
// RUN: FileCheck %s
// CHECK: mlir-opt refuses this module
"func.func"() <{function_type = (i64) -> i64, sym_name = "f"}> ({
^bb0(%a: i32):
  %e = arith.extsi %a : i32 to i64
  "func.return"(%e) : (i64) -> ()
}) : () -> ()
func.func @main() {
  %c = arith.constant 7 : i64
  %r = func.call @f(%c) : (i64) -> i64
  vector.print %r : i64
  return
}
