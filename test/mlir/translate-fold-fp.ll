; The folding of floating-point constants in arbace.mlir.llvm's translation (mlir-ops-1225; doc/mlir/TRANSLATE.md, "Folding"):
; test/mlir/translate-fold-fp.mlir's function in LLVM IR, its instructions not folded, by hand (the oracle is the host's opt,
; LLVM 23):
;   opt -passes=instsimplify -S test/mlir/translate-fold-fp.ll | grep "store\|^  %"
; equals bin/repr-mlir translate test/mlir/translate-fold-fp.mlir | grep "store\|^  %" (instsimplify's ConstantFoldInstruction
; reaches ConstantFoldBinaryInstruction, ConstantFoldUnaryInstruction, ConstantFoldCompareInstruction and
; ConstantFoldCastInstruction as IRBuilder's folder does)
define void @t(ptr %0) {
  %2 = fadd float 1.500000e+00, 2.250000e+00
  store float %2, ptr %0
  %3 = fsub double 1.000000e+00, 0x3FB999999999999A
  store double %3, ptr %0
  %4 = fmul half 0xH4200, 0xH3800
  store half %4, ptr %0
  %5 = fdiv bfloat 0xR3F80, 0xR4040
  store bfloat %5, ptr %0
  %6 = frem double 7.500000e+00, 2.000000e+00
  store double %6, ptr %0
  %7 = frem float -7.500000e+00, 2.000000e+00
  store float %7, ptr %0
  %8 = fadd x86_fp80 0xK3FFF8000000000000000, 0xK3FC08000000000000000
  store x86_fp80 %8, ptr %0
  %9 = fmul fp128 0xL00000000000000004000800000000000, 0xL00000000000000004000800000000000
  store fp128 %9, ptr %0
  %10 = fdiv float 1.000000e+00, 0.000000e+00
  store float %10, ptr %0
  %11 = fadd float -0.000000e+00, -0.000000e+00
  store float %11, ptr %0
  %12 = fsub float 0.000000e+00, 0.000000e+00
  store float %12, ptr %0
  %13 = fneg float 2.500000e+00
  store float %13, ptr %0
  %14 = fcmp olt float 1.000000e+00, 2.000000e+00
  store i1 %14, ptr %0
  %15 = fcmp uno float 1.000000e+00, 2.000000e+00
  store i1 %15, ptr %0
  %16 = fcmp ogt float %10, 2.000000e+00
  store i1 %16, ptr %0
  %17 = fcmp une float -0.000000e+00, 0.000000e+00
  store i1 %17, ptr %0
  %18 = fptosi float -2.750000e+00 to i32
  store i32 %18, ptr %0
  %19 = fptoui double 3.000000e+09 to i32
  store i32 %19, ptr %0
  %20 = fptosi float 3.000000e+09 to i32
  store i32 %20, ptr %0
  %21 = sitofp i32 -7 to float
  store float %21, ptr %0
  %22 = uitofp i8 -1 to float
  store float %22, ptr %0
  %23 = sitofp i64 9007199254740993 to double
  store double %23, ptr %0
  %24 = fpext float 0x3FB99999A0000000 to double
  store double %24, ptr %0
  %25 = fptrunc double 0x3FB999999999999A to float
  store float %25, ptr %0
  %26 = bitcast i32 1078530011 to float
  store float %26, ptr %0
  %27 = bitcast float 1.000000e+00 to i32
  store i32 %27, ptr %0
  %28 = fptrunc x86_fp80 %8 to double
  store double %28, ptr %0
  ret void
}
