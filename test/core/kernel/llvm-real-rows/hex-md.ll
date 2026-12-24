; hex integer literals in metadata, attached to an instruction and named
@fmt = private constant [6 x i8] c"%llx\0A\00"
declare i32 @printf(ptr, ...)
define i32 @main() {
  %r = call i32 (ptr, ...) @printf(ptr @fmt, i64 s0x7F), !m !0
  ret i32 0
}
!named = !{!0}
!0 = !{i8 s0x7F, i64 u0x1FFFFFFFFFFFFFFFF, i129 s0x10000000000000000000000000000000F}
