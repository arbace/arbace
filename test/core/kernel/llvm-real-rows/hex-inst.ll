; hex integer literals as instruction operands
@fmt = private constant [11 x i8] c"%llx %llx\0A\00"
@x = global i64 1
declare i32 @printf(ptr, ...)
define i32 @main() {
  %x = load volatile i64, ptr @x
  %x8 = trunc i64 %x to i8
  %a = add i8 %x8, s0x7F
  %a6 = zext i8 %a to i64
  %b = xor i64 %x, s0xFFFF0
  call i32 (ptr, ...) @printf(ptr @fmt, i64 %a6, i64 %b)
  %x128 = zext i64 %x to i128
  %c = add i128 %x128, u0x10000000000000000
  %clo = trunc i128 %c to i64
  %chi0 = lshr i128 %c, 64
  %chi = trunc i128 %chi0 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, i64 %chi, i64 %clo)
  %x1 = trunc i64 %x to i1
  %d = xor i1 %x1, s0x1
  %d6 = zext i1 %d to i64
  %x129 = zext i64 %x to i129
  %e = add i129 %x129, s0x10000000000000000000000000000000F
  %e1 = lshr i129 %e, 128
  %e6 = trunc i129 %e1 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, i64 %d6, i64 %e6)
  ret i32 0
}
