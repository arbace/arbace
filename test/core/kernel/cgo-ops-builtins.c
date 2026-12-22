/* CR4b's operation coverage, long double and builtins (doc/core/SPEC.md §14; queue task 669), a program of bin/core-kernel
   cgo-sample: its run must equal ci's. long double (x87's extended, crt.Wide) at every operator, comparison and conversion,
   compound assignments and ++ on it; the atomics (__atomic_* in their _n and generic forms, __sync_*) on objects of 1, 2, 4
   and 8 bytes, each result and each object printed after it; the bit builtins (clz, ctz, popcount, parity, bswap, ffs at
   each width) and __builtin_expect. long doubles print as %La, no long double converts to an integer it does not fit. */
#include <stdio.h>

static long double ld_arith(long double a, long double b) {
  long double r = a * b + a / b - (a - b);
  printf("ld %La %La: %La %La %La %La %La\n", a, b, a + b, a - b, a * b, a / b, r);
  printf("ld cmp %d %d %d %d %d %d not %d %d\n", a == b, a != b, a < b, a <= b, a > b, a >= b, !a, !(a - a));
  printf("ld unary %La %La\n", -a, +b);
  return r;
}

static long double ld_update(long double x, int k) {
  long double a = x, r;
  a += k; printf("ld upd %La", a);
  a -= 0.5L; printf(" %La", a);
  a *= 3; printf(" %La", a);
  a /= 7; printf(" %La", a);
  r = a++; printf(" %La %La", r, a);
  r = --a; printf(" %La", r);
  r = (a *= -1); printf(" %La\n", r);
  return a;
}

static long double ld_conv(int i, unsigned u, long l, unsigned long ul, float f, double d, signed char c, unsigned short us) {
  long double a = i, b = u, e = l, g = ul, h = f, j = d, m = c, n = us;
  printf("ld from %La %La %La %La %La %La %La %La\n", a, b, e, g, h, j, m, n);
  long double x = 123.875L;
  printf("ld to %d %u %ld %lu %a %a %d %d %d\n", (int)x, (unsigned)x, (long)-x, (unsigned long)x, (double)(float)x, (double)x,
         (signed char)x, (unsigned short)x, (_Bool)x);
  return a + b + e + g + h + j + m + n;
}

static long double ld_narrow(_Bool t, unsigned char uc, short sh) {
  long double a = t, b = uc, c = sh, r;
  r = a--; printf("ld narrow %La %La %La %La %La", a, b, c, r, a);
  r = ++b; printf(" %La", r);
  unsigned char u2 = b * 2;
  short s2 = -c;
  printf(" %d %d\n", u2, s2);
  return a + b + c;
}

static long double ld_mixed(long double a, double d, int i) {
  long double r = a * d - i;
  double back = r;
  int cmp = a < d;
  printf("ld mixed %La %a %d %d\n", r, back, cmp, a == i);
  return r;
}

static int ai;
static long al;
static unsigned char ac;
static short as;
static unsigned long au;

