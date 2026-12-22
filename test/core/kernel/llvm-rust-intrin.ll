; rustc's intrinsics in the direct emission (doc/core/BACKEND-PILOT.md §26, CR12-P58): bitreverse, bswap.i128, the saturating
; float-to-integer conversions, overflow and saturation past 64 bits, minimumnum and maximumnum; before, each refused its module
; whole (direct/intrinsic, direct/wide): 19 of the 64 Rust modules censused. Each function's results over tables of
; edge values (the types' bounds and their neighbours, NaN, the infinities; for two operands every pair) hashed (h * 31 + r, a
; value past 64 bits by its limbs); bin/core-kernel llvm-native runs it natively and on CR3's evaluator, its output its
; header's lines, computed apart (over Python's integers, by LangRef's definitions). Its control: emit/*rust-mutants*, one
; mutant for each of three rules, each caught in its own lines.
;   bitreverse.i8          d12e25ea0237d48c
;   bitreverse.i16         88287f73b46abed0
;   bitreverse.i32         dc0bbb56f458fff2
;   bitreverse.i64         57dc4be905692083
;   bitreverse.i128        4c63c7e758f6c4d8
;   bswap.i128             37b1cb3b19c19a4d
;   fptosi.sat.i8.f64      932087e9a85f2a5e
;   fptosi.sat.i16.f64     e130deb250d77e5b
;   fptosi.sat.i32.f64     d768eb27327d417a
;   fptosi.sat.i64.f64     d90f8d6fbf24e1da
;   fptosi.sat.i128.f64    f5ba26bad6aaeec1
;   fptoui.sat.i8.f64      8e65b45c1d6f417f
;   fptoui.sat.i16.f64     58d33021bd3dd47d
;   fptoui.sat.i32.f64     999b492128651dfb
;   fptoui.sat.i64.f64     fd059f414e09b67b
;   fptoui.sat.i128.f64    ec8567dae2736b27
;   fptosi.sat.i8.f32      932087e9a85f2a5e
;   fptosi.sat.i16.f32     e130deb250d77e5b
;   fptosi.sat.i32.f32     d768eb27327d417a
;   fptosi.sat.i64.f32     c6ec22ed1570d93a
;   fptosi.sat.i128.f32    25659dbaf9819adf
;   fptoui.sat.i8.f32      8e65b45c1d6f417f
;   fptoui.sat.i16.f32     58d33021bd3dd47d
;   fptoui.sat.i32.f32     b75e59b27296b73c
;   fptoui.sat.i64.f32     1ad5bec7370eb6fc
;   fptoui.sat.i128.f32    031df7cb1a89c666
;   sadd.with.overflow.i128 de05cee713e0cf4d
;   sadd.sat.i128          8cd3dfeb1646c8e4
;   sadd.with.overflow.i100 8d03fdca48c5edac
;   ssub.with.overflow.i128 1439cdca6cc0558f
;   ssub.sat.i128          9d6267b827a3dca3
;   smul.with.overflow.i128 d1943f3c64a82073
;   smul.with.overflow.i100 c4e6653dec5a72b8
;   uadd.with.overflow.i128 d4bec84a7c332a40
;   uadd.sat.i128          634c33ae65ab67dd
;   uadd.with.overflow.i100 53bfd36c91dac523
;   usub.with.overflow.i128 befd69aaff215948
;   usub.sat.i128          8b9721f024154b21
;   umul.with.overflow.i128 2f03646ac021e504
;   umul.with.overflow.i100 f1f51700f1080403
;   minimumnum.f64         0637a1dbaa9919e6
;   maximumnum.f64         46b5d171b0d3e770
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

