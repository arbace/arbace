; A function no fragment of the link defines (after-tag 47, queue 833; doc/core/SPEC.md §13.11): main calls not_defined_anywhere
; only on a path its run never takes, and tests an extern_weak function's address before calling it. LLVM's link refuses the first
; (lli: "Symbols not found"), and so do the direct emission's link, direct/unresolved (833-2), and C's; the undefined extern_weak
; weak_absent is null to all three (833-5 (b); its runs are llvm-weak.ll's), and is not named. On the first path main calls functions
; the link must resolve, so a rule that refuses too much names them too (833's review, M1): __atomic_is_lock_free (ci's native, the
; lowering's builtin-externals) and puts (musl's). bin/core-kernel llvm-sample requires exactly the one name, recorded as refused in
; test/c/link-unresolved.edn. Not run.
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@.s = private constant [3 x i8] c"lf\00"

declare void @not_defined_anywhere(i32)
declare extern_weak void @weak_absent()
declare i1 @__atomic_is_lock_free(i64, ptr)
declare i32 @puts(ptr)

define i32 @main(i32 %argc, ptr %argv) {
entry:
  %big = icmp sgt i32 %argc, 100
  br i1 %big, label %never, label %weak
never:
  call void @not_defined_anywhere(i32 %argc)
  %lf = call i1 @__atomic_is_lock_free(i64 8, ptr null)
  %r = call i32 @puts(ptr @.s)
  br label %weak
weak:
  %has = icmp ne ptr @weak_absent, null
  br i1 %has, label %callw, label %done
callw:
  call void @weak_absent()
  br label %done
done:
  ret i32 0
}
