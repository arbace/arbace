; llvmi: refused (float-type): lower: frem of half
; llvm-diff's refusals (bin/lib/core/llvm-diff, doc/core/SPEC.md §56): frem on half, bfloat and fp128 has no remainder of C's in
; the lowering; refused by name (before: a call of nothing, `(nil a b)`, which ci's checker refused as no function).
@fmt = private constant [6 x i8] c"%llx\0A\00"
declare i32 @printf(ptr, ...)
define i32 @main() {
  %a = sitofp i32 7 to half
  %b = sitofp i32 2 to half
  %r = frem half %a, %b
  %i = bitcast half %r to i16
  %z = zext i16 %i to i64
  call i32 (ptr, ...) @printf(ptr @fmt, i64 %z)
  ret i32 0
}
