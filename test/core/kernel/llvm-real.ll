; What zlib and Lua at -O2 need of the direct emission (llvm-direct-real-1223; the census of trial2's amd64-O2 modules: zlib's
; slide_hash and fill_window, llvm.usub.sat.v8i32; gz_avail, inflate_fast and inflate, ptrtoaddr; Lua's varinfo, a getelementptr
; of a constant <16 x i64> index; math_acos, math_asin and math_atan, llvm.acos, llvm.asin and llvm.atan2). The base's emission
; refuses the module (direct/vector). The saturating family whole: uadd, usub, sadd and ssub at i8, i16, i32 and i64, and of
; vectors (<8 x i32> as slide_hash's, <16 x i8>, <8 x i16>, <2 x i64>, <4 x i32>, <4 x i16>), each lane printed as a 32-bit
; word; ptrtoaddr against ptrtoint; a getelementptr of a scalar base and a vector index, of a vector base and a scalar index, and of
; a variable vector index (the bytes at each lane's address); acos, asin, atan, atan2, sinh, cosh, tanh of doubles and acos and
; atan2 of floats by musl's functions, their bits. The expected output is lli's (LLVM 23.1.5 on arm64, the module without its
; target lines, which lli runs on this host; no value here depends on the target). A NaN a math function makes itself has a sign
; its host keys, as in llvm-real's NaN rule (a300's D1: acos at 1+ulp, -1-ulp, 2 and +inf, asin at -1-ulp, acosf(1+ulp) and
; asinf(2) are negative on ci and the evaluator, x86-64's default NaN, right for this x86_64 module, and positive under lli on
; arm64; LangRef leaves a NaN's sign unspecified), so the fixture holds no such NaN. bin/core-kernel llvm-direct runs it on ci
; and on CR3's evaluator, each run's status 0, its error output empty and its output
;   i8 -56 0 127 0
;   i8 -1 0 -128 0
;   i8 -1 -2 0 -2
;   i8 12 0 12 -2
;   i8 -127 127 -127 -128
;   i8 -1 0 126 127
;   i16 -5536 0 32767 0
;   i16 -1 5536 0 -32768
;   i16 -1 0 -2 0
;   i16 -32768 0 -32768 32767
;   i32 -294967296 0 2147483647 0
;   i32 -1 294967296 0 -2147483648
;   i32 -1 -3 1 -3
;   i32 -2147483648 0 -2147483648 2147483647
;   i64 f9ccd8a1c5080000 0
;   i64 0 0
;   i64 7fffffffffffffff 1
;   i64 0 2
;   i64 ffffffffffffffff 1
;   i64 633275e3af80000 0
;   i64 0 1
;   i64 8000000000000000 2
;   i64 8 0
;   i64 0 0
;   i64 8 1
;   i64 fffffffffffffffe 2
;   v 0
;   v 0
;   v 0
;   v 0
;   v 1
;   v 7fff
;   v 8000
;   v ffff7fff
;   v ffffff00
;   v ffffffff
;   v 818001ff
;   v ffffffff
;   v 0
;   v 0
;   v 0
;   v 0
;   v 80007fff
;   v 0
;   v 80007fff
;   v ff9c8000
;   v 80007fff
;   v fffe0002
;   v 80007fff
;   v 12c7fff
;   v ffffffff
;   v ffffffff
;   v c
;   v 0
;   v 0
;   v 80000000
;   v ffffffff
;   v 7fffffff
;   v 7fffffff
;   v 80000000
;   v fffffff5
;   v 0
;   v 0
;   v fffe
;   v 0
;   v 0
;   ptrtoaddr 1 5
;   gep 81 27258
;   gep 99 0
;   m 3ff0c152382d7366
;   m bfd02be9ce0b87cd
;   m 3ff3fc176b7a8560
;   m c0056c6e7397f5ae
;   m 3fea506b2dd3c690
;   m 400e18fa0df2d9bc
;   m 3fbfd5992bc4b834
;   m 0000000040060a92
;   m 000000003ea4bc7d

target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@fs = private constant [16 x i8] c"%s %d %d %d %d\0A\00"
@fq = private constant [12 x i8] c"%s %llx %d\0A\00"
@fv = private constant [7 x i8] c"%s %x\0A\00"
@fd = private constant [12 x i8] c"%s %016llx\0A\00"
@fp = private constant [10 x i8] c"%s %d %d\0A\00"
@n8 = private constant [3 x i8] c"i8\00"
@n16 = private constant [4 x i8] c"i16\00"
@n32 = private constant [4 x i8] c"i32\00"
@n64 = private constant [4 x i8] c"i64\00"
@nv = private constant [2 x i8] c"v\00"
@nm = private constant [2 x i8] c"m\00"
@npa = private constant [10 x i8] c"ptrtoaddr\00"
@ngp = private constant [4 x i8] c"gep\00"
@bytes = private global [64 x i8] c"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"
@sink = global i64 0

declare i32 @printf(ptr, ...)
declare i8 @llvm.uadd.sat.i8(i8, i8)
declare i8 @llvm.usub.sat.i8(i8, i8)
declare i8 @llvm.sadd.sat.i8(i8, i8)
declare i8 @llvm.ssub.sat.i8(i8, i8)
declare i16 @llvm.uadd.sat.i16(i16, i16)
declare i16 @llvm.usub.sat.i16(i16, i16)
declare i16 @llvm.sadd.sat.i16(i16, i16)
declare i16 @llvm.ssub.sat.i16(i16, i16)
declare i32 @llvm.uadd.sat.i32(i32, i32)
declare i32 @llvm.usub.sat.i32(i32, i32)
declare i32 @llvm.sadd.sat.i32(i32, i32)
declare i32 @llvm.ssub.sat.i32(i32, i32)
declare i64 @llvm.uadd.sat.i64(i64, i64)
declare i64 @llvm.usub.sat.i64(i64, i64)
declare i64 @llvm.sadd.sat.i64(i64, i64)
declare i64 @llvm.ssub.sat.i64(i64, i64)
declare <8 x i32> @llvm.usub.sat.v8i32(<8 x i32>, <8 x i32>)
declare <16 x i8> @llvm.uadd.sat.v16i8(<16 x i8>, <16 x i8>)
declare <8 x i16> @llvm.sadd.sat.v8i16(<8 x i16>, <8 x i16>)
declare <8 x i16> @llvm.ssub.sat.v8i16(<8 x i16>, <8 x i16>)
declare <2 x i64> @llvm.uadd.sat.v2i64(<2 x i64>, <2 x i64>)
declare <2 x i64> @llvm.ssub.sat.v2i64(<2 x i64>, <2 x i64>)
declare <4 x i32> @llvm.sadd.sat.v4i32(<4 x i32>, <4 x i32>)
declare <4 x i16> @llvm.usub.sat.v4i16(<4 x i16>, <4 x i16>)
declare double @llvm.acos.f64(double)
declare double @llvm.asin.f64(double)
declare double @llvm.atan.f64(double)
declare double @llvm.atan2.f64(double, double)
declare double @llvm.sinh.f64(double)
declare double @llvm.cosh.f64(double)
declare double @llvm.tanh.f64(double)
declare float @llvm.acos.f32(float)
declare float @llvm.atan2.f32(float, float)

; the four scalar ones at a width, each over the pairs (a, b), printed sign-extended
define void @s8(i8 %a, i8 %b) {
  %u = call i8 @llvm.uadd.sat.i8(i8 %a, i8 %b)
  %v = call i8 @llvm.usub.sat.i8(i8 %a, i8 %b)
  %s = call i8 @llvm.sadd.sat.i8(i8 %a, i8 %b)
  %t = call i8 @llvm.ssub.sat.i8(i8 %a, i8 %b)
  %u1 = sext i8 %u to i32
  %v1 = sext i8 %v to i32
  %s1 = sext i8 %s to i32
  %t1 = sext i8 %t to i32
  call i32 (ptr, ...) @printf(ptr @fs, ptr @n8, i32 %u1, i32 %v1, i32 %s1, i32 %t1)
  ret void
}
define void @s16(i16 %a, i16 %b) {
  %u = call i16 @llvm.uadd.sat.i16(i16 %a, i16 %b)
  %v = call i16 @llvm.usub.sat.i16(i16 %a, i16 %b)
  %s = call i16 @llvm.sadd.sat.i16(i16 %a, i16 %b)
  %t = call i16 @llvm.ssub.sat.i16(i16 %a, i16 %b)
  %u1 = sext i16 %u to i32
  %v1 = sext i16 %v to i32
  %s1 = sext i16 %s to i32
  %t1 = sext i16 %t to i32
  call i32 (ptr, ...) @printf(ptr @fs, ptr @n16, i32 %u1, i32 %v1, i32 %s1, i32 %t1)
  ret void
}
define void @s32(i32 %a, i32 %b) {
  %u = call i32 @llvm.uadd.sat.i32(i32 %a, i32 %b)
  %v = call i32 @llvm.usub.sat.i32(i32 %a, i32 %b)
  %s = call i32 @llvm.sadd.sat.i32(i32 %a, i32 %b)
  %t = call i32 @llvm.ssub.sat.i32(i32 %a, i32 %b)
  call i32 (ptr, ...) @printf(ptr @fs, ptr @n32, i32 %u, i32 %v, i32 %s, i32 %t)
  ret void
}
define void @s64(i64 %a, i64 %b) {
  %u = call i64 @llvm.uadd.sat.i64(i64 %a, i64 %b)
  %v = call i64 @llvm.usub.sat.i64(i64 %a, i64 %b)
  %s = call i64 @llvm.sadd.sat.i64(i64 %a, i64 %b)
  %t = call i64 @llvm.ssub.sat.i64(i64 %a, i64 %b)
  %x = xor i64 %u, %v
  %y = xor i64 %s, %t
  %c = icmp eq i64 %u, -1
  %c1 = zext i1 %c to i32
  call i32 (ptr, ...) @printf(ptr @fq, ptr @n64, i64 %u, i32 %c1)
  call i32 (ptr, ...) @printf(ptr @fq, ptr @n64, i64 %v, i32 0)
  call i32 (ptr, ...) @printf(ptr @fq, ptr @n64, i64 %s, i32 1)
  call i32 (ptr, ...) @printf(ptr @fq, ptr @n64, i64 %t, i32 2)
  ret void
}

; a vector's lanes printed one by one
define void @pv32(ptr %p) {
  br label %l
l:
  %i = phi i32 [ 0, %0 ], [ %j, %l ]
  %q = getelementptr i32, ptr %p, i32 %i
  %e = load i32, ptr %q
  call i32 (ptr, ...) @printf(ptr @fv, ptr @nv, i32 %e)
  %j = add i32 %i, 1
  %d = icmp eq i32 %j, 8
  br i1 %d, label %x, label %l
x:
  ret void
}

; zlib's slide_hash at -O2, its shape: 8 hash heads loaded, each less the window's size, 0 at least, stored
define void @slide(ptr %p) {
  %h = load <8 x i32>, ptr %p, align 4
  %r = call <8 x i32> @llvm.usub.sat.v8i32(<8 x i32> %h, <8 x i32> splat (i32 32768))
  store <8 x i32> %r, ptr %p, align 4
  ret void
}

define i32 @main() {
  %buf = alloca <8 x i32>, align 32
  call void @s8(i8 100, i8 100)
  call void @s8(i8 -100, i8 -100)
  call void @s8(i8 -1, i8 1)
  call void @s8(i8 5, i8 7)
  call void @s8(i8 -128, i8 1)
  call void @s8(i8 127, i8 -1)
  call void @s16(i16 30000, i16 30000)
  call void @s16(i16 -30000, i16 30000)
  call void @s16(i16 -1, i16 -1)
  call void @s16(i16 0, i16 -32768)
  call void @s32(i32 2000000000, i32 2000000000)
  call void @s32(i32 -2000000000, i32 2000000000)
  call void @s32(i32 -1, i32 2)
  call void @s32(i32 0, i32 -2147483648)
  call void @s64(i64 9000000000000000000, i64 9000000000000000000)
  call void @s64(i64 -9000000000000000000, i64 9000000000000000000)
  call void @s64(i64 3, i64 5)
  ; zlib's: hash chains below and above the window
  store <8 x i32> <i32 0, i32 1, i32 32767, i32 32768, i32 32769, i32 65535, i32 65536, i32 -1>, ptr %buf, align 4
  call void @slide(ptr %buf)
  call void @pv32(ptr %buf)
  %a = call <16 x i8> @llvm.uadd.sat.v16i8(<16 x i8> <i8 0, i8 1, i8 127, i8 128, i8 200, i8 255, i8 250, i8 6, i8 0, i8 1, i8 127, i8 128, i8 200, i8 255, i8 250, i8 6>, <16 x i8> <i8 0, i8 255, i8 128, i8 127, i8 100, i8 1, i8 5, i8 250, i8 255, i8 0, i8 1, i8 1, i8 55, i8 0, i8 6, i8 249>)
  %ab = bitcast <16 x i8> %a to <4 x i32>
  %a8 = shufflevector <4 x i32> %ab, <4 x i32> zeroinitializer, <8 x i32> <i32 0, i32 1, i32 2, i32 3, i32 4, i32 5, i32 6, i32 7>
  store <8 x i32> %a8, ptr %buf, align 4
  call void @pv32(ptr %buf)
  %b = call <8 x i16> @llvm.sadd.sat.v8i16(<8 x i16> <i16 32767, i16 -32768, i16 1, i16 -1, i16 20000, i16 -20000, i16 0, i16 100>, <8 x i16> <i16 1, i16 -1, i16 -1, i16 1, i16 20000, i16 -20000, i16 -32768, i16 -200>)
  %c = call <8 x i16> @llvm.ssub.sat.v8i16(<8 x i16> <i16 32767, i16 -32768, i16 1, i16 -1, i16 20000, i16 -20000, i16 0, i16 100>, <8 x i16> <i16 -1, i16 1, i16 -1, i16 1, i16 -20000, i16 20000, i16 -32768, i16 -200>)
  %bb = bitcast <8 x i16> %b to <4 x i32>
  %cb = bitcast <8 x i16> %c to <4 x i32>
  %bc = shufflevector <4 x i32> %bb, <4 x i32> %cb, <8 x i32> <i32 0, i32 1, i32 2, i32 3, i32 4, i32 5, i32 6, i32 7>
  store <8 x i32> %bc, ptr %buf, align 4
  call void @pv32(ptr %buf)
  %d = call <2 x i64> @llvm.uadd.sat.v2i64(<2 x i64> <i64 -2, i64 5>, <2 x i64> <i64 3, i64 7>)
  %e = call <2 x i64> @llvm.ssub.sat.v2i64(<2 x i64> <i64 -9223372036854775807, i64 9223372036854775807>, <2 x i64> <i64 2, i64 -1>)
  %db = bitcast <2 x i64> %d to <4 x i32>
  %eb = bitcast <2 x i64> %e to <4 x i32>
  %de = shufflevector <4 x i32> %db, <4 x i32> %eb, <8 x i32> <i32 0, i32 1, i32 2, i32 3, i32 4, i32 5, i32 6, i32 7>
  store <8 x i32> %de, ptr %buf, align 4
  call void @pv32(ptr %buf)
  %f = call <4 x i32> @llvm.sadd.sat.v4i32(<4 x i32> <i32 2147483647, i32 -2147483648, i32 -5, i32 7>, <4 x i32> <i32 1, i32 -1, i32 -6, i32 -7>)
  %g = call <4 x i16> @llvm.usub.sat.v4i16(<4 x i16> <i16 0, i16 1, i16 65535, i16 300>, <4 x i16> <i16 1, i16 1, i16 1, i16 400>)
  %gb = bitcast <4 x i16> %g to <2 x i32>
  %g4 = shufflevector <2 x i32> %gb, <2 x i32> zeroinitializer, <4 x i32> <i32 0, i32 1, i32 2, i32 3>
  %fg = shufflevector <4 x i32> %f, <4 x i32> %g4, <8 x i32> <i32 0, i32 1, i32 2, i32 3, i32 4, i32 5, i32 6, i32 7>
  store <8 x i32> %fg, ptr %buf, align 4
  call void @pv32(ptr %buf)
  ; ptrtoaddr: ptrtoint's value
  %pa = ptrtoaddr ptr @bytes to i64
  %pi = ptrtoint ptr @bytes to i64
  %pe = icmp eq i64 %pa, %pi
  %pe1 = zext i1 %pe to i32
  %q = getelementptr i8, ptr @bytes, i64 5
  %qa = ptrtoaddr ptr %q to i64
  %qd = sub i64 %qa, %pa
  %qd1 = trunc i64 %qd to i32
  call i32 (ptr, ...) @printf(ptr @fp, ptr @npa, i32 %pe1, i32 %qd1)
  ; a vector getelementptr: a scalar base and a constant vector index (Lua's varinfo), then a vector base and a scalar index
  %vg = getelementptr i8, ptr @bytes, <4 x i64> <i64 0, i64 16, i64 32, i64 48>
  %vg2 = getelementptr i8, <4 x ptr> %vg, i64 3
  %p0 = extractelement <4 x ptr> %vg, i32 1
  %p1 = extractelement <4 x ptr> %vg2, i32 2
  %p2 = extractelement <4 x ptr> %vg2, i32 3
  %c0 = load i8, ptr %p0
  %c1 = load i8, ptr %p1
  %c2 = load i8, ptr %p2
  %c01 = zext i8 %c0 to i32
  %c11 = zext i8 %c1 to i32
  %c21 = zext i8 %c2 to i32
  %cs = shl i32 %c11, 8
  %ct = or i32 %cs, %c21
  call i32 (ptr, ...) @printf(ptr @fp, ptr @ngp, i32 %c01, i32 %ct)
  %vi = insertelement <2 x i32> zeroinitializer, i32 7, i32 1
  %vg3 = getelementptr i32, ptr @bytes, <2 x i32> %vi
  %p3 = extractelement <2 x ptr> %vg3, i32 1
  %c3 = load i8, ptr %p3
  %c31 = zext i8 %c3 to i32
  call i32 (ptr, ...) @printf(ptr @fp, ptr @ngp, i32 %c31, i32 0)
  ; the math functions by musl's
  %m1 = call double @llvm.acos.f64(double 0.5)
  %m2 = call double @llvm.asin.f64(double -0.25)
  %m3 = call double @llvm.atan.f64(double 3.0)
  %m4 = call double @llvm.atan2.f64(double -1.0, double -2.0)
  %m5 = call double @llvm.sinh.f64(double 0.75)
  %m6 = call double @llvm.cosh.f64(double -2.0)
  %m7 = call double @llvm.tanh.f64(double 0.125)
  %mf1 = call float @llvm.acos.f32(float -0.5)
  %mf2 = call float @llvm.atan2.f32(float 1.0, float 3.0)
  %b1 = bitcast double %m1 to i64
  %b2 = bitcast double %m2 to i64
  %b3 = bitcast double %m3 to i64
  %b4 = bitcast double %m4 to i64
  %b5 = bitcast double %m5 to i64
  %b6 = bitcast double %m6 to i64
  %b7 = bitcast double %m7 to i64
  %bf1 = bitcast float %mf1 to i32
  %bf2 = bitcast float %mf2 to i32
  %bf1x = zext i32 %bf1 to i64
  %bf2x = zext i32 %bf2 to i64
  call i32 (ptr, ...) @printf(ptr @fd, ptr @nm, i64 %b1)
  call i32 (ptr, ...) @printf(ptr @fd, ptr @nm, i64 %b2)
  call i32 (ptr, ...) @printf(ptr @fd, ptr @nm, i64 %b3)
  call i32 (ptr, ...) @printf(ptr @fd, ptr @nm, i64 %b4)
  call i32 (ptr, ...) @printf(ptr @fd, ptr @nm, i64 %b5)
  call i32 (ptr, ...) @printf(ptr @fd, ptr @nm, i64 %b6)
  call i32 (ptr, ...) @printf(ptr @fd, ptr @nm, i64 %b7)
  call i32 (ptr, ...) @printf(ptr @fd, ptr @nm, i64 %bf1x)
  call i32 (ptr, ...) @printf(ptr @fd, ptr @nm, i64 %bf2x)
  ret i32 0
}
