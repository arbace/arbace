; arm64-random-1224: the stub runtime's one unit (llvm-rt-stub.ll's): stub_one, which the program calls, and stub_bad, which
; the emission refuses (direct/vector: llvm.masked.gather.v2f64.v2p0; llvm.fmuladd.v2f64 until llvm-vec-elementwise-1225, which
; emits it lane by lane), absent, and which the program does not reach.
target datalayout = "e-m:e-p270:32:32-p271:32:32-p272:64:64-i64:64-i128:128-f80:128-n8:16:32:64-S128"
target triple = "x86_64-unknown-linux-gnu"

declare <2 x double> @llvm.masked.gather.v2f64.v2p0(<2 x ptr>, <2 x i1>, <2 x double>)

define i32 @_Z8stub_onev() {
  ret i32 7
}

define <2 x double> @_Z8stub_badDv2_d(<2 x double> %a) {
  %r = call <2 x double> @llvm.masked.gather.v2f64.v2p0(<2 x ptr> zeroinitializer, <2 x i1> zeroinitializer, <2 x double> %a)
  ret <2 x double> %r
}