declare i32 @printf(ptr, ...)
declare double @llvm.maximumnum.f64(double, double)
declare double @llvm.minimumnum.f64(double, double)
declare i128 @llvm.bitreverse.i128(i128)
declare i128 @llvm.bswap.i128(i128)
declare i128 @llvm.fptosi.sat.i128.f32(float)
declare i128 @llvm.fptosi.sat.i128.f64(double)
declare i128 @llvm.fptoui.sat.i128.f32(float)
declare i128 @llvm.fptoui.sat.i128.f64(double)
declare i128 @llvm.sadd.sat.i128(i128, i128)
declare i128 @llvm.ssub.sat.i128(i128, i128)
declare i128 @llvm.uadd.sat.i128(i128, i128)
declare i128 @llvm.usub.sat.i128(i128, i128)
declare i16 @llvm.bitreverse.i16(i16)
declare i16 @llvm.fptosi.sat.i16.f32(float)
declare i16 @llvm.fptosi.sat.i16.f64(double)
declare i16 @llvm.fptoui.sat.i16.f32(float)
declare i16 @llvm.fptoui.sat.i16.f64(double)
declare i32 @llvm.bitreverse.i32(i32)
declare i32 @llvm.fptosi.sat.i32.f32(float)
declare i32 @llvm.fptosi.sat.i32.f64(double)
declare i32 @llvm.fptoui.sat.i32.f32(float)
declare i32 @llvm.fptoui.sat.i32.f64(double)
declare i64 @llvm.bitreverse.i64(i64)
declare i64 @llvm.fptosi.sat.i64.f32(float)
declare i64 @llvm.fptosi.sat.i64.f64(double)
declare i64 @llvm.fptoui.sat.i64.f32(float)
declare i64 @llvm.fptoui.sat.i64.f64(double)
declare i8 @llvm.bitreverse.i8(i8)
declare i8 @llvm.fptosi.sat.i8.f32(float)
declare i8 @llvm.fptosi.sat.i8.f64(double)
declare i8 @llvm.fptoui.sat.i8.f32(float)
declare i8 @llvm.fptoui.sat.i8.f64(double)
declare {i100, i1} @llvm.sadd.with.overflow.i100(i100, i100)
declare {i100, i1} @llvm.smul.with.overflow.i100(i100, i100)
declare {i100, i1} @llvm.uadd.with.overflow.i100(i100, i100)
declare {i100, i1} @llvm.umul.with.overflow.i100(i100, i100)
declare {i128, i1} @llvm.sadd.with.overflow.i128(i128, i128)
declare {i128, i1} @llvm.smul.with.overflow.i128(i128, i128)
declare {i128, i1} @llvm.ssub.with.overflow.i128(i128, i128)
declare {i128, i1} @llvm.uadd.with.overflow.i128(i128, i128)
declare {i128, i1} @llvm.umul.with.overflow.i128(i128, i128)
declare {i128, i1} @llvm.usub.with.overflow.i128(i128, i128)
@f = private constant [14 x i8] c"%-22s %016lx\0A\00"
@w = private constant [14 x i128] [i128 0, i128 1, i128 340282366920938463463374607431768211455, i128 170141183460469231731687303715884105728, i128 170141183460469231731687303715884105727, i128 18446744073709551616, i128 18446744073709551615, i128 340282366920938463444927863358058659840, i128 3, i128 24197857203266734881846307747534221840, i128 170141183460469231731687303715884105729, i128 170141183460469231713240559642174554112, i128 340282366920938463463374607431768211453, i128 18446744073709551617], align 16
@d = private constant [48 x i64] [i64 0, i64 9223372036854775808, i64 4602678819172646912, i64 13826050856027422720, i64 4607092346807469998, i64 13830464383662245806, i64 4607182418800017408, i64 13830554455654793216, i64 4609434218613702656, i64 13832806255468478464, i64 4638637247447433216, i64 4638700579317193114, i64 4638707616191610880, i64 13862079653046386688, i64 13862111318981266637, i64 13862114837418475520, i64 4643176031446892544, i64 4643193623632936960, i64 4643211215818981376, i64 4674736275771621376, i64 4674736413210574848, i64 13898108518784827392, i64 13898108587504304128, i64 4679239999094049997, i64 4679240012837945344, i64 4746794007246405632, i64 4746794007248502784, i64 13970166044104327168, i64 13970166044105375744, i64 4751297606874824704, i64 4751297606875873280, i64 4890909195324358655, i64 4890909195324358656, i64 14114281232179134464, i64 14114281232179134465, i64 4895412794951729151, i64 4895412794951729152, i64 5178073306101838474, i64 5179139571476070400, i64 14402511608330846208, i64 5183635696913276845, i64 5183771782906367355, i64 18318360957983683996, i64 9094988921128908188, i64 9218868437227405312, i64 18442240474082181120, i64 9221120237041090560, i64 1], align 8

