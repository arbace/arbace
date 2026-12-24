; The data layout's specifications that change nothing ci observes (llvm-silent-1224, R4's control): a:0:64, Fi8, ni:1, A0, G0
; and P0 beside x86-64's own, a {i8} aggregate laid out alike. lower's dl-parse reads each now, and an unknown one makes the module
; not layout-neutral; these must not. bin/core-kernel llvm-direct runs it on ci, on CR3's evaluator and by the composed path,
; each run's status 0, its error output empty and its output (LangRef's "Data Layout"; the pinned opt folds the offset to 1)
;   neutral 1 7
target datalayout = "e-m:e-a:0:64-Fi8-ni:1-A0-G0-P0-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@.f = private constant [16 x i8] c"neutral %ld %d\0A\00"
@s = global [2 x {i8}] [{i8} {i8 3}, {i8} {i8 7}]

declare i32 @printf(ptr, ...)

define i32 @main() {
  %r = ptrtoint ptr getelementptr ([2 x {i8}], ptr null, i64 0, i64 1) to i64
  %p = getelementptr [2 x {i8}], ptr @s, i64 0, i64 1
  %v = load i8, ptr %p
  %w = zext i8 %v to i32
  call i32 (ptr, ...) @printf(ptr @.f, i64 %r, i32 %w)
  ret i32 0
}
