; A program to time (doc/core/BACKEND-PILOT.md §26.6), in no sample: the primes below 4,000,000 by a sieve in static memory;
; prints their count, 283146.
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
@f = private constant [5 x i8] c"%ld\0A\00"
@s = internal global [4000000 x i8] zeroinitializer, align 16
declare i32 @printf(ptr, ...)

define i32 @main() {
entry:
  br label %outer
outer:
  %i = phi i64 [ 2, %entry ], [ %i2, %next ]
  %n = phi i64 [ 0, %entry ], [ %n2, %next ]
  %p = getelementptr i8, ptr @s, i64 %i
  %v = load i8, ptr %p
  %z = icmp eq i8 %v, 0
  br i1 %z, label %prime, label %next
prime:
  %n1 = add i64 %n, 1
  %q = mul i64 %i, %i
  %small = icmp ult i64 %q, 4000000
  br i1 %small, label %mark, label %next
mark:
  %j = phi i64 [ %q, %prime ], [ %j2, %mark ]
  %pj = getelementptr i8, ptr @s, i64 %j
  store i8 1, ptr %pj
  %j2 = add i64 %j, %i
  %cj = icmp ult i64 %j2, 4000000
  br i1 %cj, label %mark, label %next
next:
  %n2 = phi i64 [ %n, %outer ], [ %n1, %prime ], [ %n1, %mark ]
  %i2 = add i64 %i, 1
  %ci = icmp ult i64 %i2, 4000000
  br i1 %ci, label %outer, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, i64 %n2)
  ret i32 0
}
