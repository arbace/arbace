/* K2's c2r, atomics (arbace.kernel.c2r; doc/core/SPEC.md §15.3): gcc's __atomic_* and __sync_* builtins as core::sync::atomic's
   types, through from_ptr, SeqCst. The run checks each form's effect against ci's (one thread: plain loads and stores in the
   builder's order): old and new values of fetch_* and *_fetch on 8, 16, 32 and 64 bits, signed and unsigned, wrapping at the
   width; load, store and exchange, n and generic (a float and a double moved as their bits); compare-exchange succeeding and
   failing (the failure writes the current value to *expected); __sync_bool_compare_and_swap and __sync_val_compare_and_swap,
   hit and miss; test-and-set and clear on a _Bool and on a char; a pointer's fetch_add by bytes (gcc's: unscaled) against an
   element step; arguments with effects evaluated once, left to right; fences. And a call's arguments in ci's order (right to
   left, CS31 (a)) wherever an effect meets another argument: an effect last with a read of its object before it, an effect
   in the middle, two effects, x++ with a read of x on each side, an atomic's effect beside a read, a call through a pointer; __builtin_expect's second argument's effect. Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

static int order[8], norder;
static int *arg(int *p, int tag) { order[norder++] = tag; return p; }
static int val(int v, int tag) { order[norder++] = tag; return v; }
static int setp(int *p, int v) { *p = v; return v * 10; }
static int sc = 1;
static int two(int a, int b) { return a * 100 + b; }

int main(void) {
  int8_t c = 120; uint8_t uc = 250; int16_t s = -32768; uint16_t us = 65535;
  int i = 2147483647; unsigned u = 1; int64_t l = INT64_MIN; uint64_t ul = 0xffffffffffffffffULL;
  printf("fetch %d %d %d %d", __atomic_fetch_add(&c, 10, __ATOMIC_SEQ_CST), c, __atomic_fetch_sub(&uc, 251, __ATOMIC_RELAXED), uc);
  printf(" %d %d %d %d", __atomic_fetch_sub(&s, 1, __ATOMIC_SEQ_CST), s, __atomic_fetch_and(&us, 0x0ff0, __ATOMIC_ACQUIRE), us);
  printf(" %d %d %u %u", __atomic_fetch_add(&i, 1, __ATOMIC_SEQ_CST), i, __atomic_fetch_or(&u, 6, __ATOMIC_SEQ_CST), u);
  printf(" %lld %lld %llu %llu\n", (long long)__atomic_fetch_xor(&l, 5, __ATOMIC_SEQ_CST), (long long)l,
         (unsigned long long)__atomic_fetch_nand(&ul, 0xf0, __ATOMIC_SEQ_CST), (unsigned long long)ul);
  printf("op_fetch %d %d %d %u %lld %llu\n", __atomic_add_fetch(&c, 100, __ATOMIC_SEQ_CST), __atomic_sub_fetch(&uc, 3, __ATOMIC_SEQ_CST),
         __atomic_and_fetch(&us, 0xff, __ATOMIC_SEQ_CST), __atomic_or_fetch(&u, 0x100, __ATOMIC_SEQ_CST),
         (long long)__atomic_xor_fetch(&l, -1, __ATOMIC_SEQ_CST), (unsigned long long)__atomic_nand_fetch(&ul, 3, __ATOMIC_SEQ_CST));

  __atomic_store_n(&i, -5, __ATOMIC_RELEASE);
  int x = __atomic_load_n(&i, __ATOMIC_ACQUIRE);
  int old = __atomic_exchange_n(&i, 77, __ATOMIC_SEQ_CST);
  printf("n %d %d %d\n", x, old, i);

  float f = 1.25f, fo = 0, fn = -3.5f; double d = 2.5, dout = 0, dn = 9.75, dold = 0;
  __atomic_load(&f, &fo, __ATOMIC_SEQ_CST);
  __atomic_store(&f, &fn, __ATOMIC_SEQ_CST);
  __atomic_exchange(&d, &dn, &dold, __ATOMIC_SEQ_CST);
  __atomic_load(&d, &dout, __ATOMIC_SEQ_CST);
  printf("generic %g %g %g %g\n", fo, f, dold, dout);

  int obj = 10, exp = 10;
  int ok1 = __atomic_compare_exchange_n(&obj, &exp, 20, 0, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST);
  printf("cas %d obj %d exp %d", ok1, obj, exp);
  exp = 99;
  int ok2 = __atomic_compare_exchange_n(&obj, &exp, 30, 1, __ATOMIC_SEQ_CST, __ATOMIC_RELAXED);
  printf(" | %d obj %d exp %d", ok2, obj, exp);
  double dexp = 9.75, dnew = 1.5;
  int ok3 = __atomic_compare_exchange(&d, &dexp, &dnew, 0, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST);
  dexp = 0;
  int ok4 = __atomic_compare_exchange(&d, &dexp, &dnew, 0, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST);
  printf(" | generic %d %d d %g dexp %g\n", ok3, ok4, d, dexp);

  long sv = 5;
  int hit = __sync_bool_compare_and_swap(&sv, 5, 6), miss = __sync_bool_compare_and_swap(&sv, 5, 7);
  long v1 = __sync_val_compare_and_swap(&sv, 6, 8), v2 = __sync_val_compare_and_swap(&sv, 6, 9);
  printf("sync %d %d %ld %ld %ld", hit, miss, v1, v2, sv);
  printf(" %ld %ld %ld\n", __sync_fetch_and_add(&sv, 2), __sync_sub_and_fetch(&sv, 1), __sync_lock_test_and_set(&sv, 40));
  __sync_lock_release(&sv);
  __sync_synchronize();

  bool flag = false; char ch = 0;
  int t1 = __atomic_test_and_set(&flag, __ATOMIC_SEQ_CST), t2 = __atomic_test_and_set(&flag, __ATOMIC_SEQ_CST);
  int t3 = __atomic_test_and_set(&ch, __ATOMIC_SEQ_CST);
  printf("tas %d %d %d flag %d ch %d", t1, t2, t3, flag, ch);
  __atomic_clear(&flag, __ATOMIC_SEQ_CST); __atomic_clear(&ch, __ATOMIC_SEQ_CST);
  bool b2 = __atomic_exchange_n(&flag, 1, __ATOMIC_SEQ_CST); /* (gcc refuses a fetch_or of a _Bool) */
  printf(" clear %d %d or %d %d sv %ld\n", flag != 0, ch, b2, flag, sv);

  int arr[4] = { 10, 20, 30, 40 }; int *q = arr;
  int *was = __atomic_fetch_add(&q, sizeof(int), __ATOMIC_SEQ_CST);      /* by bytes: one element */
  int *now = __atomic_add_fetch(&q, 2 * sizeof(int), __ATOMIC_SEQ_CST);
  q -= 1;                                                                  /* by elements, as C scales */
  int *back = __atomic_sub_fetch(&q, sizeof(int), __ATOMIC_SEQ_CST);
  printf("ptr %ld %ld %ld %d\n", (long)(was - arr), (long)(now - arr), (long)(back - arr), *back);

  int cell = 1;
  int got = __atomic_fetch_add(arg(&cell, 1), val(5, 2), __ATOMIC_SEQ_CST);
  printf("order %d %d %d %d\n", got, cell, order[0], order[1]);
  __atomic_thread_fence(__ATOMIC_SEQ_CST); __atomic_signal_fence(__ATOMIC_ACQ_REL);

  /* ci's argument order: right to left */
  printf("static %d %d\n", sc, setp(&sc, 5));
  int k = 1;
  printf("last %d %d\n", k, setp(&k, 5));
  k = 1;
  printf("mid %d %d %d\n", k, setp(&k, 6), k);
  k = 1;
  printf("two %d %d %d k %d\n", setp(&k, 7), k, setp(&k, 8), k);
  k = 1;
  printf("inc %d %d %d\n", k, k++, k);
  k = 1;
  printf("atomic %d %d %d\n", k, __atomic_add_fetch(&k, 3, __ATOMIC_SEQ_CST), k);
  int (*tp)(int, int) = two;
  k = 1;
  printf("ind %d %d\n", tp(k, setp(&k, 4)), k);
  int zz = 0, ex1 = __builtin_expect(zz == 0, zz++);   /* ci's builder: the second argument's effect first (pr85156) */
  printf("expect %d %d\n", ex1, zz);
  return 0;
}
