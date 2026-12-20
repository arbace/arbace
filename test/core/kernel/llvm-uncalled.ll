; A function nothing defines, called on no path the run takes (queue 837; doc/core/SPEC.md §13.11): main calls compiler-rt's
; complex multiply __muldc3 (clang's call for a product whose inline parts are both NaN, as c-O0.synth.decl-complex's) only
; when it has more than 100 arguments. Its row in test/c/link-unresolved.edn (class :compiler-rt-uncalled) is the exception
; both links take: the direct emission's (arbace.kernel.llvm.emit) and C's on the composed path (arbace.c.runtime's
; check-unresolved, under the module's id). bin/core-kernel llvm-sample requires both to take it, C's link to refuse it under
; an id with no row, and C's link with no id to apply no rule (837's review, H1); bin/core-kernel llvm-direct runs it on ci, on
; CR3's evaluator and by the composed path, each run's status 0, its
; error output empty and its output
;   uncalled 1
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@.u = private constant [13 x i8] c"uncalled %d\0A\00"

declare i32 @printf(ptr, ...)
declare { double, double } @__muldc3(double, double, double, double)

define i32 @main(i32 %argc, ptr %argv) {
entry:
  %big = icmp sgt i32 %argc, 100
  br i1 %big, label %never, label %done
never:
  %z = call { double, double } @__muldc3(double 1.0, double 2.0, double 1.0, double 2.0)
  %re = extractvalue { double, double } %z, 0
  %n = fptosi double %re to i32
  br label %done
done:
  %k = phi i32 [ %n, %never ], [ 1, %entry ]
  %r = call i32 (ptr, ...) @printf(ptr @.u, i32 %k)
  ret i32 0
}
