; verdict: invalid expected 32-bit integer (too large)
; rule: llvm/lib/AsmParser/LLParser.cpp:2397: riscv_vls_cc(N) by parseUInt32; read from LLVM 23.1.5's source (llvm-verify-1224's fifth pack: a656's reading of 6032d04b29, opt 23.1.5's answers on its modules)
target triple = "riscv64-unknown-linux-gnu"
define riscv_vls_cc(4294967296) void @f() {
  ret void
}
