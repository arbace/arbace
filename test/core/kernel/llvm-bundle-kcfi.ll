; A kcfi operand bundle (llvm-silent-1224's review, F1): an indirect call's check that its callee's !kcfi_type is the bundle's
; type id, which traps on a mismatch (LangRef's "KCFI Operand Bundles"; the pinned llc -mtriple=x86_64 emits the compare and
; ud2, so the call below, 1234 against 999, traps). Both roads called @f and printed 17, the bundle taken as harmless; refused
; by name now with every other bundle but llvm-bundle-ok.ll's: direct/bundle, and bundle by the composed path's lowering.
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@.f = private constant [5 x i8] c"%ld\0A\00"
declare i32 @printf(ptr, ...)

define i64 @f() !kcfi_type !0 {
  ret i64 17
}

define i32 @main() {
  %p = alloca ptr
  store volatile ptr @f, ptr %p
  %q = load volatile ptr, ptr %p
  %v = call i64 %q() [ "kcfi"(i32 1234) ]
  call i32 (ptr, ...) @printf(ptr @.f, i64 %v)
  ret i32 0
}

!llvm.module.flags = !{!1}
!0 = !{i32 999}
!1 = !{i32 4, !"kcfi", i32 1}
