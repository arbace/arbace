; arm64-random-1224 (doc/core/BACKEND-PILOT.md §34): a program linked with a runtime of one unit of our own,
; llvm-rt-stub-lib.ll (bin/lib/core/llvm-native-controls' stub, as `cxx`: its names Itanium's), one of whose functions the
; emission does not take (absent): the link asks the absent functions the program does not reach by their C names
; (arbace.kernel.llvm.native's runtime-link), the road every program linked with Rust's runtime takes and the sample took
; none of. The program returns the runtime's 7.
;=  7
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

declare i32 @_Z8stub_onev()

define i32 @main() {
  %r = call i32 @_Z8stub_onev()
  ret i32 %r
}
