; A program to time (doc/core/BACKEND-PILOT.md §26.6), in no sample: c = a * b for two matrices of 160 x 160 doubles, each in
; memory of its own from malloc (a mapping each), 3 times over; prints the sum of c.
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
@f = private constant [6 x i8] c"%.1f\0A\00"
declare i32 @printf(ptr, ...)
declare ptr @malloc(i64)

define internal double @mul(ptr %a, ptr %b, ptr %c) {
entry:
  br label %li
li:
  %i = phi i64 [ 0, %entry ], [ %i2, %ei ]
  %t = phi double [ 0.0, %entry ], [ %t3, %ei ]
  br label %lj
lj:
  %j = phi i64 [ 0, %li ], [ %j2, %ej ]
  %t1 = phi double [ %t, %li ], [ %t3, %ej ]
  br label %lk
lk:
  %k = phi i64 [ 0, %lj ], [ %k2, %lk ]
  %s = phi double [ 0.0, %lj ], [ %s2, %lk ]
  %ik = mul i64 %i, 160
  %ix = add i64 %ik, %k
  %pa = getelementptr double, ptr %a, i64 %ix
  %kj = mul i64 %k, 160
  %kx = add i64 %kj, %j
  %pb = getelementptr double, ptr %b, i64 %kx
  %x = load double, ptr %pa
  %y = load double, ptr %pb
  %m = fmul double %x, %y
  %s2 = fadd double %s, %m
  %k2 = add i64 %k, 1
  %ck = icmp ult i64 %k2, 160
  br i1 %ck, label %lk, label %ej
ej:
  %pc0 = mul i64 %i, 160
  %pc1 = add i64 %pc0, %j
  %pc = getelementptr double, ptr %c, i64 %pc1
  store double %s2, ptr %pc
  %t3 = fadd double %t1, %s2
  %j2 = add i64 %j, 1
  %cj = icmp ult i64 %j2, 160
  br i1 %cj, label %lj, label %ei
ei:
  %i2 = add i64 %i, 1
  %ci = icmp ult i64 %i2, 160
  br i1 %ci, label %li, label %done
done:
  ret double %t3
}

define i32 @main() {
entry:
  %a = call ptr @malloc(i64 204800)
  %b = call ptr @malloc(i64 204800)
  %c = call ptr @malloc(i64 204800)
  br label %fill
fill:
  %i = phi i64 [ 0, %entry ], [ %i2, %fill ]
  %d = uitofp i64 %i to double
  %h = fmul double %d, 5.0e-1
  %pa = getelementptr double, ptr %a, i64 %i
  %pb = getelementptr double, ptr %b, i64 %i
  store double %d, ptr %pa
  store double %h, ptr %pb
  %i2 = add i64 %i, 1
  %l = icmp ult i64 %i2, 25600
  br i1 %l, label %fill, label %run
run:
  %n = phi i64 [ 0, %fill ], [ %n2, %run ]
  %r = call double @mul(ptr %a, ptr %b, ptr %c)
  %n2 = add i64 %n, 1
  %m = icmp ult i64 %n2, 3
  br i1 %m, label %run, label %end
end:
  %u = call i32 (ptr, ...) @printf(ptr @f, double %r)
  ret i32 0
}