static void atomics(int k) {
  int v, e;
  long lv;
  __atomic_store_n(&ai, 5, __ATOMIC_SEQ_CST);
  v = __atomic_load_n(&ai, __ATOMIC_ACQUIRE);
  printf("atomic %d", v);
  v = __atomic_fetch_add(&ai, k, __ATOMIC_RELAXED); printf(" fa %d %d", v, ai);
  v = __atomic_add_fetch(&ai, k, __ATOMIC_RELAXED); printf(" af %d %d", v, ai);
  v = __atomic_fetch_sub(&ai, 2, __ATOMIC_SEQ_CST); printf(" fs %d %d", v, ai);
  v = __atomic_sub_fetch(&ai, 1, __ATOMIC_SEQ_CST); printf(" sf %d %d", v, ai);
  v = __atomic_fetch_and(&ai, 6, __ATOMIC_SEQ_CST); printf(" fand %d %d", v, ai);
  v = __atomic_fetch_or(&ai, 9, __ATOMIC_SEQ_CST); printf(" for %d %d", v, ai);
  v = __atomic_fetch_xor(&ai, 3, __ATOMIC_SEQ_CST); printf(" fxor %d %d", v, ai);
  v = __atomic_fetch_nand(&ai, 12, __ATOMIC_SEQ_CST); printf(" fnand %d %d", v, ai);
  v = __atomic_and_fetch(&ai, 0x7e, __ATOMIC_SEQ_CST); printf(" andf %d", v);
  v = __atomic_or_fetch(&ai, 0x101, __ATOMIC_SEQ_CST); printf(" orf %d", v);
  v = __atomic_xor_fetch(&ai, 0x30, __ATOMIC_SEQ_CST); printf(" xorf %d", v);
  v = __atomic_nand_fetch(&ai, 0x1f0, __ATOMIC_SEQ_CST); printf(" nandf %d", v);
  v = __atomic_exchange_n(&ai, 42, __ATOMIC_SEQ_CST); printf(" xchg %d %d\n", v, ai);
  e = 41;
  v = __atomic_compare_exchange_n(&ai, &e, 7, 0, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST); printf("cas %d %d %d", v, e, ai);
  v = __atomic_compare_exchange_n(&ai, &e, 7, 0, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST); printf(" %d %d %d\n", v, e, ai);
  __atomic_store_n(&al, 1L << 40, __ATOMIC_SEQ_CST);
  lv = __atomic_add_fetch(&al, -1, __ATOMIC_SEQ_CST);
  printf("atomic long %ld %ld", lv, __atomic_fetch_or(&al, 1L << 50, __ATOMIC_SEQ_CST));
  __atomic_load(&al, &lv, __ATOMIC_SEQ_CST); printf(" %ld", lv);
  lv = -9; __atomic_store(&al, &lv, __ATOMIC_SEQ_CST); printf(" %ld", al);
  long nv = 77, old;
  __atomic_exchange(&al, &nv, &old, __ATOMIC_SEQ_CST); printf(" %ld %ld\n", old, al);
  ac = 250;
  printf("atomic char %d %d", __atomic_add_fetch(&ac, 10, __ATOMIC_SEQ_CST), ac);
  as = -5;
  printf(" short %d %d\n", __atomic_fetch_sub(&as, 32767, __ATOMIC_SEQ_CST), as);
  __atomic_thread_fence(__ATOMIC_SEQ_CST);
  au = 10;
  printf("sync %lu", __sync_fetch_and_add(&au, 5));
  printf(" %lu", __sync_add_and_fetch(&au, 5));
  printf(" %lu", __sync_sub_and_fetch(&au, 1));
  printf(" %lu", __sync_fetch_and_or(&au, 0x100));
  printf(" %lu", __sync_fetch_and_sub(&au, 2));
  printf(" %lu", __sync_fetch_and_xor(&au, 0x1));
  printf(" %lu", __sync_fetch_and_and(&au, 0x1ff));
  printf(" %lu", __sync_fetch_and_add(&au, 2));
  printf(" %lu", __sync_val_compare_and_swap(&au, 0x113, 3));
  printf(" %d", __sync_bool_compare_and_swap(&au, 3, 4));
  printf(" %d", __sync_bool_compare_and_swap(&au, 3, 5));
  printf(" %lu", __sync_lock_test_and_set(&au, 9));
  __sync_lock_release(&au);
  __sync_synchronize();
  printf(" %lu\n", au);
}

static int bits(unsigned u, unsigned long ul, int i) {
  printf("bits %d %d %d %d %d %d\n", __builtin_clz(u), __builtin_clzl(ul), __builtin_clzll(ul >> 3), __builtin_ctz(u),
         __builtin_ctzl(ul), __builtin_ctzll(ul << 2));
  printf("pop %d %d %d par %d %d %d\n", __builtin_popcount(u), __builtin_popcountl(ul), __builtin_popcountll(~ul),
         __builtin_parity(u), __builtin_parityl(ul), __builtin_parityll(ul >> 1));
  printf("bswap %x %x %lx\n", __builtin_bswap16((unsigned short)u), __builtin_bswap32(u), __builtin_bswap64(ul));
  printf("ffs %d %d %d %d\n", __builtin_ffs(i), __builtin_ffsl((long)ul), __builtin_ffsll(0), __builtin_ffs(-i));
  if (__builtin_expect(i > 100, 0)) return -1;
  return __builtin_popcount(u) + __builtin_expect(i, 1);
}

int main(void) {
  long double s = ld_arith(1.5L, 0.1L) + ld_arith(-3.0L, 1e-4000L) + ld_arith(2.0L, 2.0L);
  printf("ld s %La\n", s);
  printf("ld u %La %La\n", ld_update(0.25L, 3), ld_update(-1e300L * 1e300L, 1));
  printf("ld c %La\n", ld_conv(-7, 4000000000u, -9000000000000000000L, 18000000000000000000UL, 0.1f, 1.0 / 3, -100, 65535));
  printf("ld m %La\n", ld_mixed(0.1L, 0.1, 3));
  printf("ld n %La %La\n", ld_narrow(1, 200, -300), ld_narrow(0, 255, 32767));
  atomics(4);
  printf("bits %d %d\n", bits(0x00f0f000u, 0x0123456789abcdefUL, 40), bits(1u, 1UL << 63, 12));
  return 0;
}
