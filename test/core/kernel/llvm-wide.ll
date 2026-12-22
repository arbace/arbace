; CR5's direct emission, what slice 4 left (queue 800; doc/core/SPEC.md §13.9): a module written by hand in clang's x86-64 layout
; whose every function uses x86_fp80 (crt's Wide, q80), integers past 64 bits (i128, i129, i200, i256: Wide's u128 and uN),
; vectors (scalarized lane by lane, <4 x i1> bit-packed in memory) or byval. bin/core-kernel llvm-sample emits it with no C,
; judges its unit, links it with the layer's and musl's fragments, judges the linked program by CR2 and sets it beside the
; composed path's fragment by the bar; the base's emitter refused it (direct/wide). bin/core-kernel llvm-direct runs it on ci,
; on CR3's evaluator and by the composed path (llvmi's lowering, on ci), each run's output (LLVM's semantics)
;   2.625 1 1
;   1 -2 1 129 128 200 1 -2 -1 5
;   4 99 136 2 272 198 4
;   42 40
; The composed run before main's f6a3d21d3 prints 2.625 0 1 first (the lowering's x86_fp80 store, SPEC.md §13.9): held by its
; row in llvm-direct-differs.edn, its run recorded, until the CR5 line takes main.
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

%struct.P = type { i64, i64 }

@ld = dso_local global x86_fp80 0xK4000E000000000000000, align 16
@big = dso_local global i128 340282366920938463463374607431768211455, align 16
@v = dso_local global <4 x i32> <i32 1, i32 2, i32 3, i32 4>, align 16
@.s1 = private unnamed_addr constant [10 x i8] c"%g %d %d\0A\00", align 1
@.s2 = private unnamed_addr constant [49 x i8] c"%lld %lld %d %lld %lld %lld %lld %lld %lld %lld\0A\00", align 1
@.s3 = private unnamed_addr constant [24 x i8] c"%d %d %d %lld %d %d %d\0A\00", align 1
@.s4 = private unnamed_addr constant [11 x i8] c"%lld %lld\0A\00", align 1

declare i32 @printf(ptr noundef, ...)
declare i129 @llvm.ctpop.i129(i129)
declare i129 @llvm.ctlz.i129(i129, i1 immarg)
declare i256 @llvm.cttz.i256(i256, i1 immarg)
declare i129 @llvm.fshl.i129(i129, i129, i129)
declare i128 @llvm.umax.i128(i128, i128)
declare i128 @llvm.smax.i128(i128, i128)
declare i32 @llvm.vector.reduce.add.v4i32(<4 x i32>)
declare i64 @llvm.experimental.cttz.elts.i64.v4i1(<4 x i1>, i1 immarg)

define dso_local i64 @sum(ptr noundef byval(%struct.P) align 8 %p) {
  %a = load i64, ptr %p, align 8
  %q = getelementptr inbounds i8, ptr %p, i64 8
  %b = load i64, ptr %q, align 8
  %s = add i64 %a, %b
  store i64 0, ptr %p, align 8
  ret i64 %s
}

define dso_local i128 @wmul(i128 noundef %a, i128 noundef %b) {
  %m = mul i128 %a, %b
  ret i128 %m
}

define dso_local x86_fp80 @half(x86_fp80 noundef %x) {
  %h = fdiv x86_fp80 %x, 0xK40008000000000000000
  ret x86_fp80 %h
}

define dso_local i32 @fp80() {
  %slot = alloca x86_fp80, align 16
  %l = load x86_fp80, ptr @ld, align 16
  %l0 = fdiv x86_fp80 %l, 0xK40008000000000000000
  %l2 = call x86_fp80 @half(x86_fp80 noundef %l0)
  %l3 = fadd x86_fp80 %l2, %l0
  %d = fptrunc x86_fp80 %l3 to double
  store x86_fp80 %l3, ptr %slot, align 16
  %l4 = load x86_fp80, ptr %slot, align 16
  %c1 = fcmp oeq x86_fp80 %l4, %l3
  %c1i = zext i1 %c1 to i32
  %e = fpext double 5.000000e-01 to x86_fp80
  %m = fmul x86_fp80 %l3, %e
  %mi = fptosi x86_fp80 %m to i32
  %r = call i32 (ptr, ...) @printf(ptr noundef @.s1, double noundef %d, i32 noundef %c1i, i32 noundef %mi)
  ret i32 0
}

