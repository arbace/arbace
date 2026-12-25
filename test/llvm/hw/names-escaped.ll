; attachment kinds with escaped bytes, and labels that begin with a dollar sign (LLLexer::LexExclaim, LexDollar; llvm-module-asm-1224)
; RUN: opt -passes=verify -disable-output %s
source_filename = "names-escaped.ll"
$N = comdat any
@g = global i32 0, comdat($N), !\34k\5C !0
define void @f() !\35\5Cx !0 {
  br label %$N
$N:
  br label %$M
$M:
  ret void, !a\5Cb !0
}
!0 = !{}
