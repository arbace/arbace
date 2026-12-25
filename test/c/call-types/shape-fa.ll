; a unit that takes the address of a C function with a struct in registers: the call through the pointer names no function
target triple = "x86_64-unknown-linux-musl"
@table = global ptr @c_f3
declare { <2 x float>, float } @c_f3(<2 x float>, float, i32)
define i32 @x_run() {
  %f = load ptr, ptr @table
  %r = call { <2 x float>, float } %f(<2 x float> <float 1.0, float 2.0>, float 3.0, i32 4)
  %z = extractvalue { <2 x float>, float } %r, 1
  %i = fptosi float %z to i32
  ret i32 %i
}