define dso_local i32 @wide() {
  %bg = load i128, ptr @big, align 16
  %w1 = add i128 %bg, 2
  %w2 = call i128 @wmul(i128 noundef %w1, i128 noundef 18446744073709551616)
  %is = icmp eq i128 %w2, 18446744073709551616
  br i1 %is, label %ok, label %bad
bad:
  ret i32 1
ok:
  %hi = lshr i128 %w2, 64
  %hi64 = trunc i128 %hi to i64
  %n = sub i200 0, 5
  %q = sdiv i200 %n, 2
  %neg = icmp slt i200 %q, 0
  %negi = zext i1 %neg to i32
  %qs = trunc i200 %q to i64
  %pc = call i129 @llvm.ctpop.i129(i129 -1)
  %pc64 = trunc i129 %pc to i64
  %lz = call i129 @llvm.ctlz.i129(i129 1, i1 false)
  %lz64 = trunc i129 %lz to i64
  %tz = call i256 @llvm.cttz.i256(i256 1606938044258990275541962092341162602522202993782792835301376, i1 false)
  %tz64 = trunc i256 %tz to i64
  %fs = call i129 @llvm.fshl.i129(i129 1, i129 0, i129 128)
  %fsh = lshr i129 %fs, 128
  %fs64 = trunc i129 %fsh to i64
  %sx = sext i64 -3 to i128
  %sxa = ashr i128 %sx, 1
  %sx64 = trunc i128 %sxa to i64
  %um = call i128 @llvm.umax.i128(i128 %bg, i128 5)
  %um64 = trunc i128 %um to i64
  %sm = call i128 @llvm.smax.i128(i128 %bg, i128 5)
  %sm64 = trunc i128 %sm to i64
  %r = call i32 (ptr, ...) @printf(ptr noundef @.s2, i64 noundef %hi64, i64 noundef %qs, i32 noundef %negi, i64 noundef %pc64, i64 noundef %lz64, i64 noundef %tz64, i64 noundef %fs64, i64 noundef %sx64, i64 noundef %um64, i64 noundef %sm64)
  ret i32 0
}

define dso_local i32 @vectors() {
  %vslot = alloca <4 x i32>, align 16
  %bslot = alloca i8, align 1
  %vv = load <4 x i32>, ptr @v, align 16
  %va = add <4 x i32> %vv, splat (i32 10)
  %vc = icmp ugt <4 x i32> %va, <i32 11, i32 13, i32 12, i32 20>
  %vb = bitcast <4 x i1> %vc to i4
  %vb32 = zext i4 %vb to i32
  %vs = shufflevector <4 x i32> %va, <4 x i32> poison, <4 x i32> <i32 3, i32 2, i32 1, i32 0>
  %vi = insertelement <4 x i32> %vs, i32 99, i64 1
  %ve = extractelement <4 x i32> %vi, i64 1
  %vr = call i32 @llvm.vector.reduce.add.v4i32(<4 x i32> %vi)
  %ct = call i64 @llvm.experimental.cttz.elts.i64.v4i1(<4 x i1> %vc, i1 false)
  %vw = zext <4 x i32> %vi to <4 x i129>
  %vsh = shl <4 x i129> %vw, splat (i129 100)
  %vt = lshr <4 x i129> %vsh, splat (i129 99)
  %vn = trunc <4 x i129> %vt to <4 x i32>
  %vr2 = call i32 @llvm.vector.reduce.add.v4i32(<4 x i32> %vn)
  store <4 x i32> %vn, ptr %vslot, align 16
  %p1 = getelementptr inbounds i8, ptr %vslot, i64 4
  %e1 = load i32, ptr %p1, align 4
  store i8 -1, ptr %bslot, align 1
  store <4 x i1> %vc, ptr %bslot, align 1
  %b8 = load i8, ptr %bslot, align 1
  %b32 = zext i8 %b8 to i32
  %r = call i32 (ptr, ...) @printf(ptr noundef @.s3, i32 noundef %vb32, i32 noundef %ve, i32 noundef %vr, i64 noundef %ct, i32 noundef %vr2, i32 noundef %e1, i32 noundef %b32)
  ret i32 0
}

define dso_local i32 @byval() {
  %pp = alloca %struct.P, align 8
  store i64 40, ptr %pp, align 8
  %f = getelementptr inbounds i8, ptr %pp, i64 8
  store i64 2, ptr %f, align 8
  %s = call i64 @sum(ptr noundef byval(%struct.P) align 8 %pp)
  %a = load i64, ptr %pp, align 8
  %r = call i32 (ptr, ...) @printf(ptr noundef @.s4, i64 noundef %s, i64 noundef %a)
  ret i32 0
}

define dso_local i32 @main() {
  %a = call i32 @fp80()
  %b = call i32 @wide()
  %c = call i32 @vectors()
  %d = call i32 @byval()
  %s1 = add i32 %a, %b
  %s2 = add i32 %c, %d
  %s = add i32 %s1, %s2
  ret i32 %s
}
