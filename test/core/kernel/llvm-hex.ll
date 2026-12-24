; Hex integer literals on the direct road (llvm-silent-1224, W6 and R3): LangRef's "Simple Constants" (u0x and s0x, the latter
; signed in its active bits: s0x7F is -1). The direct emission had read none: a shuffle mask's lane u0x1 was lane 0 (10 for 20),
; an operand was refused as an unknown constant and a switch's case threw. The emission takes the lowering's hex-ints now.
; bin/core-kernel llvm-direct runs it on ci, on CR3's evaluator and by the composed path, each run's status 0, its error output
; empty and its output (lli 23.1.5's)
;   hex 20 7 1
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@.f = private constant [14 x i8] c"hex %d %d %d\0A\00"

declare i32 @printf(ptr, ...)

define i32 @pick(i32 %x) {
  switch i32 %x, label %d [ i32 u0x2, label %a ]
a:
  ret i32 7
d:
  ret i32 0
}

define i32 @main() {
  %v = shufflevector <2 x i32> <i32 10, i32 20>, <2 x i32> poison, <2 x i32> <i32 u0x1, i32 0>
  %e = extractelement <2 x i32> %v, i64 0
  %s = call i32 @pick(i32 2)
  %r = add i32 2, s0x7F
  call i32 (ptr, ...) @printf(ptr @.f, i32 %e, i32 %s, i32 %r)
  ret i32 0
}
