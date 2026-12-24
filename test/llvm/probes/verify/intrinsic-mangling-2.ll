; verdict: valid
; rule: llvm/lib/IR/Verifier.cpp:3308 the intrinsic's mangling is checked here, yet LLVM 23.1.5 takes the module (opt -passes=verify exit 0 on amd64, llvm-verify-1224's pack); how the declaration passes is not traced here
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

declare float @llvm.fabs.f64(float)
define i32 @main() {
  %r = call float @llvm.fabs.f64(float -1.0)
  ret i32 7
}
