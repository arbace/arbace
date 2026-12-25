// The folding of floating-point constants in arbace.mlir.llvm's translation (mlir-ops-1225; doc/mlir/TRANSLATE.md, "Folding"):
// ConstantFoldBinaryInstruction's fadd, fsub, fmul, fdiv and frem, fneg, fcmp and the casts of constants, over half, bfloat,
// float, double, x86_fp80 and fp128, exact (arbace.kernel.asm.float). test/mlir/translate-fold-fp.ll is the same function in
// LLVM IR with its instructions not folded, the oracle LLVM's own folding of it (see its header). Refused before: "folding fadd".
llvm.func @t(%out: !llvm.ptr) {
  %f1 = llvm.mlir.constant(1.5 : f32) : f32
  %f2 = llvm.mlir.constant(2.25 : f32) : f32
  %a1 = llvm.fadd %f1, %f2 : f32
  llvm.store %a1, %out : f32, !llvm.ptr
  %d1 = llvm.mlir.constant(1.0 : f64) : f64
  %d01 = llvm.mlir.constant(0.1 : f64) : f64
  %a2 = llvm.fsub %d1, %d01 : f64
  llvm.store %a2, %out : f64, !llvm.ptr
  %h3 = llvm.mlir.constant(3.0 : f16) : f16
  %h05 = llvm.mlir.constant(0.5 : f16) : f16
  %a3 = llvm.fmul %h3, %h05 : f16
  llvm.store %a3, %out : f16, !llvm.ptr
  %b1 = llvm.mlir.constant(1.0 : bf16) : bf16
  %b3 = llvm.mlir.constant(3.0 : bf16) : bf16
  %a4 = llvm.fdiv %b1, %b3 : bf16
  llvm.store %a4, %out : bf16, !llvm.ptr
  %d75 = llvm.mlir.constant(7.5 : f64) : f64
  %d2 = llvm.mlir.constant(2.0 : f64) : f64
  %a5 = llvm.frem %d75, %d2 : f64
  llvm.store %a5, %out : f64, !llvm.ptr
  %fm75 = llvm.mlir.constant(-7.5 : f32) : f32
  %f20 = llvm.mlir.constant(2.0 : f32) : f32
  %a6 = llvm.frem %fm75, %f20 : f32
  llvm.store %a6, %out : f32, !llvm.ptr
  %x1 = llvm.mlir.constant(1.0 : f80) : f80
  %xt = llvm.mlir.constant(1.08420217248550443400745280086994171142578125e-19 : f80) : f80
  %a7 = llvm.fadd %x1, %xt : f80
  llvm.store %a7, %out : f80, !llvm.ptr
  %q3 = llvm.mlir.constant(3.0 : f128) : f128
  %a8 = llvm.fmul %q3, %q3 : f128
  llvm.store %a8, %out : f128, !llvm.ptr
  %f0 = llvm.mlir.constant(0.0 : f32) : f32
  %f10 = llvm.mlir.constant(1.0 : f32) : f32
  %a9 = llvm.fdiv %f10, %f0 : f32
  llvm.store %a9, %out : f32, !llvm.ptr
  %fm0 = llvm.mlir.constant(-0.0 : f32) : f32
  %a10 = llvm.fadd %fm0, %fm0 : f32
  llvm.store %a10, %out : f32, !llvm.ptr
  %a11 = llvm.fsub %f0, %f0 : f32
  llvm.store %a11, %out : f32, !llvm.ptr
  %f25 = llvm.mlir.constant(2.5 : f32) : f32
  %a12 = llvm.fneg %f25 : f32
  llvm.store %a12, %out : f32, !llvm.ptr
  %c13 = llvm.fcmp "olt" %f10, %f20 : f32
  llvm.store %c13, %out : i1, !llvm.ptr
  %c14 = llvm.fcmp "uno" %f10, %f20 : f32
  llvm.store %c14, %out : i1, !llvm.ptr
  %c15 = llvm.fcmp "ogt" %a9, %f20 : f32
  llvm.store %c15, %out : i1, !llvm.ptr
  %c16 = llvm.fcmp "une" %fm0, %f0 : f32
  llvm.store %c16, %out : i1, !llvm.ptr
  %fm275 = llvm.mlir.constant(-2.75 : f32) : f32
  %i17 = llvm.fptosi %fm275 : f32 to i32
  llvm.store %i17, %out : i32, !llvm.ptr
  %d3e9 = llvm.mlir.constant(3.0e9 : f64) : f64
  %i18 = llvm.fptoui %d3e9 : f64 to i32
  llvm.store %i18, %out : i32, !llvm.ptr
  %f3e9 = llvm.mlir.constant(3.0e9 : f32) : f32
  %i19 = llvm.fptosi %f3e9 : f32 to i32
  llvm.store %i19, %out : i32, !llvm.ptr
  %m7 = llvm.mlir.constant(-7 : i32) : i32
  %f20s = llvm.sitofp %m7 : i32 to f32
  llvm.store %f20s, %out : f32, !llvm.ptr
  %m1 = llvm.mlir.constant(-1 : i8) : i8
  %f21 = llvm.uitofp %m1 : i8 to f32
  llvm.store %f21, %out : f32, !llvm.ptr
  %big = llvm.mlir.constant(9007199254740993 : i64) : i64
  %d22 = llvm.sitofp %big : i64 to f64
  llvm.store %d22, %out : f64, !llvm.ptr
  %f01 = llvm.mlir.constant(0.1 : f32) : f32
  %d23 = llvm.fpext %f01 : f32 to f64
  llvm.store %d23, %out : f64, !llvm.ptr
  %f24 = llvm.fptrunc %d01 : f64 to f32
  llvm.store %f24, %out : f32, !llvm.ptr
  %pi = llvm.mlir.constant(1078530011 : i32) : i32
  %f25b = llvm.bitcast %pi : i32 to f32
  llvm.store %f25b, %out : f32, !llvm.ptr
  %i26 = llvm.bitcast %f10 : f32 to i32
  llvm.store %i26, %out : i32, !llvm.ptr
  %d27 = llvm.fptrunc %a7 : f80 to f64
  llvm.store %d27, %out : f64, !llvm.ptr
  llvm.return
}
