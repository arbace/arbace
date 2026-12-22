; ci's bit natives in native code (CR12-P57, doc/core/BACKEND-PILOT.md §26): each of __builtin_clz, ctz, popcount and parity
; (32 and 64 bits) and bswap over 2000 values, 0 the first, dense ones of every width and single bits in turn (a dense value
; hides a step left out), each result into a hash (h * 31 + r). musl's own a_ctz_64 and a_clz_64, which no module can name,
; have the bodies of ctzll and clzll. bin/core-kernel llvm-native runs it natively and on CR3's evaluator, its output its
; header's lines (computed apart, by the operations' definitions over Python's integers). Its control: the image emitted with
; --bits-smear.
;   __builtin_clz          04a1cd722e8ae605
;   __builtin_clzl         9bc3735a061e272a
;   __builtin_clzll        9bc3735a061e272a
;   __builtin_ctz          48483c6b87e7a284
;   __builtin_ctzl         aeb8374d619fffb0
;   __builtin_ctzll        aeb8374d619fffb0
;   __builtin_popcount     b46fa9a55eec790a
;   __builtin_popcountl    27e272523b8a95b4
;   __builtin_popcountll   27e272523b8a95b4
;   __builtin_parity       5ddf866cd785efe6
;   __builtin_parityl      1c961140fda75e3a
;   __builtin_parityll     1c961140fda75e3a
;   __builtin_bswap16      99309b86e014a9ea
;   __builtin_bswap32      54f4a7ab106f5fe6
;   __builtin_bswap64      137d9f4c85f08d31
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

declare i32 @printf(ptr, ...)
@f = private constant [14 x i8] c"%-22s %016lx\0A\00"
declare i32 @__builtin_clz(i32)
@s.__builtin_clz = private constant [14 x i8] c"__builtin_clz\00"
declare i32 @__builtin_clzl(i64)
@s.__builtin_clzl = private constant [15 x i8] c"__builtin_clzl\00"
declare i32 @__builtin_clzll(i64)
@s.__builtin_clzll = private constant [16 x i8] c"__builtin_clzll\00"
declare i32 @__builtin_ctz(i32)
@s.__builtin_ctz = private constant [14 x i8] c"__builtin_ctz\00"
declare i32 @__builtin_ctzl(i64)
@s.__builtin_ctzl = private constant [15 x i8] c"__builtin_ctzl\00"
declare i32 @__builtin_ctzll(i64)
@s.__builtin_ctzll = private constant [16 x i8] c"__builtin_ctzll\00"
declare i32 @__builtin_popcount(i32)
@s.__builtin_popcount = private constant [19 x i8] c"__builtin_popcount\00"
declare i32 @__builtin_popcountl(i64)
@s.__builtin_popcountl = private constant [20 x i8] c"__builtin_popcountl\00"
declare i32 @__builtin_popcountll(i64)
@s.__builtin_popcountll = private constant [21 x i8] c"__builtin_popcountll\00"
declare i32 @__builtin_parity(i32)
@s.__builtin_parity = private constant [17 x i8] c"__builtin_parity\00"
declare i32 @__builtin_parityl(i64)
@s.__builtin_parityl = private constant [18 x i8] c"__builtin_parityl\00"
declare i32 @__builtin_parityll(i64)
@s.__builtin_parityll = private constant [19 x i8] c"__builtin_parityll\00"
declare i16 @__builtin_bswap16(i16)
@s.__builtin_bswap16 = private constant [18 x i8] c"__builtin_bswap16\00"
declare i32 @__builtin_bswap32(i32)
@s.__builtin_bswap32 = private constant [18 x i8] c"__builtin_bswap32\00"
declare i64 @__builtin_bswap64(i64)
@s.__builtin_bswap64 = private constant [18 x i8] c"__builtin_bswap64\00"

