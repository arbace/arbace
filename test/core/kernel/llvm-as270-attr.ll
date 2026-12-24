; An address space named by attributes alone (ad027's note 1 on llvm-direct-cures-1223): a global, a function and a call in
; address space 270, whose pointers clang's own x86-64 layout makes 32 bits wide (`p270:32:32`), no pointer type naming it.
; Each value of such a global or function is used through `ptr addrspace(270)`, which the emission refused already; the attribute
; is read too now, so the module is refused whatever uses it: direct/datalayout (a pointer of 32 bits in address space 270).
; llvm-composed-layout-1224: the composed path's lowering took it (61572c13c9); refused now on both roads, lower's
; space-differs (datalayout).
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"
@g = addrspace(270) global i32 7
@fmt = private constant [4 x i8] c"%d\0A\00"
declare i32 @printf(ptr, ...)
define i32 @f() addrspace(270) {
  ret i32 3
}
define i32 @main() {
  %r = call addrspace(270) i32 @f()
  call i32 (ptr, ...) @printf(ptr @fmt, i32 %r)
  ret i32 0
}
