; ptrtoaddr (LLVM 22's): the address bits alone; inffast's use: the distance between two pointers of one buffer
@buf = global [16 x i8] zeroinitializer
@fmt = private constant [5 x i8] c"%ld\0A\00"
declare i32 @printf(ptr, ...)
define i32 @main() {
  %a = getelementptr i8, ptr @buf, i64 3
  %b = getelementptr i8, ptr @buf, i64 14
  %x = ptrtoaddr ptr %a to i64
  %y = ptrtoaddr ptr %b to i64
  %d = sub i64 %y, %x
  %v = insertelement <2 x ptr> poison, ptr %a, i64 0
  %v2 = insertelement <2 x ptr> %v, ptr %b, i64 1
  %w = ptrtoaddr <2 x ptr> %v2 to <2 x i64>
  %w0 = extractelement <2 x i64> %w, i64 0
  %w1 = extractelement <2 x i64> %w, i64 1
  %dv = sub i64 %w1, %w0
  %r2 = call i32 (ptr, ...) @printf(ptr @fmt, i64 %dv)
  %r = call i32 (ptr, ...) @printf(ptr @fmt, i64 %d)
  ret i32 0
}
