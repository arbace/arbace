; A float constant by LLVM 23's spelling whose payload a float cannot hold (ad027's note 2 on llvm-direct-cures-1223):
; `+nan(0x400000)`, 23 bits where a float's fraction less its quiet bit has 22. LLVM's parser takes it and cuts the payload to
; the float's 22 bits (llvm-as and llvm-dis 23.1.5 print `+qnan`; `+snan(0x0)` becomes `+snan(0x200000)`); neither road holds
; that cut. The direct road refused it already, while the composed path's fp-lit handed the text to __builtin_nanf unchecked.
; Both roads must refuse it by name: direct/float, and the composed path's float-format, "the NaN +nan(0x400000)".
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
@fmt = private constant [4 x i8] c"%x\0A\00"
@f = global float +nan(0x400000)
declare i32 @printf(ptr, ...)
define i32 @main() {
  %v = load float, ptr @f
  %b = bitcast float %v to i32
  call i32 (ptr, ...) @printf(ptr @fmt, i32 %b)
  ret i32 0
}
