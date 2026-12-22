; LLVM IR's atomic instructions on the flat dialect's atomic operations (c-atomics-1222, doc/core/BACKEND-PILOT.md §31): every
; atomicrmw operation of integers on one thread, cmpxchg found and not found, an atomic load and store of a float, a double and a
; pointer; then four threads on shared counters by atomicrmw, a weak cmpxchg's loop and a double's cmpxchg on its bits.
; Its output is the lines below, LLVM 23.1.5's llc -O0. bin/core-kernel llvm-native runs it natively and on CR3's evaluator.
;   i8: 200 100 45 145 144 144 177 48 207 32 223
;   i32: 7 4294967295 5 5 4294967290 4294967290
;   cas: 1 0 5 0 9 9
;   mem: 1.5 -2.25 1 7
;   threads: 400000 400000 200000 18446744073709551615 100000
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

declare i32 @printf(ptr, ...)
declare i32 @pthread_create(ptr, ptr, ptr, ptr)
declare i32 @pthread_join(i64, ptr)
@f8 = private constant [38 x i8] c"i8: %u %u %u %u %u %u %u %u %u %u %u\0A\00"
@f32 = private constant [24 x i8] c"i32: %u %u %u %u %u %u\0A\00"
@fc = private constant [24 x i8] c"cas: %d %d %d %d %d %d\0A\00"
@fm = private constant [18 x i8] c"mem: %g %g %d %d\0A\00"
@ft = private constant [28 x i8] c"threads: %lu %d %g %lu %lu\0A\00"
@b = internal global i8 -56
@w = internal global i32 7
@fl = internal global float 0.0
@db = internal global double 0.0
@pp = internal global ptr null
@o = internal global i8 0
@seven = internal global i32 7
@add = internal global i64 0
@cas = internal global i32 0
@sum = internal global double 0.0
@bits = internal global i64 0
@top = internal global i64 0

define internal ptr @worker(ptr %a) {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %n, %done ]
  %x = atomicrmw add ptr @add, i64 1 monotonic
  %m = and i64 %i, 63
  %one = shl i64 1, %m
  %y = atomicrmw or ptr @bits, i64 %one acq_rel
  %n = add i64 %i, 1
  %z = atomicrmw umax ptr @top, i64 %n seq_cst
  %old0 = load atomic i32, ptr @cas monotonic, align 4
  br label %try
try:
  %old = phi i32 [ %old0, %loop ], [ %found, %try ]
  %new = add i32 %old, 1
  %r = cmpxchg weak ptr @cas, i32 %old, i32 %new acq_rel monotonic
  %found = extractvalue { i32, i1 } %r, 0
  %ok = extractvalue { i32, i1 } %r, 1
  br i1 %ok, label %fsum, label %try
fsum:
  %d = load atomic i64, ptr @sum acquire, align 8
  %dv = bitcast i64 %d to double
  %ds = fadd double %dv, 5.0e-01
  %dn = bitcast double %ds to i64
  %q = cmpxchg ptr @sum, i64 %d, i64 %dn seq_cst seq_cst
  %qk = extractvalue { i64, i1 } %q, 1
  br i1 %qk, label %done, label %fsum
done:
  fence seq_cst
  %more = icmp ult i64 %n, 100000
  br i1 %more, label %loop, label %out
out:
  ret ptr null
}

