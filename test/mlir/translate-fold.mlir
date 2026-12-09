// The constant folding of arbace.mlir.llvm's translation (queue 633, Q2): GEPs of constants (SymbolicallyEvaluateGEP) and
// integer operators of constant expressions (ConstantExpr::get, SymbolicallyEvaluateBinop); test/mlir/translate-fold.ll is the
// same function in LLVM IR, its instructions folded by the host's opt as the oracle (see its header).
llvm.mlir.global external @g(0 : i32) : i32
llvm.mlir.global external @arr() : !llvm.array<10 x i32>
llvm.mlir.global external @s() : !llvm.struct<(i8, i32)>
llvm.mlir.global extern_weak @w() : i32
llvm.func @f()
llvm.func @t(%out: !llvm.ptr) {
  %g = llvm.mlir.addressof @g : !llvm.ptr
  %arr = llvm.mlir.addressof @arr : !llvm.ptr
  %s = llvm.mlir.addressof @s : !llvm.ptr
  %w = llvm.mlir.addressof @w : !llvm.ptr
  %f = llvm.mlir.addressof @f : !llvm.ptr
  %null = llvm.mlir.zero : !llvm.ptr
  %c2 = llvm.mlir.constant(2 : i32) : i32
  %c1 = llvm.mlir.constant(1 : i64) : i64
  %m1 = llvm.mlir.constant(-1 : i32) : i32
  %c0 = llvm.mlir.constant(0 : i64) : i64
  %p1 = llvm.getelementptr %g[%c2] : (!llvm.ptr, i32) -> !llvm.ptr, i32
  llvm.store %p1, %out : !llvm.ptr, !llvm.ptr
  %p2 = llvm.getelementptr %g[%c1] : (!llvm.ptr, i64) -> !llvm.ptr, i32
  llvm.store %p2, %out : !llvm.ptr, !llvm.ptr
  %p3 = llvm.getelementptr %arr[0, 3] : (!llvm.ptr) -> !llvm.ptr, !llvm.array<10 x i32>
  llvm.store %p3, %out : !llvm.ptr, !llvm.ptr
  %p4 = llvm.getelementptr %s[0, 1] : (!llvm.ptr) -> !llvm.ptr, !llvm.struct<(i8, i32)>
  llvm.store %p4, %out : !llvm.ptr, !llvm.ptr
  %p5 = llvm.getelementptr %null[5] : (!llvm.ptr) -> !llvm.ptr, i8
  llvm.store %p5, %out : !llvm.ptr, !llvm.ptr
  %p6 = llvm.getelementptr %g[%m1] : (!llvm.ptr, i32) -> !llvm.ptr, i32
  llvm.store %p6, %out : !llvm.ptr, !llvm.ptr
  %p7 = llvm.getelementptr inbounds %arr[1] : (!llvm.ptr) -> !llvm.ptr, i32
  llvm.store %p7, %out : !llvm.ptr, !llvm.ptr
  %q8 = llvm.getelementptr %arr[2] : (!llvm.ptr) -> !llvm.ptr, i32
  %p8 = llvm.getelementptr %q8[3] : (!llvm.ptr) -> !llvm.ptr, i8
  llvm.store %p8, %out : !llvm.ptr, !llvm.ptr
  %p9 = llvm.getelementptr %f[1] : (!llvm.ptr) -> !llvm.ptr, i8
  llvm.store %p9, %out : !llvm.ptr, !llvm.ptr
  %p10 = llvm.getelementptr nusw %arr[2] : (!llvm.ptr) -> !llvm.ptr, i32
  llvm.store %p10, %out : !llvm.ptr, !llvm.ptr
  %p11 = llvm.getelementptr %w[1] : (!llvm.ptr) -> !llvm.ptr, i8
  llvm.store %p11, %out : !llvm.ptr, !llvm.ptr
  %p12 = llvm.getelementptr %arr[%c0, %c0] : (!llvm.ptr, i64, i64) -> !llvm.ptr, !llvm.array<10 x i32>
  llvm.store %p12, %out : !llvm.ptr, !llvm.ptr
  %p13 = llvm.getelementptr inbounds %arr[0, 12] : (!llvm.ptr) -> !llvm.ptr, !llvm.array<10 x i32>
  llvm.store %p13, %out : !llvm.ptr, !llvm.ptr
  %p14 = llvm.getelementptr %s[1] : (!llvm.ptr) -> !llvm.ptr, !llvm.struct<(i8, i32)>
  llvm.store %p14, %out : !llvm.ptr, !llvm.ptr
  %i15 = llvm.ptrtoint %arr : !llvm.ptr to i64
  %i16 = llvm.ptrtoint %p3 : !llvm.ptr to i64
  %d17 = llvm.sub %i16, %i15 : i64
  llvm.store %d17, %out : i64, !llvm.ptr
  %a18 = llvm.add %c1, %i15 : i64
  llvm.store %a18, %out : i64, !llvm.ptr
  %x19 = llvm.xor %i15, %c0 : i64
  llvm.store %x19, %out : i64, !llvm.ptr
  %m20 = llvm.mul %i15, %c1 : i64
  llvm.store %m20, %out : i64, !llvm.ptr
  %o21 = llvm.or %i15, %c1 : i64
  llvm.store %o21, %out : i64, !llvm.ptr
  %s22 = llvm.add %i15, %c1 overflow<nsw> : i64
  llvm.store %s22, %out : i64, !llvm.ptr
  llvm.return
}
