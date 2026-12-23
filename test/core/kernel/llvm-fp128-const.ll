; A constant bitcast of an i128 to an fp128 in an initializer (fault-classes-1223): the direct emission wrote the low 8 of its 16
; bytes; it must be refused, direct/const (bin/core-kernel llvm-direct).
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

@q = global fp128 bitcast (i128 85067995581805348452029386609777442817 to fp128), align 16

define i32 @main() {
  ret i32 0
}
