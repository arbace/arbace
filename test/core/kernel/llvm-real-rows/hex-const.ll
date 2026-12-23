; hex integer literals in global initializers (LLLexer's u0x and s0x): s0x by its digits' active bits, wider digits truncated
@a = global i8 s0x7F
@b = global i8 u0x1FF
@c = global i8 s0x80
@d = global i1 u0x2
@e = global i64 s0x8000000000000000
@f = global i64 u0x1FFFFFFFFFFFFFFFF
@g = global i128 s0xF
@h = global i129 s0x10000000000000000000000000000000F
@fmt = private constant [11 x i8] c"%llx %llx\0A\00"
declare i32 @printf(ptr, ...)
define i32 @main() {
  %a = load i8, ptr @a
  %a6 = zext i8 %a to i64
  %b = load i8, ptr @b
  %b6 = zext i8 %b to i64
  call i32 (ptr, ...) @printf(ptr @fmt, i64 %a6, i64 %b6)
  %c = load i8, ptr @c
  %c6 = zext i8 %c to i64
  %d = load i1, ptr @d
  %d6 = zext i1 %d to i64
  call i32 (ptr, ...) @printf(ptr @fmt, i64 %c6, i64 %d6)
  %e = load i64, ptr @e
  %f = load i64, ptr @f
  call i32 (ptr, ...) @printf(ptr @fmt, i64 %e, i64 %f)
  %g = load i128, ptr @g
  %glo = trunc i128 %g to i64
  %ghi0 = lshr i128 %g, 64
  %ghi = trunc i128 %ghi0 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, i64 %ghi, i64 %glo)
  %h = load i129, ptr @h
  %hlo = trunc i129 %h to i64
  %hhi0 = lshr i129 %h, 64
  %hhi = trunc i129 %hhi0 to i64
  %htop0 = lshr i129 %h, 128
  %htop = trunc i129 %htop0 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, i64 %hhi, i64 %hlo)
  call i32 (ptr, ...) @printf(ptr @fmt, i64 %htop, i64 0)
  ret i32 0
}
