; atomicrmw on a float and a double (native-runtime-1222, doc/core/BACKEND-PILOT.md §34; cppi's runtime/deferred, std::atomic<float>'s
; and std::atomic<double>'s fetch_add, fetch_sub and exchange): the old values and the object after each, on one thread, then four threads that
; each add 1 a hundred thousand times (an exchange not tried again would lose additions). Refused before (direct/atomic).
; Its output is the lines below, LangRef's definitions worked by hand. bin/core-kernel llvm-native runs it natively and on the evaluator.
;   float: 1.5 4 -8 -8.5
;   double: 2.25 8.5 7.25 7
;   threads: 400000
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

declare i32 @printf(ptr, ...)
declare i32 @pthread_create(ptr, ptr, ptr, ptr)
declare i32 @pthread_join(i64, ptr)
@ff = private constant [23 x i8] c"float: %g %g %g %g\0A\00\00\00\00"
@fd = private constant [21 x i8] c"double: %g %g %g %g\0A\00"
@ft = private constant [13 x i8] c"threads: %g\0A\00"
@f = internal global float 1.5
@d = internal global double 2.25
@sum = internal global double 0.0

define internal ptr @worker(ptr %a) {
entry:
  br label %loop
loop:
  %i = phi i32 [ 0, %entry ], [ %j, %loop ]
  %o = atomicrmw fadd ptr @sum, double 1.0 seq_cst
  %j = add i32 %i, 1
  %c = icmp ult i32 %j, 100000
  br i1 %c, label %loop, label %done
done:
  ret ptr null
}

define i32 @main() {
entry:
  %a = atomicrmw fadd ptr @f, float 2.5 seq_cst
  %b = atomicrmw xchg ptr @f, float -8.0 acq_rel
  %c = atomicrmw fsub ptr @f, float 0.5 monotonic
  %e = load float, ptr @f
  %a1 = fpext float %a to double
  %b1 = fpext float %b to double
  %c1 = fpext float %c to double
  %e1 = fpext float %e to double
  %p = call i32 (ptr, ...) @printf(ptr @ff, double %a1, double %b1, double %c1, double %e1)
  %g = atomicrmw xchg ptr @d, double 8.5 seq_cst
  %h = atomicrmw fsub ptr @d, double 1.25 release
  %k = atomicrmw fadd ptr @d, double -0.25 acquire
  %l = load double, ptr @d
  %q = call i32 (ptr, ...) @printf(ptr @fd, double %g, double %h, double %k, double %l)
  %t = alloca [4 x i64]
  br label %start
start:
  %i = phi i64 [ 0, %entry ], [ %j, %start ]
  %tp = getelementptr [4 x i64], ptr %t, i64 0, i64 %i
  %r = call i32 @pthread_create(ptr %tp, ptr null, ptr @worker, ptr null)
  %j = add i64 %i, 1
  %jc = icmp ult i64 %j, 4
  br i1 %jc, label %start, label %join
join:
  %m = phi i64 [ 0, %start ], [ %n, %join ]
  %gp = getelementptr [4 x i64], ptr %t, i64 0, i64 %m
  %th = load i64, ptr %gp
  %jr = call i32 @pthread_join(i64 %th, ptr null)
  %n = add i64 %m, 1
  %nc = icmp ult i64 %n, 4
  br i1 %nc, label %join, label %end
end:
  %s = load double, ptr @sum
  %pt = call i32 (ptr, ...) @printf(ptr @ft, double %s)
  ret i32 0
}