define i32 @main() {
entry:
  %a0 = atomicrmw xchg ptr @b, i8 100 seq_cst
  %a1 = atomicrmw add ptr @b, i8 -55 seq_cst
  %a2 = atomicrmw sub ptr @b, i8 -100 acquire
  %a3 = atomicrmw and ptr @b, i8 -16 release
  %a3b = load atomic i8, ptr @b seq_cst, align 1
  %a4 = atomicrmw or ptr @b, i8 33 seq_cst
  %a4b = atomicrmw xor ptr @b, i8 -127 seq_cst
  %a5 = atomicrmw nand ptr @b, i8 -2 seq_cst
  %a6 = atomicrmw max ptr @b, i8 32 seq_cst
  %a7 = atomicrmw min ptr @b, i8 -33 seq_cst
  %a8 = atomicrmw umax ptr @b, i8 5 seq_cst
  %z0 = zext i8 %a0 to i32
  %z1 = zext i8 %a1 to i32
  %z2 = zext i8 %a2 to i32
  %z3 = zext i8 %a3 to i32
  %z3b = zext i8 %a3b to i32
  %z4 = zext i8 %a4 to i32
  %z4b = zext i8 %a4b to i32
  %z5 = zext i8 %a5 to i32
  %z6 = zext i8 %a6 to i32
  %z7 = zext i8 %a7 to i32
  %z8 = zext i8 %a8 to i32
  %p8 = call i32 (ptr, ...) @printf(ptr @f8, i32 %z0, i32 %z1, i32 %z2, i32 %z3, i32 %z3b, i32 %z4, i32 %z4b, i32 %z5, i32 %z6, i32 %z7, i32 %z8)
  %w0 = atomicrmw min ptr @w, i32 -1 seq_cst
  %w1 = atomicrmw umin ptr @w, i32 5 seq_cst
  %w2 = atomicrmw max ptr @w, i32 -9 seq_cst
  %w3 = atomicrmw nand ptr @w, i32 -1 seq_cst
  %unused = atomicrmw add ptr @w, i32 0 seq_cst
  %w4 = load atomic i32, ptr @w unordered, align 4
  %w5 = atomicrmw volatile xchg ptr @w, i32 1 monotonic
  %p32 = call i32 (ptr, ...) @printf(ptr @f32, i32 %w0, i32 %w1, i32 %w2, i32 %w3, i32 %w4, i32 %w5)
  store atomic i32 0, ptr @w release, align 4
  %c0 = cmpxchg ptr @w, i32 0, i32 5 seq_cst monotonic
  %k0 = extractvalue { i32, i1 } %c0, 1
  %v0 = extractvalue { i32, i1 } %c0, 0
  %l0 = load atomic i32, ptr @w acquire, align 4
  %cu = cmpxchg ptr @w, i32 5, i32 9 seq_cst seq_cst
  %c1 = cmpxchg ptr @w, i32 5, i32 7 seq_cst acquire
  %k1 = extractvalue { i32, i1 } %c1, 1
  %v1 = extractvalue { i32, i1 } %c1, 0
  %l1 = load atomic i32, ptr @w seq_cst, align 4
  %e0 = zext i1 %k0 to i32
  %e1 = zext i1 %k1 to i32
  %pc = call i32 (ptr, ...) @printf(ptr @fc, i32 %e0, i32 %v0, i32 %l0, i32 %e1, i32 %v1, i32 %l1)
  fence syncscope("singlethread") seq_cst
  store atomic float 1.5, ptr @fl seq_cst, align 4
  store atomic double -2.25, ptr @db release, align 8
  store atomic ptr @seven, ptr @pp seq_cst, align 8
  store atomic i8 1, ptr @o monotonic, align 1
  %fv = load atomic float, ptr @fl seq_cst, align 4
  %fd = fpext float %fv to double
  %dv = load atomic double, ptr @db acquire, align 8
  %pv = load atomic ptr, ptr @pp seq_cst, align 8
  %s = load i32, ptr %pv, align 4
  %ov = load atomic i8, ptr @o monotonic, align 1
  %oi = zext i8 %ov to i32
  %pm = call i32 (ptr, ...) @printf(ptr @fm, double %fd, double %dv, i32 %oi, i32 %s)
  %t = alloca [4 x i64], align 8
  br label %start
start:
  %i = phi i64 [ 0, %entry ], [ %j, %start ]
  %tp = getelementptr [4 x i64], ptr %t, i64 0, i64 %i
  %cr = call i32 @pthread_create(ptr %tp, ptr null, ptr @worker, ptr null)
  %j = add i64 %i, 1
  %jc = icmp ult i64 %j, 4
  br i1 %jc, label %start, label %join
join:
  %g = phi i64 [ 0, %start ], [ %h, %join ]
  %gp = getelementptr [4 x i64], ptr %t, i64 0, i64 %g
  %th = load i64, ptr %gp, align 8
  %jr = call i32 @pthread_join(i64 %th, ptr null)
  %h = add i64 %g, 1
  %hc = icmp ult i64 %h, 4
  br i1 %hc, label %join, label %end
end:
  %r0 = load i64, ptr @add, align 8
  %r1 = load i32, ptr @cas, align 4
  %r2 = load double, ptr @sum, align 8
  %r3 = load i64, ptr @bits, align 8
  %r4 = load i64, ptr @top, align 8
  %pt = call i32 (ptr, ...) @printf(ptr @ft, i64 %r0, i32 %r1, double %r2, i64 %r3, i64 %r4)
  ret i32 0
}
