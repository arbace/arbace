; a call no register reconciles: the module passes a double where shape-no.c takes a struct of two longs
target triple = "x86_64-unknown-linux-musl"
declare i64 @takes(double)
define i32 @main() {
  %r = call i64 @takes(double 1.0)
  %t = trunc i64 %r to i32
  ret i32 %t
}
