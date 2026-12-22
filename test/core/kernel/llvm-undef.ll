; A function no fragment of the link defines (after-tag 47, queue 833; doc/core/SPEC.md §13.11): main calls not_defined_anywhere
; only on a path its run never takes, and tests an extern_weak function's address before calling it. C's link gives each an id
; that faults only when called (the weak one's address not null), so CR2's judge held the program (the base, 390f780ff: pass).
; LLVM's link refuses not_defined_anywhere (lli: "Symbols not found"); it resolves the undefined extern_weak weak_absent to null
; and runs. The direct emission's link refuses the module by name, direct/unresolved (not_defined_anywhere weak_absent): 833-2,
; and 833-5 for the weak one, its alternative LLVM's null. On the same path main calls functions the link must resolve, so a
; rule that refuses too much names them too (833's review, M1): __atomic_is_lock_free (ci's native, the lowering's
; builtin-externals) and puts (musl's). bin/core-kernel llvm-sample requires exactly the two names; both are recorded as
; refused in test/core/kernel/llvm-direct-unresolved.edn. Not run.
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