@s.bitreverse.i8 = private constant [14 x i8] c"bitreverse.i8\00"
define internal void @run.bitreverse.i8() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %g0, %loop ]
  %p = getelementptr i128, ptr @w, i64 %i
  %x = load i128, ptr %p
  %t = trunc i128 %x to i8
  %r = call i8 @llvm.bitreverse.i8(i8 %t)
  %z = zext i8 %r to i64
  %m0 = mul i64 %h, 31
  %g0 = add i64 %m0, %z
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 14
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.bitreverse.i8, i64 %g0)
  ret void
}
@s.bitreverse.i16 = private constant [15 x i8] c"bitreverse.i16\00"
define internal void @run.bitreverse.i16() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %g0, %loop ]
  %p = getelementptr i128, ptr @w, i64 %i
  %x = load i128, ptr %p
  %t = trunc i128 %x to i16
  %r = call i16 @llvm.bitreverse.i16(i16 %t)
  %z = zext i16 %r to i64
  %m0 = mul i64 %h, 31
  %g0 = add i64 %m0, %z
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 14
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.bitreverse.i16, i64 %g0)
  ret void
}
@s.bitreverse.i32 = private constant [15 x i8] c"bitreverse.i32\00"
define internal void @run.bitreverse.i32() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %g0, %loop ]
  %p = getelementptr i128, ptr @w, i64 %i
  %x = load i128, ptr %p
  %t = trunc i128 %x to i32
  %r = call i32 @llvm.bitreverse.i32(i32 %t)
  %z = zext i32 %r to i64
  %m0 = mul i64 %h, 31
  %g0 = add i64 %m0, %z
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 14
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.bitreverse.i32, i64 %g0)
  ret void
}
@s.bitreverse.i64 = private constant [15 x i8] c"bitreverse.i64\00"
define internal void @run.bitreverse.i64() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %g0, %loop ]
  %p = getelementptr i128, ptr @w, i64 %i
  %x = load i128, ptr %p
  %t = trunc i128 %x to i64
  %r = call i64 @llvm.bitreverse.i64(i64 %t)
  %m0 = mul i64 %h, 31
  %g0 = add i64 %m0, %r
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 14
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.bitreverse.i64, i64 %g0)
  ret void
}
@s.bitreverse.i128 = private constant [16 x i8] c"bitreverse.i128\00"
define internal void @run.bitreverse.i128() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %g1, %loop ]
  %p = getelementptr i128, ptr @w, i64 %i
  %x = load i128, ptr %p
  %r = call i128 @llvm.bitreverse.i128(i128 %x)
  %lo = trunc i128 %r to i64
  %hs = lshr i128 %r, 64
  %hi = trunc i128 %hs to i64
  %m0 = mul i64 %h, 31
  %g0 = add i64 %m0, %lo
  %m1 = mul i64 %g0, 31
  %g1 = add i64 %m1, %hi
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 14
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.bitreverse.i128, i64 %g1)
  ret void
}
@s.bswap.i128 = private constant [11 x i8] c"bswap.i128\00"
define internal void @run.bswap.i128() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %g1, %loop ]
  %p = getelementptr i128, ptr @w, i64 %i
  %x = load i128, ptr %p
  %r = call i128 @llvm.bswap.i128(i128 %x)
  %lo = trunc i128 %r to i64
  %hs = lshr i128 %r, 64
  %hi = trunc i128 %hs to i64
  %m0 = mul i64 %h, 31
  %g0 = add i64 %m0, %lo
  %m1 = mul i64 %g0, 31
  %g1 = add i64 %m1, %hi
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 14
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.bswap.i128, i64 %g1)
  ret void
}
@s.fptosi.sat.i8.f64 = private constant [18 x i8] c"fptosi.sat.i8.f64\00"
define internal void @run.fptosi.sat.i8.f64() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %g0, %loop ]
  %p = getelementptr i64, ptr @d, i64 %i
  %x = load double, ptr %p
  %r = call i8 @llvm.fptosi.sat.i8.f64(double %x)
  %z = zext i8 %r to i64
  %m0 = mul i64 %h, 31
  %g0 = add i64 %m0, %z
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 48
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.fptosi.sat.i8.f64, i64 %g0)
  ret void
}
@s.fptosi.sat.i16.f64 = private constant [19 x i8] c"fptosi.sat.i16.f64\00"
define internal void @run.fptosi.sat.i16.f64() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %g0, %loop ]
  %p = getelementptr i64, ptr @d, i64 %i
  %x = load double, ptr %p
  %r = call i16 @llvm.fptosi.sat.i16.f64(double %x)
  %z = zext i16 %r to i64
  %m0 = mul i64 %h, 31
  %g0 = add i64 %m0, %z
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 48
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.fptosi.sat.i16.f64, i64 %g0)
  ret void
}
@s.fptosi.sat.i32.f64 = private constant [19 x i8] c"fptosi.sat.i32.f64\00"
define internal void @run.fptosi.sat.i32.f64() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %g0, %loop ]
  %p = getelementptr i64, ptr @d, i64 %i
  %x = load double, ptr %p
  %r = call i32 @llvm.fptosi.sat.i32.f64(double %x)
  %z = zext i32 %r to i64
  %m0 = mul i64 %h, 31
  %g0 = add i64 %m0, %z
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 48
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.fptosi.sat.i32.f64, i64 %g0)
  ret void
}
@s.fptosi.sat.i64.f64 = private constant [19 x i8] c"fptosi.sat.i64.f64\00"
define internal void @run.fptosi.sat.i64.f64() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %g0, %loop ]
  %p = getelementptr i64, ptr @d, i64 %i
  %x = load double, ptr %p
  %r = call i64 @llvm.fptosi.sat.i64.f64(double %x)
  %m0 = mul i64 %h, 31
  %g0 = add i64 %m0, %r
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 48
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.fptosi.sat.i64.f64, i64 %g0)
  ret void
}
@s.fptosi.sat.i128.f64 = private constant [20 x i8] c"fptosi.sat.i128.f64\00"
define internal void @run.fptosi.sat.i128.f64() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %g1, %loop ]
  %p = getelementptr i64, ptr @d, i64 %i
  %x = load double, ptr %p
  %r = call i128 @llvm.fptosi.sat.i128.f64(double %x)
  %lo = trunc i128 %r to i64
  %hs = lshr i128 %r, 64
  %hi = trunc i128 %hs to i64
  %m0 = mul i64 %h, 31
  %g0 = add i64 %m0, %lo
  %m1 = mul i64 %g0, 31
  %g1 = add i64 %m1, %hi
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 48
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.fptosi.sat.i128.f64, i64 %g1)
  ret void
}
@s.fptoui.sat.i8.f64 = private constant [18 x i8] c"fptoui.sat.i8.f64\00"
define internal void @run.fptoui.sat.i8.f64() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %g0, %loop ]
  %p = getelementptr i64, ptr @d, i64 %i
  %x = load double, ptr %p
  %r = call i8 @llvm.fptoui.sat.i8.f64(double %x)
  %z = zext i8 %r to i64
  %m0 = mul i64 %h, 31
  %g0 = add i64 %m0, %z
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 48
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.fptoui.sat.i8.f64, i64 %g0)
  ret void
}
@s.fptoui.sat.i16.f64 = private constant [19 x i8] c"fptoui.sat.i16.f64\00"
define internal void @run.fptoui.sat.i16.f64() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %g0, %loop ]
  %p = getelementptr i64, ptr @d, i64 %i
  %x = load double, ptr %p
  %r = call i16 @llvm.fptoui.sat.i16.f64(double %x)
  %z = zext i16 %r to i64
  %m0 = mul i64 %h, 31
  %g0 = add i64 %m0, %z
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 48
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.fptoui.sat.i16.f64, i64 %g0)
  ret void
}
@s.fptoui.sat.i32.f64 = private constant [19 x i8] c"fptoui.sat.i32.f64\00"
define internal void @run.fptoui.sat.i32.f64() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %g0, %loop ]
  %p = getelementptr i64, ptr @d, i64 %i
  %x = load double, ptr %p
  %r = call i32 @llvm.fptoui.sat.i32.f64(double %x)
  %z = zext i32 %r to i64
  %m0 = mul i64 %h, 31
  %g0 = add i64 %m0, %z
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 48
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.fptoui.sat.i32.f64, i64 %g0)
  ret void
}
@s.fptoui.sat.i64.f64 = private constant [19 x i8] c"fptoui.sat.i64.f64\00"
define internal void @run.fptoui.sat.i64.f64() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %g0, %loop ]
  %p = getelementptr i64, ptr @d, i64 %i
  %x = load double, ptr %p
  %r = call i64 @llvm.fptoui.sat.i64.f64(double %x)
  %m0 = mul i64 %h, 31
  %g0 = add i64 %m0, %r
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 48
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.fptoui.sat.i64.f64, i64 %g0)
  ret void
}
@s.fptoui.sat.i128.f64 = private constant [20 x i8] c"fptoui.sat.i128.f64\00"
define internal void @run.fptoui.sat.i128.f64() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %g1, %loop ]
  %p = getelementptr i64, ptr @d, i64 %i
  %x = load double, ptr %p
  %r = call i128 @llvm.fptoui.sat.i128.f64(double %x)
  %lo = trunc i128 %r to i64
  %hs = lshr i128 %r, 64
  %hi = trunc i128 %hs to i64
  %m0 = mul i64 %h, 31
  %g0 = add i64 %m0, %lo
  %m1 = mul i64 %g0, 31
  %g1 = add i64 %m1, %hi
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 48
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.fptoui.sat.i128.f64, i64 %g1)
  ret void
}
@s.fptosi.sat.i8.f32 = private constant [18 x i8] c"fptosi.sat.i8.f32\00"
define internal void @run.fptosi.sat.i8.f32() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %g0, %loop ]
  %p = getelementptr i64, ptr @d, i64 %i
  %x = load double, ptr %p
  %t = fptrunc double %x to float
  %r = call i8 @llvm.fptosi.sat.i8.f32(float %t)
  %z = zext i8 %r to i64
  %m0 = mul i64 %h, 31
  %g0 = add i64 %m0, %z
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 48
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.fptosi.sat.i8.f32, i64 %g0)
  ret void
}
@s.fptosi.sat.i16.f32 = private constant [19 x i8] c"fptosi.sat.i16.f32\00"
define internal void @run.fptosi.sat.i16.f32() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %g0, %loop ]
  %p = getelementptr i64, ptr @d, i64 %i
  %x = load double, ptr %p
  %t = fptrunc double %x to float
  %r = call i16 @llvm.fptosi.sat.i16.f32(float %t)
  %z = zext i16 %r to i64
  %m0 = mul i64 %h, 31
  %g0 = add i64 %m0, %z
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 48
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.fptosi.sat.i16.f32, i64 %g0)
  ret void
}
@s.fptosi.sat.i32.f32 = private constant [19 x i8] c"fptosi.sat.i32.f32\00"
define internal void @run.fptosi.sat.i32.f32() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %g0, %loop ]
  %p = getelementptr i64, ptr @d, i64 %i
  %x = load double, ptr %p
  %t = fptrunc double %x to float
  %r = call i32 @llvm.fptosi.sat.i32.f32(float %t)
  %z = zext i32 %r to i64
  %m0 = mul i64 %h, 31
  %g0 = add i64 %m0, %z
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 48
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.fptosi.sat.i32.f32, i64 %g0)
  ret void
}
@s.fptosi.sat.i64.f32 = private constant [19 x i8] c"fptosi.sat.i64.f32\00"
define internal void @run.fptosi.sat.i64.f32() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %g0, %loop ]
  %p = getelementptr i64, ptr @d, i64 %i
  %x = load double, ptr %p
  %t = fptrunc double %x to float
  %r = call i64 @llvm.fptosi.sat.i64.f32(float %t)
  %m0 = mul i64 %h, 31
  %g0 = add i64 %m0, %r
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 48
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.fptosi.sat.i64.f32, i64 %g0)
  ret void
}
@s.fptosi.sat.i128.f32 = private constant [20 x i8] c"fptosi.sat.i128.f32\00"
define internal void @run.fptosi.sat.i128.f32() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %g1, %loop ]
  %p = getelementptr i64, ptr @d, i64 %i
  %x = load double, ptr %p
  %t = fptrunc double %x to float
  %r = call i128 @llvm.fptosi.sat.i128.f32(float %t)
  %lo = trunc i128 %r to i64
  %hs = lshr i128 %r, 64
  %hi = trunc i128 %hs to i64
  %m0 = mul i64 %h, 31
  %g0 = add i64 %m0, %lo
  %m1 = mul i64 %g0, 31
  %g1 = add i64 %m1, %hi
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 48
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.fptosi.sat.i128.f32, i64 %g1)
  ret void
}
@s.fptoui.sat.i8.f32 = private constant [18 x i8] c"fptoui.sat.i8.f32\00"
define internal void @run.fptoui.sat.i8.f32() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %g0, %loop ]
  %p = getelementptr i64, ptr @d, i64 %i
  %x = load double, ptr %p
  %t = fptrunc double %x to float
  %r = call i8 @llvm.fptoui.sat.i8.f32(float %t)
  %z = zext i8 %r to i64
  %m0 = mul i64 %h, 31
  %g0 = add i64 %m0, %z
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 48
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.fptoui.sat.i8.f32, i64 %g0)
  ret void
}
@s.fptoui.sat.i16.f32 = private constant [19 x i8] c"fptoui.sat.i16.f32\00"
define internal void @run.fptoui.sat.i16.f32() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %g0, %loop ]
  %p = getelementptr i64, ptr @d, i64 %i
  %x = load double, ptr %p
  %t = fptrunc double %x to float
  %r = call i16 @llvm.fptoui.sat.i16.f32(float %t)
  %z = zext i16 %r to i64
  %m0 = mul i64 %h, 31
  %g0 = add i64 %m0, %z
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 48
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.fptoui.sat.i16.f32, i64 %g0)
  ret void
}
@s.fptoui.sat.i32.f32 = private constant [19 x i8] c"fptoui.sat.i32.f32\00"
define internal void @run.fptoui.sat.i32.f32() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %g0, %loop ]
  %p = getelementptr i64, ptr @d, i64 %i
  %x = load double, ptr %p
  %t = fptrunc double %x to float
  %r = call i32 @llvm.fptoui.sat.i32.f32(float %t)
  %z = zext i32 %r to i64
  %m0 = mul i64 %h, 31
  %g0 = add i64 %m0, %z
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 48
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.fptoui.sat.i32.f32, i64 %g0)
  ret void
}
@s.fptoui.sat.i64.f32 = private constant [19 x i8] c"fptoui.sat.i64.f32\00"
define internal void @run.fptoui.sat.i64.f32() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %g0, %loop ]
  %p = getelementptr i64, ptr @d, i64 %i
  %x = load double, ptr %p
  %t = fptrunc double %x to float
  %r = call i64 @llvm.fptoui.sat.i64.f32(float %t)
  %m0 = mul i64 %h, 31
  %g0 = add i64 %m0, %r
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 48
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.fptoui.sat.i64.f32, i64 %g0)
  ret void
}
@s.fptoui.sat.i128.f32 = private constant [20 x i8] c"fptoui.sat.i128.f32\00"
define internal void @run.fptoui.sat.i128.f32() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %g1, %loop ]
  %p = getelementptr i64, ptr @d, i64 %i
  %x = load double, ptr %p
  %t = fptrunc double %x to float
  %r = call i128 @llvm.fptoui.sat.i128.f32(float %t)
  %lo = trunc i128 %r to i64
  %hs = lshr i128 %r, 64
  %hi = trunc i128 %hs to i64
  %m0 = mul i64 %h, 31
  %g0 = add i64 %m0, %lo
  %m1 = mul i64 %g0, 31
  %g1 = add i64 %m1, %hi
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 48
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.fptoui.sat.i128.f32, i64 %g1)
  ret void
}
@s.sadd.with.overflow.i128 = private constant [24 x i8] c"sadd.with.overflow.i128\00"
define internal void @run.sadd.with.overflow.i128() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %g2, %loop ]
  %iy = urem i64 %i, 14
  %ix = udiv i64 %i, 14
  %p = getelementptr i128, ptr @w, i64 %ix
  %q = getelementptr i128, ptr @w, i64 %iy
  %x = load i128, ptr %p
  %y = load i128, ptr %q
  %s = call {i128, i1} @llvm.sadd.with.overflow.i128(i128 %x, i128 %y)
  %r = extractvalue {i128, i1} %s, 0
  %o = extractvalue {i128, i1} %s, 1
  %oz = zext i1 %o to i64
  %lo = trunc i128 %r to i64
  %hs = lshr i128 %r, 64
  %hi = trunc i128 %hs to i64
  %m0 = mul i64 %h, 31
  %g0 = add i64 %m0, %lo
  %m1 = mul i64 %g0, 31
  %g1 = add i64 %m1, %hi
  %m2 = mul i64 %g1, 31
  %g2 = add i64 %m2, %oz
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 196
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.sadd.with.overflow.i128, i64 %g2)
  ret void
}
@s.sadd.sat.i128 = private constant [14 x i8] c"sadd.sat.i128\00"
define internal void @run.sadd.sat.i128() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %g1, %loop ]
  %iy = urem i64 %i, 14
  %ix = udiv i64 %i, 14
  %p = getelementptr i128, ptr @w, i64 %ix
  %q = getelementptr i128, ptr @w, i64 %iy
  %x = load i128, ptr %p
  %y = load i128, ptr %q
  %s = call i128 @llvm.sadd.sat.i128(i128 %x, i128 %y)
  %lo = trunc i128 %s to i64
  %hs = lshr i128 %s, 64
  %hi = trunc i128 %hs to i64
  %m0 = mul i64 %h, 31
  %g0 = add i64 %m0, %lo
  %m1 = mul i64 %g0, 31
  %g1 = add i64 %m1, %hi
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 196
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.sadd.sat.i128, i64 %g1)
  ret void
}
@s.sadd.with.overflow.i100 = private constant [24 x i8] c"sadd.with.overflow.i100\00"
define internal void @run.sadd.with.overflow.i100() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %g2, %loop ]
  %iy = urem i64 %i, 14
  %ix = udiv i64 %i, 14
  %p = getelementptr i128, ptr @w, i64 %ix
  %q = getelementptr i128, ptr @w, i64 %iy
  %x = load i128, ptr %p
  %y = load i128, ptr %q
  %tx = trunc i128 %x to i100
  %ty = trunc i128 %y to i100
  %s = call {i100, i1} @llvm.sadd.with.overflow.i100(i100 %tx, i100 %ty)
  %r = extractvalue {i100, i1} %s, 0
  %o = extractvalue {i100, i1} %s, 1
  %oz = zext i1 %o to i64
  %zz = zext i100 %r to i128
  %lo = trunc i128 %zz to i64
  %hs = lshr i128 %zz, 64
  %hi = trunc i128 %hs to i64
  %m0 = mul i64 %h, 31
  %g0 = add i64 %m0, %lo
  %m1 = mul i64 %g0, 31
  %g1 = add i64 %m1, %hi
  %m2 = mul i64 %g1, 31
  %g2 = add i64 %m2, %oz
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 196
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.sadd.with.overflow.i100, i64 %g2)
  ret void
}
@s.ssub.with.overflow.i128 = private constant [24 x i8] c"ssub.with.overflow.i128\00"
define internal void @run.ssub.with.overflow.i128() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %g2, %loop ]
  %iy = urem i64 %i, 14
  %ix = udiv i64 %i, 14
  %p = getelementptr i128, ptr @w, i64 %ix
  %q = getelementptr i128, ptr @w, i64 %iy
  %x = load i128, ptr %p
  %y = load i128, ptr %q
  %s = call {i128, i1} @llvm.ssub.with.overflow.i128(i128 %x, i128 %y)
  %r = extractvalue {i128, i1} %s, 0
  %o = extractvalue {i128, i1} %s, 1
  %oz = zext i1 %o to i64
  %lo = trunc i128 %r to i64
  %hs = lshr i128 %r, 64
  %hi = trunc i128 %hs to i64
  %m0 = mul i64 %h, 31
  %g0 = add i64 %m0, %lo
  %m1 = mul i64 %g0, 31
  %g1 = add i64 %m1, %hi
  %m2 = mul i64 %g1, 31
  %g2 = add i64 %m2, %oz
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 196
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.ssub.with.overflow.i128, i64 %g2)
  ret void
}
@s.ssub.sat.i128 = private constant [14 x i8] c"ssub.sat.i128\00"
define internal void @run.ssub.sat.i128() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %g1, %loop ]
  %iy = urem i64 %i, 14
  %ix = udiv i64 %i, 14
  %p = getelementptr i128, ptr @w, i64 %ix
  %q = getelementptr i128, ptr @w, i64 %iy
  %x = load i128, ptr %p
  %y = load i128, ptr %q
  %s = call i128 @llvm.ssub.sat.i128(i128 %x, i128 %y)
  %lo = trunc i128 %s to i64
  %hs = lshr i128 %s, 64
  %hi = trunc i128 %hs to i64
  %m0 = mul i64 %h, 31
  %g0 = add i64 %m0, %lo
  %m1 = mul i64 %g0, 31
  %g1 = add i64 %m1, %hi
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 196
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.ssub.sat.i128, i64 %g1)
  ret void
}
@s.smul.with.overflow.i128 = private constant [24 x i8] c"smul.with.overflow.i128\00"
define internal void @run.smul.with.overflow.i128() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %g2, %loop ]
  %iy = urem i64 %i, 14
  %ix = udiv i64 %i, 14
  %p = getelementptr i128, ptr @w, i64 %ix
  %q = getelementptr i128, ptr @w, i64 %iy
  %x = load i128, ptr %p
  %y = load i128, ptr %q
  %s = call {i128, i1} @llvm.smul.with.overflow.i128(i128 %x, i128 %y)
  %r = extractvalue {i128, i1} %s, 0
  %o = extractvalue {i128, i1} %s, 1
  %oz = zext i1 %o to i64
  %lo = trunc i128 %r to i64
  %hs = lshr i128 %r, 64
  %hi = trunc i128 %hs to i64
  %m0 = mul i64 %h, 31
  %g0 = add i64 %m0, %lo
  %m1 = mul i64 %g0, 31
  %g1 = add i64 %m1, %hi
  %m2 = mul i64 %g1, 31
  %g2 = add i64 %m2, %oz
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 196
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.smul.with.overflow.i128, i64 %g2)
  ret void
}
@s.smul.with.overflow.i100 = private constant [24 x i8] c"smul.with.overflow.i100\00"
define internal void @run.smul.with.overflow.i100() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %g2, %loop ]
  %iy = urem i64 %i, 14
  %ix = udiv i64 %i, 14
  %p = getelementptr i128, ptr @w, i64 %ix
  %q = getelementptr i128, ptr @w, i64 %iy
  %x = load i128, ptr %p
  %y = load i128, ptr %q
  %tx = trunc i128 %x to i100
  %ty = trunc i128 %y to i100
  %s = call {i100, i1} @llvm.smul.with.overflow.i100(i100 %tx, i100 %ty)
  %r = extractvalue {i100, i1} %s, 0
  %o = extractvalue {i100, i1} %s, 1
  %oz = zext i1 %o to i64
  %zz = zext i100 %r to i128
  %lo = trunc i128 %zz to i64
  %hs = lshr i128 %zz, 64
  %hi = trunc i128 %hs to i64
  %m0 = mul i64 %h, 31
  %g0 = add i64 %m0, %lo
  %m1 = mul i64 %g0, 31
  %g1 = add i64 %m1, %hi
  %m2 = mul i64 %g1, 31
  %g2 = add i64 %m2, %oz
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 196
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.smul.with.overflow.i100, i64 %g2)
  ret void
}
@s.uadd.with.overflow.i128 = private constant [24 x i8] c"uadd.with.overflow.i128\00"
define internal void @run.uadd.with.overflow.i128() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %g2, %loop ]
  %iy = urem i64 %i, 14
  %ix = udiv i64 %i, 14
  %p = getelementptr i128, ptr @w, i64 %ix
  %q = getelementptr i128, ptr @w, i64 %iy
  %x = load i128, ptr %p
  %y = load i128, ptr %q
  %s = call {i128, i1} @llvm.uadd.with.overflow.i128(i128 %x, i128 %y)
  %r = extractvalue {i128, i1} %s, 0
  %o = extractvalue {i128, i1} %s, 1
  %oz = zext i1 %o to i64
  %lo = trunc i128 %r to i64
  %hs = lshr i128 %r, 64
  %hi = trunc i128 %hs to i64
  %m0 = mul i64 %h, 31
  %g0 = add i64 %m0, %lo
  %m1 = mul i64 %g0, 31
  %g1 = add i64 %m1, %hi
  %m2 = mul i64 %g1, 31
  %g2 = add i64 %m2, %oz
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 196
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.uadd.with.overflow.i128, i64 %g2)
  ret void
}
@s.uadd.sat.i128 = private constant [14 x i8] c"uadd.sat.i128\00"
define internal void @run.uadd.sat.i128() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %g1, %loop ]
  %iy = urem i64 %i, 14
  %ix = udiv i64 %i, 14
  %p = getelementptr i128, ptr @w, i64 %ix
  %q = getelementptr i128, ptr @w, i64 %iy
  %x = load i128, ptr %p
  %y = load i128, ptr %q
  %s = call i128 @llvm.uadd.sat.i128(i128 %x, i128 %y)
  %lo = trunc i128 %s to i64
  %hs = lshr i128 %s, 64
  %hi = trunc i128 %hs to i64
  %m0 = mul i64 %h, 31
  %g0 = add i64 %m0, %lo
  %m1 = mul i64 %g0, 31
  %g1 = add i64 %m1, %hi
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 196
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.uadd.sat.i128, i64 %g1)
  ret void
}
@s.uadd.with.overflow.i100 = private constant [24 x i8] c"uadd.with.overflow.i100\00"
define internal void @run.uadd.with.overflow.i100() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %g2, %loop ]
  %iy = urem i64 %i, 14
  %ix = udiv i64 %i, 14
  %p = getelementptr i128, ptr @w, i64 %ix
  %q = getelementptr i128, ptr @w, i64 %iy
  %x = load i128, ptr %p
  %y = load i128, ptr %q
  %tx = trunc i128 %x to i100
  %ty = trunc i128 %y to i100
  %s = call {i100, i1} @llvm.uadd.with.overflow.i100(i100 %tx, i100 %ty)
  %r = extractvalue {i100, i1} %s, 0
  %o = extractvalue {i100, i1} %s, 1
  %oz = zext i1 %o to i64
  %zz = zext i100 %r to i128
  %lo = trunc i128 %zz to i64
  %hs = lshr i128 %zz, 64
  %hi = trunc i128 %hs to i64
  %m0 = mul i64 %h, 31
  %g0 = add i64 %m0, %lo
  %m1 = mul i64 %g0, 31
  %g1 = add i64 %m1, %hi
  %m2 = mul i64 %g1, 31
  %g2 = add i64 %m2, %oz
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 196
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.uadd.with.overflow.i100, i64 %g2)
  ret void
}
@s.usub.with.overflow.i128 = private constant [24 x i8] c"usub.with.overflow.i128\00"
define internal void @run.usub.with.overflow.i128() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %g2, %loop ]
  %iy = urem i64 %i, 14
  %ix = udiv i64 %i, 14
  %p = getelementptr i128, ptr @w, i64 %ix
  %q = getelementptr i128, ptr @w, i64 %iy
  %x = load i128, ptr %p
  %y = load i128, ptr %q
  %s = call {i128, i1} @llvm.usub.with.overflow.i128(i128 %x, i128 %y)
  %r = extractvalue {i128, i1} %s, 0
  %o = extractvalue {i128, i1} %s, 1
  %oz = zext i1 %o to i64
  %lo = trunc i128 %r to i64
  %hs = lshr i128 %r, 64
  %hi = trunc i128 %hs to i64
  %m0 = mul i64 %h, 31
  %g0 = add i64 %m0, %lo
  %m1 = mul i64 %g0, 31
  %g1 = add i64 %m1, %hi
  %m2 = mul i64 %g1, 31
  %g2 = add i64 %m2, %oz
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 196
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.usub.with.overflow.i128, i64 %g2)
  ret void
}
@s.usub.sat.i128 = private constant [14 x i8] c"usub.sat.i128\00"
define internal void @run.usub.sat.i128() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %g1, %loop ]
  %iy = urem i64 %i, 14
  %ix = udiv i64 %i, 14
  %p = getelementptr i128, ptr @w, i64 %ix
  %q = getelementptr i128, ptr @w, i64 %iy
  %x = load i128, ptr %p
  %y = load i128, ptr %q
  %s = call i128 @llvm.usub.sat.i128(i128 %x, i128 %y)
  %lo = trunc i128 %s to i64
  %hs = lshr i128 %s, 64
  %hi = trunc i128 %hs to i64
  %m0 = mul i64 %h, 31
  %g0 = add i64 %m0, %lo
  %m1 = mul i64 %g0, 31
  %g1 = add i64 %m1, %hi
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 196
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.usub.sat.i128, i64 %g1)
  ret void
}
@s.umul.with.overflow.i128 = private constant [24 x i8] c"umul.with.overflow.i128\00"
define internal void @run.umul.with.overflow.i128() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %g2, %loop ]
  %iy = urem i64 %i, 14
  %ix = udiv i64 %i, 14
  %p = getelementptr i128, ptr @w, i64 %ix
  %q = getelementptr i128, ptr @w, i64 %iy
  %x = load i128, ptr %p
  %y = load i128, ptr %q
  %s = call {i128, i1} @llvm.umul.with.overflow.i128(i128 %x, i128 %y)
  %r = extractvalue {i128, i1} %s, 0
  %o = extractvalue {i128, i1} %s, 1
  %oz = zext i1 %o to i64
  %lo = trunc i128 %r to i64
  %hs = lshr i128 %r, 64
  %hi = trunc i128 %hs to i64
  %m0 = mul i64 %h, 31
  %g0 = add i64 %m0, %lo
  %m1 = mul i64 %g0, 31
  %g1 = add i64 %m1, %hi
  %m2 = mul i64 %g1, 31
  %g2 = add i64 %m2, %oz
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 196
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.umul.with.overflow.i128, i64 %g2)
  ret void
}
@s.umul.with.overflow.i100 = private constant [24 x i8] c"umul.with.overflow.i100\00"
define internal void @run.umul.with.overflow.i100() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %g2, %loop ]
  %iy = urem i64 %i, 14
  %ix = udiv i64 %i, 14
  %p = getelementptr i128, ptr @w, i64 %ix
  %q = getelementptr i128, ptr @w, i64 %iy
  %x = load i128, ptr %p
  %y = load i128, ptr %q
  %tx = trunc i128 %x to i100
  %ty = trunc i128 %y to i100
  %s = call {i100, i1} @llvm.umul.with.overflow.i100(i100 %tx, i100 %ty)
  %r = extractvalue {i100, i1} %s, 0
  %o = extractvalue {i100, i1} %s, 1
  %oz = zext i1 %o to i64
  %zz = zext i100 %r to i128
  %lo = trunc i128 %zz to i64
  %hs = lshr i128 %zz, 64
  %hi = trunc i128 %hs to i64
  %m0 = mul i64 %h, 31
  %g0 = add i64 %m0, %lo
  %m1 = mul i64 %g0, 31
  %g1 = add i64 %m1, %hi
  %m2 = mul i64 %g1, 31
  %g2 = add i64 %m2, %oz
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 196
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.umul.with.overflow.i100, i64 %g2)
  ret void
}
@s.minimumnum.f64 = private constant [15 x i8] c"minimumnum.f64\00"
define internal void @run.minimumnum.f64() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %g0, %loop ]
  %iy = urem i64 %i, 48
  %ix = udiv i64 %i, 48
  %p = getelementptr i64, ptr @d, i64 %ix
  %q = getelementptr i64, ptr @d, i64 %iy
  %x = load double, ptr %p
  %y = load double, ptr %q
  %r = call double @llvm.minimumnum.f64(double %x, double %y)
  %z = bitcast double %r to i64
  %m0 = mul i64 %h, 31
  %g0 = add i64 %m0, %z
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 2304
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.minimumnum.f64, i64 %g0)
  ret void
}
@s.maximumnum.f64 = private constant [15 x i8] c"maximumnum.f64\00"
define internal void @run.maximumnum.f64() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %g0, %loop ]
  %iy = urem i64 %i, 48
  %ix = udiv i64 %i, 48
  %p = getelementptr i64, ptr @d, i64 %ix
  %q = getelementptr i64, ptr @d, i64 %iy
  %x = load double, ptr %p
  %y = load double, ptr %q
  %r = call double @llvm.maximumnum.f64(double %x, double %y)
  %z = bitcast double %r to i64
  %m0 = mul i64 %h, 31
  %g0 = add i64 %m0, %z
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 2304
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.maximumnum.f64, i64 %g0)
  ret void
}
define i32 @main() {
  call void @run.bitreverse.i8()
  call void @run.bitreverse.i16()
  call void @run.bitreverse.i32()
  call void @run.bitreverse.i64()
  call void @run.bitreverse.i128()
  call void @run.bswap.i128()
  call void @run.fptosi.sat.i8.f64()
  call void @run.fptosi.sat.i16.f64()
  call void @run.fptosi.sat.i32.f64()
  call void @run.fptosi.sat.i64.f64()
  call void @run.fptosi.sat.i128.f64()
  call void @run.fptoui.sat.i8.f64()
  call void @run.fptoui.sat.i16.f64()
  call void @run.fptoui.sat.i32.f64()
  call void @run.fptoui.sat.i64.f64()
  call void @run.fptoui.sat.i128.f64()
  call void @run.fptosi.sat.i8.f32()
  call void @run.fptosi.sat.i16.f32()
  call void @run.fptosi.sat.i32.f32()
  call void @run.fptosi.sat.i64.f32()
  call void @run.fptosi.sat.i128.f32()
  call void @run.fptoui.sat.i8.f32()
  call void @run.fptoui.sat.i16.f32()
  call void @run.fptoui.sat.i32.f32()
  call void @run.fptoui.sat.i64.f32()
  call void @run.fptoui.sat.i128.f32()
  call void @run.sadd.with.overflow.i128()
  call void @run.sadd.sat.i128()
  call void @run.sadd.with.overflow.i100()
  call void @run.ssub.with.overflow.i128()
  call void @run.ssub.sat.i128()
  call void @run.smul.with.overflow.i128()
  call void @run.smul.with.overflow.i100()
  call void @run.uadd.with.overflow.i128()
  call void @run.uadd.sat.i128()
  call void @run.uadd.with.overflow.i100()
  call void @run.usub.with.overflow.i128()
  call void @run.usub.sat.i128()
  call void @run.umul.with.overflow.i128()
  call void @run.umul.with.overflow.i100()
  call void @run.minimumnum.f64()
  call void @run.maximumnum.f64()
  ret i32 0
}
