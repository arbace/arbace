; The constant folding of arbace.mlir.llvm's translation (queue 633, Q2; doc/mlir/TRANSLATE.md, "Folding"): LLVM's own folding of
; test/mlir/translate-fold.mlir's GEPs and integer operators of constants, by hand (the oracle is the host's opt, LLVM 23):
;   opt -passes=instsimplify -S test/mlir/translate-fold.ll | grep "store\|^  %"
; equals bin/repr-mlir translate test/mlir/translate-fold.mlir | grep "store\|^  %" (instsimplify's ConstantFoldInstruction
; reaches SymbolicallyEvaluateGEP and ConstantFoldBinaryOpOperands as IRBuilder's TargetFolder does)
@g = global i32 0
@arr = external global [10 x i32]
@s = external global { i8, i32 }
@w = extern_weak global i32
declare void @f()
define void @t(ptr %0) {
  %2 = getelementptr i32, ptr @g, i32 2
  store ptr %2, ptr %0
  %3 = getelementptr i32, ptr @g, i64 1
  store ptr %3, ptr %0
  %4 = getelementptr [10 x i32], ptr @arr, i32 0, i32 3
  store ptr %4, ptr %0
  %5 = getelementptr { i8, i32 }, ptr @s, i32 0, i32 1
  store ptr %5, ptr %0
  %6 = getelementptr i8, ptr null, i32 5
  store ptr %6, ptr %0
  %7 = getelementptr i32, ptr @g, i32 -1
  store ptr %7, ptr %0
  %8 = getelementptr inbounds i32, ptr @arr, i32 1
  store ptr %8, ptr %0
  %9 = getelementptr i32, ptr @arr, i32 2
  %10 = getelementptr i8, ptr %9, i32 3
  store ptr %10, ptr %0
  %11 = getelementptr i8, ptr @f, i32 1
  store ptr %11, ptr %0
  %12 = getelementptr nusw i32, ptr @arr, i32 2
  store ptr %12, ptr %0
  %13 = getelementptr i8, ptr @w, i32 1
  store ptr %13, ptr %0
  %14 = getelementptr [10 x i32], ptr @arr, i64 0, i64 0
  store ptr %14, ptr %0
  %15 = getelementptr inbounds [10 x i32], ptr @arr, i32 0, i32 12
  store ptr %15, ptr %0
  %16 = getelementptr { i8, i32 }, ptr @s, i32 1
  store ptr %16, ptr %0
  %17 = ptrtoint ptr @arr to i64
  %18 = ptrtoint ptr %4 to i64
  %19 = sub i64 %18, %17
  store i64 %19, ptr %0
  %20 = add i64 1, %17
  store i64 %20, ptr %0
  %21 = xor i64 %17, 0
  store i64 %21, ptr %0
  %22 = mul i64 %17, 1
  store i64 %22, ptr %0
  %23 = or i64 %17, 1
  store i64 %23, ptr %0
  %24 = add nsw i64 %17, 1
  store i64 %24, ptr %0
  ret void
}
