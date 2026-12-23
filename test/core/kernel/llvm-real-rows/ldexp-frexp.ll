; llvm.ldexp's scalar (its name carries the exponent's type) and llvm.frexp, of 3.0
@fmt = private constant [6 x i8] c"%llx\0A\00"
@x = global double 3.0
declare i32 @printf(ptr, ...)
declare { double, i32 } @llvm.frexp.f64.i32(double)
declare double @llvm.ldexp.f64.i32(double, i32)
define i32 @main() {
  %x = load volatile double, ptr @x
  %f = call { double, i32 } @llvm.frexp.f64.i32(double %x)
  %f0 = extractvalue { double, i32 } %f, 0
  %f0b = bitcast double %f0 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, i64 %f0b)
  %f1 = extractvalue { double, i32 } %f, 1
  %f1b = zext i32 %f1 to i64
  call i32 (ptr, ...) @printf(ptr @fmt, i64 %f1b)
  %l = call double @llvm.ldexp.f64.i32(double %x, i32 5)
  %lb = bitcast double %l to i64
  call i32 (ptr, ...) @printf(ptr @fmt, i64 %lb)
  ret i32 0
}
