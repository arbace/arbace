; a vector getelementptr (Lua's ldebug at amd64-O2): a scalar base and a vector index, then a vector base and a scalar index
@buf = global [64 x i8] zeroinitializer
@fmt = private constant [5 x i8] c"%ld\0A\00"
declare i32 @printf(ptr, ...)
define i32 @main() {
  %v = getelementptr i8, ptr @buf, <4 x i64> <i64 0, i64 16, i64 32, i64 48>
  %w = getelementptr inbounds nuw i8, <4 x ptr> %v, i64 8
  %end = getelementptr i8, ptr @buf, i64 30
  %e1 = insertelement <4 x ptr> poison, ptr %end, i64 0
  %es = shufflevector <4 x ptr> %e1, <4 x ptr> poison, <4 x i32> zeroinitializer
  %c = icmp uge <4 x ptr> %w, %es
  %b = bitcast <4 x i1> %c to i4
  %bz = zext i4 %b to i64
  %r = call i32 (ptr, ...) @printf(ptr @fmt, i64 %bz)
  %w3 = extractelement <4 x ptr> %w, i64 3
  %d = ptrtoint ptr %w3 to i64
  %base = ptrtoint ptr @buf to i64
  %o = sub i64 %d, %base
  %r2 = call i32 (ptr, ...) @printf(ptr @fmt, i64 %o)
  ret i32 0
}
