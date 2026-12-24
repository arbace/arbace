; The direct emission's other classes of queue 867 (doc/core/SPEC.md §13.13), each as arbace.cpp.lower lowers it for ci: a
; block's address and indirectbr (a token per block, the jump a choice among the destinations' tokens: torture's 20041214-1),
; a function's alias called by its name (ExecutionEngine's Interpreter/alias; its address is not compared: C's link gives
; an alias an id of its own, a finding of queue 867's report), an address truncated by ptrtoint in a constant expression, computed
; where it is used (MCJIT's test-constantexpr, test-common-symbols-alignment, 2003-10-18-PHINode-ConstantExpr-CondCode-Failure),
; integers whose store size is not their container's, loaded and stored by those bytes only (cpp's samples bitfields: i24 and
; i40; here i20 too), a target extension type as its layout type (Interpreter/test-interp-target-ext-type), and a float
; global initialized to a signaling NaN, read back by its bits and asked is.fpclass of masks 1, 2 and 3 by a load, an argument
; and a select (llvm-direct-cures-1223: LLVM answers signaling, llubi 23.1.5; the composed path wrote the global as a double's
; __builtin_nans converted to float, which quiets it, and ci built no __builtin_issignaling, its is.fpclass of masks 1 and 2;
; the control fpclass-quiets). The base's
; emission refuses the module (direct/alias, the first class it meets). bin/core-kernel llvm-direct runs it on ci, on CR3's evaluator and by
; the composed path, each run's status 0, its error output empty and its output
;   pick 10 20 30 50
;   bas 0
;   alias 42
;   ptr 0 0 5 0 1 1
;   mem aa123456 aaffffffffff3456 aaffff ffffff3456 fff34
;   target ok
;   snan 7fa00000
;   fpclass 1 0 1 1 0 1 1 0 1
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@tab = internal global [3 x ptr] [ptr blockaddress(@pick, %a), ptr blockaddress(@pick, %b), ptr blockaddress(@pick, %c)], align 16
@g16 = global i32 7, align 16
@b = global [8 x i8] c"\AA\AA\AA\AA\AA\AA\AA\AA", align 8
@ev = global target("spirv.Event") zeroinitializer, align 8
@.pick = private constant [18 x i8] c"pick %d %d %d %d\0A\00"
@.bas = private constant [8 x i8] c"bas %d\0A\00"
@.alias = private constant [10 x i8] c"alias %d\0A\00"
@.ptr = private constant [23 x i8] c"ptr %d %d %d %d %d %d\0A\00"
@.mem = private constant [32 x i8] c"mem %llx %llx %llx %llx %llx\0A\00\00\00"
@.target = private constant [10 x i8] c"target ok\00"
@.snan = private constant [10 x i8] c"snan %x\0A\00"
@snan = global float 0x7FF4000000000000
@.fpc = private constant [36 x i8] c"fpclass %d %d %d %d %d %d %d %d %d\0A\00"

declare i32 @printf(ptr, ...)
declare i32 @puts(ptr)
declare i1 @llvm.is.fpclass.f32(float, i32 immarg)

; is.fpclass of an argument, its three masks
define [3 x i1] @fpc(float %x) noinline {
  %s = call i1 @llvm.is.fpclass.f32(float %x, i32 1)
  %q = call i1 @llvm.is.fpclass.f32(float %x, i32 2)
  %n = call i1 @llvm.is.fpclass.f32(float %x, i32 3)
  %r0 = insertvalue [3 x i1] poison, i1 %s, 0
  %r1 = insertvalue [3 x i1] %r0, i1 %q, 1
  %r2 = insertvalue [3 x i1] %r1, i1 %n, 2
  ret [3 x i1] %r2
}

; a jump through a table of block addresses
define i32 @pick(i32 %i) {
entry:
  %p = getelementptr [3 x ptr], ptr @tab, i64 0, i32 %i
  %t = load ptr, ptr %p, align 8
  indirectbr ptr %t, [label %a, label %b, label %c]
a:
  ret i32 10
b:
  ret i32 20
c:
  ret i32 30
}

; a block address chosen by a select, the jump's destinations listed twice
define i32 @pick2(i1 %f) {
entry:
  %t = select i1 %f, ptr blockaddress(@pick2, %x), ptr blockaddress(@pick2, %y)
  indirectbr ptr %t, [label %x, label %y, label %x]
x:
  ret i32 50
y:
  ret i32 60
}

define i32 @twice(i32 %x) {
  %r = mul i32 %x, 2
  ret i32 %r
}
@dbl = alias i32 (i32), ptr @twice

