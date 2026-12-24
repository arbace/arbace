// unwind-arm64-1224: test/core/kernel/llvm-rt-cxx-frames.ll's source. A throw through frames with dynamic allocation, arrays past 4
// and 32 KiB, a destructor run by the unwinding, integer and double locals live across the throwing calls; the catch reads them.
extern "C" int printf(const char *, ...);
struct E { int v; long w; double d; };
struct Guard { int k; long *seen; ~Guard() { *seen += k; printf("guard %d\n", k); } };
static long seen;
__attribute__((noinline)) long deep(int k) {
  volatile char big[40000]; volatile char mid[6000];
  long *dyn = (long *)__builtin_alloca(sizeof(long) * (k + 1));
  for (int i = 0; i < 40000; i += 997) big[i] = 7;
  big[39999] = 7; mid[5999] = 5; dyn[0] = 3687 + 500L * k;
  if (k & 1) throw E{k, dyn[0], k * 0.25};
  return big[39999] + mid[5999] + dyn[0];
}
__attribute__((noinline)) long midf(int k) {
  long arr[1000]; arr[999] = 1000L * k + 999;
  long *dyn = (long *)__builtin_alloca(sizeof(long) * (k + 3)); dyn[0] = k + 100;
  long x = 1000L * k + 7; double d = k * 1.5;
  Guard g{k, &seen};
  long r = deep(k);
  printf("mid %d x %ld d %.2f dyn %ld arr %ld\n", k, x, d, dyn[0], arr[999]);
  return r + x - x;
}
int main() {
  volatile char big[36000]; big[35999] = 9;
  long *buf = (long *)__builtin_alloca(sizeof(long) * 3); buf[0] = 77;
  long acc = 0; double dacc = 0; long a2 = 5, a3 = 11, a4 = 13, a5 = 17, a6 = 19, a7 = 23, a8 = 29, a9 = 31, a10 = 37;
  double f1 = 0.5, f2 = 1.25, f3 = 2.75, f4 = 3.5, f5 = 4.0, f6 = 6.5, f7 = 7.75, f8 = 8.0;
  for (int i = 0; i < 4; i++) {
    acc = acc * 3 + i; dacc = dacc * 0.5 + i;
    a2 += i; a3 ^= i; a4 += 2 * i; a5 -= i; a6 += a2; a7 += a3; a8 += a4; a9 += a5; a10 += a6;
    f1 += i; f2 *= 1.5; f3 -= 0.25; f4 += f1; f5 += f2; f6 += f3; f7 *= 0.5; f8 += f7;
    try {
      long r = midf(i);
      acc += r;
      printf("normal %d r %ld acc %ld dacc %.2f\n", i, r, acc, dacc);
    } catch (const E &e) {
      printf("caught %d w %ld d %.2f acc %ld dacc %.2f buf %ld big %d\n", e.v, e.w, e.d, acc, dacc, buf[0], big[35999]);
    }
    printf("ints %ld %ld %ld %ld %ld %ld %ld %ld %ld\n", a2, a3, a4, a5, a6, a7, a8, a9, a10);
    printf("dbls %.4f %.4f %.4f %.4f %.4f %.4f %.4f %.4f\n", f1, f2, f3, f4, f5, f6, f7, f8);
  }
  printf("end acc %ld dacc %.2f seen %ld\n", acc, dacc, seen);
  return 0;
}