; the hash of one function's results
define internal void @run.__builtin_clz() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %x = phi i64 [ 0, %entry ], [ %x2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %h2, %loop ]
  %j = lshr i64 %i, 1
  %k = and i64 %j, 63
  %w = lshr i64 %x, %k
  %b = shl i64 1, %k
  %o = trunc i64 %i to i1
  %v = select i1 %o, i64 %b, i64 %w
  %a = trunc i64 %v to i32
  %q = call i32 @__builtin_clz(i32 %a)
  %r = zext i32 %q to i64
  %m = mul i64 %h, 31
  %h2 = add i64 %m, %r
  %y = mul i64 %x, 6364136223846793005
  %x2 = add i64 %y, 1442695040888963407
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 2000
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.__builtin_clz, i64 %h2)
  ret void
}
define internal void @run.__builtin_clzl() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %x = phi i64 [ 0, %entry ], [ %x2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %h2, %loop ]
  %j = lshr i64 %i, 1
  %k = and i64 %j, 63
  %w = lshr i64 %x, %k
  %b = shl i64 1, %k
  %o = trunc i64 %i to i1
  %v = select i1 %o, i64 %b, i64 %w
  %q = call i32 @__builtin_clzl(i64 %v)
  %r = zext i32 %q to i64
  %m = mul i64 %h, 31
  %h2 = add i64 %m, %r
  %y = mul i64 %x, 6364136223846793005
  %x2 = add i64 %y, 1442695040888963407
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 2000
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.__builtin_clzl, i64 %h2)
  ret void
}
define internal void @run.__builtin_clzll() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %x = phi i64 [ 0, %entry ], [ %x2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %h2, %loop ]
  %j = lshr i64 %i, 1
  %k = and i64 %j, 63
  %w = lshr i64 %x, %k
  %b = shl i64 1, %k
  %o = trunc i64 %i to i1
  %v = select i1 %o, i64 %b, i64 %w
  %q = call i32 @__builtin_clzll(i64 %v)
  %r = zext i32 %q to i64
  %m = mul i64 %h, 31
  %h2 = add i64 %m, %r
  %y = mul i64 %x, 6364136223846793005
  %x2 = add i64 %y, 1442695040888963407
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 2000
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.__builtin_clzll, i64 %h2)
  ret void
}
define internal void @run.__builtin_ctz() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %x = phi i64 [ 0, %entry ], [ %x2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %h2, %loop ]
  %j = lshr i64 %i, 1
  %k = and i64 %j, 63
  %w = lshr i64 %x, %k
  %b = shl i64 1, %k
  %o = trunc i64 %i to i1
  %v = select i1 %o, i64 %b, i64 %w
  %a = trunc i64 %v to i32
  %q = call i32 @__builtin_ctz(i32 %a)
  %r = zext i32 %q to i64
  %m = mul i64 %h, 31
  %h2 = add i64 %m, %r
  %y = mul i64 %x, 6364136223846793005
  %x2 = add i64 %y, 1442695040888963407
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 2000
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.__builtin_ctz, i64 %h2)
  ret void
}
define internal void @run.__builtin_ctzl() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %x = phi i64 [ 0, %entry ], [ %x2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %h2, %loop ]
  %j = lshr i64 %i, 1
  %k = and i64 %j, 63
  %w = lshr i64 %x, %k
  %b = shl i64 1, %k
  %o = trunc i64 %i to i1
  %v = select i1 %o, i64 %b, i64 %w
  %q = call i32 @__builtin_ctzl(i64 %v)
  %r = zext i32 %q to i64
  %m = mul i64 %h, 31
  %h2 = add i64 %m, %r
  %y = mul i64 %x, 6364136223846793005
  %x2 = add i64 %y, 1442695040888963407
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 2000
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.__builtin_ctzl, i64 %h2)
  ret void
}
define internal void @run.__builtin_ctzll() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %x = phi i64 [ 0, %entry ], [ %x2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %h2, %loop ]
  %j = lshr i64 %i, 1
  %k = and i64 %j, 63
  %w = lshr i64 %x, %k
  %b = shl i64 1, %k
  %o = trunc i64 %i to i1
  %v = select i1 %o, i64 %b, i64 %w
  %q = call i32 @__builtin_ctzll(i64 %v)
  %r = zext i32 %q to i64
  %m = mul i64 %h, 31
  %h2 = add i64 %m, %r
  %y = mul i64 %x, 6364136223846793005
  %x2 = add i64 %y, 1442695040888963407
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 2000
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.__builtin_ctzll, i64 %h2)
  ret void
}
define internal void @run.__builtin_popcount() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %x = phi i64 [ 0, %entry ], [ %x2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %h2, %loop ]
  %j = lshr i64 %i, 1
  %k = and i64 %j, 63
  %w = lshr i64 %x, %k
  %b = shl i64 1, %k
  %o = trunc i64 %i to i1
  %v = select i1 %o, i64 %b, i64 %w
  %a = trunc i64 %v to i32
  %q = call i32 @__builtin_popcount(i32 %a)
  %r = zext i32 %q to i64
  %m = mul i64 %h, 31
  %h2 = add i64 %m, %r
  %y = mul i64 %x, 6364136223846793005
  %x2 = add i64 %y, 1442695040888963407
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 2000
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.__builtin_popcount, i64 %h2)
  ret void
}
define internal void @run.__builtin_popcountl() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %x = phi i64 [ 0, %entry ], [ %x2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %h2, %loop ]
  %j = lshr i64 %i, 1
  %k = and i64 %j, 63
  %w = lshr i64 %x, %k
  %b = shl i64 1, %k
  %o = trunc i64 %i to i1
  %v = select i1 %o, i64 %b, i64 %w
  %q = call i32 @__builtin_popcountl(i64 %v)
  %r = zext i32 %q to i64
  %m = mul i64 %h, 31
  %h2 = add i64 %m, %r
  %y = mul i64 %x, 6364136223846793005
  %x2 = add i64 %y, 1442695040888963407
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 2000
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.__builtin_popcountl, i64 %h2)
  ret void
}
define internal void @run.__builtin_popcountll() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %x = phi i64 [ 0, %entry ], [ %x2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %h2, %loop ]
  %j = lshr i64 %i, 1
  %k = and i64 %j, 63
  %w = lshr i64 %x, %k
  %b = shl i64 1, %k
  %o = trunc i64 %i to i1
  %v = select i1 %o, i64 %b, i64 %w
  %q = call i32 @__builtin_popcountll(i64 %v)
  %r = zext i32 %q to i64
  %m = mul i64 %h, 31
  %h2 = add i64 %m, %r
  %y = mul i64 %x, 6364136223846793005
  %x2 = add i64 %y, 1442695040888963407
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 2000
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.__builtin_popcountll, i64 %h2)
  ret void
}
define internal void @run.__builtin_parity() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %x = phi i64 [ 0, %entry ], [ %x2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %h2, %loop ]
  %j = lshr i64 %i, 1
  %k = and i64 %j, 63
  %w = lshr i64 %x, %k
  %b = shl i64 1, %k
  %o = trunc i64 %i to i1
  %v = select i1 %o, i64 %b, i64 %w
  %a = trunc i64 %v to i32
  %q = call i32 @__builtin_parity(i32 %a)
  %r = zext i32 %q to i64
  %m = mul i64 %h, 31
  %h2 = add i64 %m, %r
  %y = mul i64 %x, 6364136223846793005
  %x2 = add i64 %y, 1442695040888963407
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 2000
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.__builtin_parity, i64 %h2)
  ret void
}
define internal void @run.__builtin_parityl() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %x = phi i64 [ 0, %entry ], [ %x2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %h2, %loop ]
  %j = lshr i64 %i, 1
  %k = and i64 %j, 63
  %w = lshr i64 %x, %k
  %b = shl i64 1, %k
  %o = trunc i64 %i to i1
  %v = select i1 %o, i64 %b, i64 %w
  %q = call i32 @__builtin_parityl(i64 %v)
  %r = zext i32 %q to i64
  %m = mul i64 %h, 31
  %h2 = add i64 %m, %r
  %y = mul i64 %x, 6364136223846793005
  %x2 = add i64 %y, 1442695040888963407
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 2000
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.__builtin_parityl, i64 %h2)
  ret void
}
define internal void @run.__builtin_parityll() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %x = phi i64 [ 0, %entry ], [ %x2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %h2, %loop ]
  %j = lshr i64 %i, 1
  %k = and i64 %j, 63
  %w = lshr i64 %x, %k
  %b = shl i64 1, %k
  %o = trunc i64 %i to i1
  %v = select i1 %o, i64 %b, i64 %w
  %q = call i32 @__builtin_parityll(i64 %v)
  %r = zext i32 %q to i64
  %m = mul i64 %h, 31
  %h2 = add i64 %m, %r
  %y = mul i64 %x, 6364136223846793005
  %x2 = add i64 %y, 1442695040888963407
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 2000
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.__builtin_parityll, i64 %h2)
  ret void
}
define internal void @run.__builtin_bswap16() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %x = phi i64 [ 0, %entry ], [ %x2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %h2, %loop ]
  %j = lshr i64 %i, 1
  %k = and i64 %j, 63
  %w = lshr i64 %x, %k
  %b = shl i64 1, %k
  %o = trunc i64 %i to i1
  %v = select i1 %o, i64 %b, i64 %w
  %a = trunc i64 %v to i16
  %q = call i16 @__builtin_bswap16(i16 %a)
  %r = zext i16 %q to i64
  %m = mul i64 %h, 31
  %h2 = add i64 %m, %r
  %y = mul i64 %x, 6364136223846793005
  %x2 = add i64 %y, 1442695040888963407
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 2000
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.__builtin_bswap16, i64 %h2)
  ret void
}
define internal void @run.__builtin_bswap32() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %x = phi i64 [ 0, %entry ], [ %x2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %h2, %loop ]
  %j = lshr i64 %i, 1
  %k = and i64 %j, 63
  %w = lshr i64 %x, %k
  %b = shl i64 1, %k
  %o = trunc i64 %i to i1
  %v = select i1 %o, i64 %b, i64 %w
  %a = trunc i64 %v to i32
  %q = call i32 @__builtin_bswap32(i32 %a)
  %r = zext i32 %q to i64
  %m = mul i64 %h, 31
  %h2 = add i64 %m, %r
  %y = mul i64 %x, 6364136223846793005
  %x2 = add i64 %y, 1442695040888963407
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 2000
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.__builtin_bswap32, i64 %h2)
  ret void
}
define internal void @run.__builtin_bswap64() {
entry:
  br label %loop
loop:
  %i = phi i64 [ 0, %entry ], [ %i2, %loop ]
  %x = phi i64 [ 0, %entry ], [ %x2, %loop ]
  %h = phi i64 [ 0, %entry ], [ %h2, %loop ]
  %j = lshr i64 %i, 1
  %k = and i64 %j, 63
  %w = lshr i64 %x, %k
  %b = shl i64 1, %k
  %o = trunc i64 %i to i1
  %v = select i1 %o, i64 %b, i64 %w
  %r = call i64 @__builtin_bswap64(i64 %v)
  %m = mul i64 %h, 31
  %h2 = add i64 %m, %r
  %y = mul i64 %x, 6364136223846793005
  %x2 = add i64 %y, 1442695040888963407
  %i2 = add i64 %i, 1
  %c = icmp ult i64 %i2, 2000
  br i1 %c, label %loop, label %done
done:
  %u = call i32 (ptr, ...) @printf(ptr @f, ptr @s.__builtin_bswap64, i64 %h2)
  ret void
}
define i32 @main() {
  call void @run.__builtin_clz()
  call void @run.__builtin_clzl()
  call void @run.__builtin_clzll()
  call void @run.__builtin_ctz()
  call void @run.__builtin_ctzl()
  call void @run.__builtin_ctzll()
  call void @run.__builtin_popcount()
  call void @run.__builtin_popcountl()
  call void @run.__builtin_popcountll()
  call void @run.__builtin_parity()
  call void @run.__builtin_parityl()
  call void @run.__builtin_parityll()
  call void @run.__builtin_bswap16()
  call void @run.__builtin_bswap32()
  call void @run.__builtin_bswap64()
  ret i32 0
}
