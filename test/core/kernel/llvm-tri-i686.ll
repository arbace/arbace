; A triple without its data layout (llvm-silent-1224's review, F2; main's rule after the pinned lli): i686's, whose layout lays
; the pointer of {i32, ptr} at 4 (the pinned lli's interpreter and opt give 4), where both roads took x86-64's and printed 8.
; A module with no data layout and no triple, or an x86_64 one, runs by the host's layout, as lli's JIT runs it (LangRef's
; default, i64:32, differs); one of another triple is refused now, direct/datalayout on the direct road and datalayout by the
; composed path's lowering; the control layout-any emits it.
target triple = "i686-pc-linux-gnu"

@.f = private constant [5 x i8] c"%ld\0A\00"
declare i32 @printf(ptr, ...)

define i32 @main() {
  %r = ptrtoint ptr getelementptr ({i32, ptr}, ptr null, i64 0, i32 1) to i64
  call i32 (ptr, ...) @printf(ptr @.f, i64 %r)
  ret i32 0
}
