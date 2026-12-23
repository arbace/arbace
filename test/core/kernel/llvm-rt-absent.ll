; native-runtime-1222 (doc/core/BACKEND-PILOT.md §34): a program that calls a function of a runtime which the emission did not
; take (compiler_builtins' strlen, inline asm; its name is rust-std-ir's pack's): the unit is linked, the program runs up to the
; call, and the function's own body names it and aborts, status 134. bin/core-kernel llvm-native --runtime holds the last line of
; its error output to the name below.
;   before
;=  134
;!  _RNvNtCs3scFVil81xC_17compiler_builtins3mem6strlen
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@.before = private constant [7 x i8] c"before\00"

declare i32 @puts(ptr)
declare i32 @fflush(ptr)
declare i64 @_RNvNtCs3scFVil81xC_17compiler_builtins3mem6strlen(ptr)

define i32 @main() {
  %a = call i32 @puts(ptr @.before)
  %b = call i32 @fflush(ptr null)
  %n = call i64 @_RNvNtCs3scFVil81xC_17compiler_builtins3mem6strlen(ptr @.before)
  %r = trunc i64 %n to i32
  ret i32 %r
}
