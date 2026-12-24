# libm.awk: test/core/kernel/llvm-real-rows/libm.ll (awk -f libm.awk > libm.ll): LLVM's libm intrinsics (acos asin atan sinh cosh tanh exp10
# sin cos tan exp log, f64 and f32, and atan2) over corners, 150 bit patterns drawn by srand(1223) and k/997, each result's bits printed;
# libm.out is lli 23.1.5's run of it on amd64 (musl 1.2.6), compared bit for bit on every host: ci's default NaN is x86-64's
# gen.awk: a module calling LLVM's libm intrinsics on corners, drawn bit patterns and k/997, each result's bits printed
function hex16(   s, i) { s = ""; for (i = 0; i < 16; i++) s = s substr("0123456789ABCDEF", int(rand() * 16) + 1, 1); return s }
function hex8(   s, i) { s = ""; for (i = 0; i < 8; i++) s = s substr("0123456789ABCDEF", int(rand() * 16) + 1, 1); return s }
function h2d(h,   i, v) { v = 0; for (i = 1; i <= length(h); i++) v = v * 16 + index("0123456789ABCDEF", substr(h, i, 1)) - 1; return v }
BEGIN {
  srand(1223)
  split("0000000000000000 8000000000000000 3FF0000000000000 BFF0000000000000 3FF0000000000001 BFF0000000000001 3FEFFFFFFFFFFFFF BFEFFFFFFFFFFFFF 7FF0000000000000 FFF0000000000000 7FF8000000000000 FFF8000000000000 7FF4000000000000 0000000000000001 8000000000000001 7FEFFFFFFFFFFFFF FFEFFFFFFFFFFFFF 3FE0000000000000 BFE0000000000000 4004000000000000 C004000000000000 4086232BDD7ABCD2 C086232BDD7ABCD2 4074000000000000 C074000000000000 3E50000000000000", c64, " ")
  split("00000000 80000000 3F800000 BF800000 3F800001 BF800001 3F7FFFFF BF7FFFFF 7F800000 FF800000 7FC00000 FFC00000 7FA00000 00000001 80000001 7F7FFFFF FF7FFFFF 3F000000 BF000000 40200000 C0200000 42B17218 C2B17218 42200000 C2200000", c32, " ")
  n64 = 0; for (i in c64) n64++; n32 = 0; for (i in c32) n32++
  for (i = 1; i <= n64; i++) b64[i] = c64[i]; for (i = 1; i <= 150; i++) b64[n64 + i] = hex16(); N64 = n64 + 150
  for (i = 1; i <= n32; i++) b32[i] = c32[i]; for (i = 1; i <= 150; i++) b32[n32 + i] = hex8(); N32 = n32 + 150
  # atan2's pairs: every pair of the corners of the signs
  split("0000000000000000 8000000000000000 3FF0000000000000 BFF0000000000000 7FF0000000000000 FFF0000000000000 7FF8000000000000 4004000000000000 C004000000000000", s64, " ")
  split("00000000 80000000 3F800000 BF800000 7F800000 FF800000 7FC00000 40200000 C0200000", s32, " ")
  print "@fmt = private constant [12 x i8] c\"%s %d %llx\\0A\\00\""
  printf "@b64 = global [%d x i64] [", N64; for (i = 1; i <= N64; i++) printf "%si64 u0x%s", (i > 1 ? ", " : ""), b64[i]; print "]"
  printf "@b32 = global [%d x i32] [", N32; for (i = 1; i <= N32; i++) printf "%si32 u0x%s", (i > 1 ? ", " : ""), b32[i]; print "]"
  # i64 values past 2^53 lose bits in awk: written as the two halves instead
  print "declare i32 @printf(ptr, ...)"
  nu = split("acos asin atan sinh cosh tanh exp10 sin cos tan exp log", un, " ")
  for (j = 1; j <= nu; j++) { f = un[j]; printf "@n_%s = private constant [%d x i8] c\"%s\\00\"\n", f, length(f) + 1, f
    printf "declare double @llvm.%s.f64(double)\ndeclare float @llvm.%s.f32(float)\n", f, f }
  print "@n_atan2 = private constant [6 x i8] c\"atan2\\00\"\ndeclare double @llvm.atan2.f64(double, double)\ndeclare float @llvm.atan2.f32(float, float)"
  print "define i32 @main() {\nentry:\n  br label %u0"
  for (j = 1; j <= nu; j++) { f = un[j]
    # f64 over the bits
    printf "u%d:\n  br label %%l64_%s\nl64_%s:\n  %%i64_%s = phi i64 [0, %%u%d], [%%n64_%s, %%l64_%s]\n", j - 1, f, f, f, j - 1, f, f
    printf "  %%p64_%s = getelementptr [%d x i64], ptr @b64, i64 0, i64 %%i64_%s\n  %%v64_%s = load i64, ptr %%p64_%s\n  %%x64_%s = bitcast i64 %%v64_%s to double\n", f, N64, f, f, f, f, f
    printf "  %%y64_%s = call double @llvm.%s.f64(double %%x64_%s)\n  %%r64_%s = bitcast double %%y64_%s to i64\n  %%k64_%s = trunc i64 %%i64_%s to i32\n", f, f, f, f, f, f, f
    printf "  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_%s, i32 %%k64_%s, i64 %%r64_%s)\n  %%n64_%s = add i64 %%i64_%s, 1\n  %%d64_%s = icmp eq i64 %%n64_%s, %d\n  br i1 %%d64_%s, label %%m32_%s, label %%l64_%s\n", f, f, f, f, f, f, f, N64, f, f, f
    # f32 over the bits
    printf "m32_%s:\n  br label %%l32_%s\nl32_%s:\n  %%i32_%s = phi i64 [0, %%m32_%s], [%%n32_%s, %%l32_%s]\n", f, f, f, f, f, f, f
    printf "  %%p32_%s = getelementptr [%d x i32], ptr @b32, i64 0, i64 %%i32_%s\n  %%v32_%s = load i32, ptr %%p32_%s\n  %%x32_%s = bitcast i32 %%v32_%s to float\n", f, N32, f, f, f, f, f
    printf "  %%y32_%s = call float @llvm.%s.f32(float %%x32_%s)\n  %%r32_%s = bitcast float %%y32_%s to i32\n  %%z32_%s = zext i32 %%r32_%s to i64\n  %%k32_%s = trunc i64 %%i32_%s to i32\n  %%q32_%s = add i32 %%k32_%s, 1000\n", f, f, f, f, f, f, f, f, f, f, f
    printf "  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_%s, i32 %%q32_%s, i64 %%z32_%s)\n  %%n32_%s = add i64 %%i32_%s, 1\n  %%d32_%s = icmp eq i64 %%n32_%s, %d\n  br i1 %%d32_%s, label %%kq_%s, label %%l32_%s\n", f, f, f, f, f, f, f, N32, f, f, f
    # k/997 for k in -1200..1200 by 8
    printf "kq_%s:\n  br label %%lk_%s\nlk_%s:\n  %%k_%s = phi i32 [-1200, %%kq_%s], [%%nk_%s, %%lk_%s]\n  %%xk_%s = sitofp i32 %%k_%s to double\n  %%xq_%s = fdiv double %%xk_%s, 997.0\n", f, f, f, f, f, f, f, f, f, f, f
    printf "  %%yk_%s = call double @llvm.%s.f64(double %%xq_%s)\n  %%rk_%s = bitcast double %%yk_%s to i64\n  %%ki_%s = add i32 %%k_%s, 5000\n", f, f, f, f, f, f, f
    printf "  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_%s, i32 %%ki_%s, i64 %%rk_%s)\n  %%nk_%s = add i32 %%k_%s, 8\n  %%dk_%s = icmp sgt i32 %%nk_%s, 1200\n  br i1 %%dk_%s, label %%u%d, label %%lk_%s\n", f, f, f, f, f, f, f, f, j, f }
  # atan2 over the pairs
  printf "u%d:\n", nu
  for (a = 1; a <= 9; a++) for (b = 1; b <= 9; b++) {
    printf "  %%ay_%d_%d = bitcast i64 u0x%s to double\n  %%ax_%d_%d = bitcast i64 u0x%s to double\n", a, b, s64[a], a, b, s64[b]
    printf "  %%ar_%d_%d = call double @llvm.atan2.f64(double %%ay_%d_%d, double %%ax_%d_%d)\n  %%ab_%d_%d = bitcast double %%ar_%d_%d to i64\n", a, b, a, b, a, b, a, b, a, b
    printf "  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 %d, i64 %%ab_%d_%d)\n", a * 10 + b, a, b
    printf "  %%fy_%d_%d = bitcast i32 u0x%s to float\n  %%fx_%d_%d = bitcast i32 u0x%s to float\n", a, b, s32[a], a, b, s32[b]
    printf "  %%fr_%d_%d = call float @llvm.atan2.f32(float %%fy_%d_%d, float %%fx_%d_%d)\n  %%fb_%d_%d = bitcast float %%fr_%d_%d to i32\n  %%fz_%d_%d = zext i32 %%fb_%d_%d to i64\n", a, b, a, b, a, b, a, b, a, b, a, b, a, b
    printf "  call i32 (ptr, ...) @printf(ptr @fmt, ptr @n_atan2, i32 %d, i64 %%fz_%d_%d)\n", 1000 + a * 10 + b, a, b }
  # atan2 over drawn pairs of k/997
  print "  ret i32 0\n}"
}
