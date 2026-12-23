; llvmi: refused (atomic): lower: atomicrmw fadd of a vector
; llvm-diff's refusals (bin/lib/core/llvm-diff, doc/core/SPEC.md §56): LLVM 23 allows atomicrmw's fadd, fsub, fmax and fmin on a
; vector of floats; the lowering has no such atomic, so it refuses it by name (before: an addition of two structs).
@fmt = private constant [6 x i8] c"%llx\0A\00"
declare i32 @printf(ptr, ...)
define i32 @main() {
  %p = alloca <2 x float>, align 8
  store <2 x float> <float 1.0, float 2.0>, ptr %p, align 8
  %o = atomicrmw fadd ptr %p, <2 x float> <float 0.5, float 0.25> seq_cst, align 8
  %e = extractelement <2 x float> %o, i64 1
  %b = bitcast float %e to i32
  %z = zext i32 %b to i64
  call i32 (ptr, ...) @printf(ptr @fmt, i64 %z)
  ret i32 0
}
