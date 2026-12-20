/* __builtin_OP_overflow, its typed kin and its predicates, and __builtin_prefetch taken plain (doc/core/SPEC.md §14.13; queue
   task 863), a program of bin/core-kernel cgo-sample: each run must equal ci's. The exact result is computed in Go's int64
   where 64 bits hold it, else in crt's signed 128 bits, narrowed, stored, and compared widened back; prefetch evaluates its
   operands. Left to cf2g before 863 ("a builtin __builtin_mul_overflow"). The raiser's fault overflow-narrow (a result is never
   found too large) breaks it (cgo-controls). */
#include <stdio.h>
#include <limits.h>

static int calls;
static int *slot(int *p) { calls++; return p; }

static int narrow(int a, int b) {
  int r;
  signed char c;
  unsigned short h;
  int o = __builtin_mul_overflow(a, b, &r);
  o = o * 2 + __builtin_add_overflow(a, b, &c);
  o = o * 2 + __builtin_sub_overflow(a, b, &h);
  return o * 1000 + (r & 255) + c + h % 100;
}

static long wide(long a, long b) {
  long r, s;
  unsigned long u;
  int o = __builtin_mul_overflow(a, b, &r);
  o = o * 2 + __builtin_saddl_overflow(a, b, &s);
  o = o * 2 + __builtin_sub_overflow(a, b, &u);
  return o * 1000 + r % 97 + s % 89 + (long)(u % 83);
}

static long mixed(int a, unsigned b) {
  unsigned long u;
  unsigned v;
  int o = __builtin_mul_overflow(a, b, &u);
  o = o * 2 + __builtin_umul_overflow(b, b, &v);
  return o * 1000 + (long)(u % 101) + v % 103;
}

static int predicates(int a, long b) {
  return __builtin_add_overflow_p(a, b, 0) * 4 + __builtin_mul_overflow_p(a, a, (short)0) * 2 + __builtin_sub_overflow_p(a, 1, calls++);
}

/* as a condition, its result's place evaluated once */
static int guarded(int a, int b) {
  int r = 0;
  if (__builtin_mul_overflow(a, b, slot(&r)))
    return -r % 1000;
  return r;
}

/* shifted by its result */
static int shifted(unsigned short e, int a, int b) {
  int r;
  e <<= __builtin_add_overflow(a, b, &r);
  return (e << __builtin_sub_overflow(a, b, &r)) + (e >> 1);
}

static int fetched(int *p, int i) {
  __builtin_prefetch(p);
  __builtin_prefetch(p + i++, 0, 3);
  __builtin_prefetch(slot(p), 1);
  return p[i];
}

int main(void) {
  int v[4] = {1, 2, 3, 4};
  printf("%d %d %d\n", narrow(7, 9), narrow(INT_MAX, 3), narrow(-5, 200));
  printf("%ld %ld %ld\n", wide(5, 6), wide(LONG_MAX, 2), wide(LONG_MIN, -1));
  printf("%ld %ld %ld\n", mixed(3, 4), mixed(-3, 4), mixed(INT_MAX, UINT_MAX));
  printf("%d %d %d\n", predicates(3, 4), predicates(INT_MAX, LONG_MAX), predicates(INT_MIN, 0));
  printf("%d %d\n", shifted(40000, INT_MAX, 1), shifted(40000, INT_MIN, 1));
  printf("%d %d %d %d\n", guarded(6, 7), guarded(1 << 20, 1 << 15), fetched(v, 1), calls);
  return 0;
}
