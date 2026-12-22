/* Atomic operations inside loops whose variables the register allocator keeps in registers (the review of cr12-regs-1222;
   doc/core/BACKEND-PILOT.md §31.3): built with --regs loop, status 42 as gcc's. The mutant atom-clobber takes temporaries that the
   allocator maps, and a loop's variables are lost. */
static _Atomic long n;
static _Atomic unsigned short h[4];
static _Atomic int m = 100, w;
static _Atomic double d;
static long a[16];

__attribute__((noinline)) static long rmw(long turns) {
  long i, x = 1, y = 2, z = 3;
  for (i = 0; i < turns; i++) { x += i ^ y; n += x & 7; y += x >> 1; n ^= 5; z += y & i; n |= 1; z -= n & 3; x &= 0xffff; y &= 0xffff; }
  return x + y + z + i + n;
}
__attribute__((noinline)) static long cas(long turns) {
  long i, x = 7, y = 9, z = 0;
  for (i = 0; i < turns; i++) {
    int o = w;
    while (!__atomic_compare_exchange_n(&w, &o, o + (int) (x & 3), 1, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE)) z++;
    x += o ^ y; y = (y * 3 + i) & 1023; z += x & 1; h[i & 3] *= 3; h[i & 3]++; d += 0.5;
  }
  return x + y + z + w + (long) d + h[0] + h[3];
}
__attribute__((noinline)) static long move(long turns) {
  long i, x = 0, y = 1, z = 5;
  for (i = 0; i < turns; i++) {
    a[i & 15] = x + y; m = (int) (x & 255); z ^= m; x += a[(i + y) & 15] + z; y = __atomic_exchange_n(&n, x & 63, __ATOMIC_SEQ_CST);
    z += __atomic_fetch_or(&m, (int) y, __ATOMIC_RELAXED); x += __atomic_nand_fetch(&m, (int) i, __ATOMIC_RELEASE) & 15; x &= 0xffffff; z &= 0xffffff; __atomic_thread_fence(__ATOMIC_SEQ_CST);
  }
  return x + y + z + i;
}
__attribute__((noinline)) static long nested(long turns) {
  long i, j, x = 0, y = 0;
  for (i = 0; i < turns; i++) for (j = 0; j < 9; j++) { x += i * j; if ((n += j) & 1) y += x; else y ^= n; }
  return x + y + n;
}
int main(void) {
  int r = rmw(1000) == 296792;
  r += (cas(1000) == 871874) * 3;
  r += (move(1000) == 8414783) * 7;
  return r + (nested(100) == 29683231) * 31;
}