define i32 @main() {
  %p0 = call i32 @pick(i32 0)
  %p1 = call i32 @pick(i32 1)
  %p2 = call i32 @pick(i32 2)
  %p3 = call i32 @pick2(i1 true)
  %r0 = call i32 (ptr, ...) @printf(ptr @.pick, i32 %p0, i32 %p1, i32 %p2, i32 %p3)
  %ba = icmp eq ptr blockaddress(@pick, %a), blockaddress(@pick, %b)
  %baz = zext i1 %ba to i32
  %r1 = call i32 (ptr, ...) @printf(ptr @.bas, i32 %baz)
  %d = call i32 @dbl(i32 21)
  %r2 = call i32 (ptr, ...) @printf(ptr @.alias, i32 %d)
  %q1 = and i32 ptrtoint (ptr @g16 to i32), 15
  %q2 = sub i32 ptrtoint (ptr @g16 to i32), trunc (i64 ptrtoint (ptr @g16 to i64) to i32)
  %q3 = add i32 sub (i32 ptrtoint (ptr @g16 to i32), i32 ptrtoint (ptr @g16 to i32)), 5
  %q4 = or i1 false, ptrtoint (ptr @g16 to i1)
  %q4z = zext i1 %q4 to i32
  %w = ptrtoint ptr @g16 to i64
  %w32 = trunc i64 %w to i32
  %q5 = icmp eq i32 %w32, ptrtoint (ptr @g16 to i32)
  %q5z = zext i1 %q5 to i32
  %q6 = zext i1 ptrtoint (ptr getelementptr (i8, ptr @g16, i64 1) to i1) to i32
  %r3 = call i32 (ptr, ...) @printf(ptr @.ptr, i32 %q1, i32 %q2, i32 %q3, i32 %q4z, i32 %q5z, i32 %q6)
  store i24 1193046, ptr @b, align 1
  %l1 = load i32, ptr @b, align 8
  %l1z = zext i32 %l1 to i64
  %b2 = getelementptr i8, ptr @b, i64 2
  store i40 -1, ptr %b2, align 1
  %l2 = load i64, ptr @b, align 8
  %b5 = getelementptr i8, ptr @b, i64 5
  %l3 = load i24, ptr %b5, align 1
  %l3z = zext i24 %l3 to i64
  %l4 = load i40, ptr @b, align 8
  %l4z = zext i40 %l4 to i64
  %b1 = getelementptr i8, ptr @b, i64 1
  %l5 = load i20, ptr %b1, align 1
  %l5z = zext i20 %l5 to i64
  %r4 = call i32 (ptr, ...) @printf(ptr @.mem, i64 %l1z, i64 %l2, i64 %l3z, i64 %l4z, i64 %l5z)
  %e = alloca target("spirv.Event"), align 8
  store target("spirv.Event") zeroinitializer, ptr %e, align 8
  %e1 = load target("spirv.Event"), ptr %e, align 8
  store target("spirv.Event") %e1, ptr @ev, align 8
  %r5 = call i32 @puts(ptr @.target)
  %sn = load volatile i32, ptr @snan
  %r6 = call i32 (ptr, ...) @printf(ptr @.snan, i32 %sn)
  %sf = load volatile float, ptr @snan
  %c1 = call i1 @llvm.is.fpclass.f32(float %sf, i32 1)
  %c2 = call i1 @llvm.is.fpclass.f32(float %sf, i32 2)
  %c3 = call i1 @llvm.is.fpclass.f32(float %sf, i32 3)
  %ar = call [3 x i1] @fpc(float %sf)
  %a1 = extractvalue [3 x i1] %ar, 0
  %a2 = extractvalue [3 x i1] %ar, 1
  %a3 = extractvalue [3 x i1] %ar, 2
  %t = icmp ne i32 %sn, 0
  %se = select i1 %t, float %sf, float 1.0
  %s1 = call i1 @llvm.is.fpclass.f32(float %se, i32 1)
  %s2 = call i1 @llvm.is.fpclass.f32(float %se, i32 2)
  %s3 = call i1 @llvm.is.fpclass.f32(float %se, i32 3)
  %z1 = zext i1 %c1 to i32
  %z2 = zext i1 %c2 to i32
  %z3 = zext i1 %c3 to i32
  %z4 = zext i1 %a1 to i32
  %z5 = zext i1 %a2 to i32
  %z6 = zext i1 %a3 to i32
  %z7 = zext i1 %s1 to i32
  %z8 = zext i1 %s2 to i32
  %z9 = zext i1 %s3 to i32
  %r7 = call i32 (ptr, ...) @printf(ptr @.fpc, i32 %z1, i32 %z2, i32 %z3, i32 %z4, i32 %z5, i32 %z6, i32 %z7, i32 %z8, i32 %z9)
  ret i32 0
}
