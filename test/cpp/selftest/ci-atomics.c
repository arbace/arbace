/* ci-atomics-1222 (the user, 2026-12-22: "real atomics reach C's builder"): each of gcc's __atomic builtins that C++'s and Rust's
   lowered C had as -D macros of plain operations until ci-atomics-1222 (arbace.cpp.run's and arbace.rust.run's ci-atomics), one
   function each, written as the lowering writes them (a pointer, the order as a number: 5 seq_cst). test/cpp/selftest/ci-atomics.ae
   reads this file with each crop's own options (arbace.cpp.run/opts, arbace.rust.run/opts) and requires each function's atomic
   nodes (arbace.c.build's ald ast armw acas fence, doc/core/BACKEND-PILOT.md §31) to be ci-atomics.ops's; then runs it on ci, one
   thread: the values each builtin gives (gcc's manual, "__atomic Builtins"), worked out by hand, the ones the macros gave too.
   A value other than the one wanted returns 1. Arbace's own, EPL-1.0. */
#include <stdio.h>

int f_load_n(int *p) { return __atomic_load_n(p, 5); }
void f_store_n(int *p, int v) { __atomic_store_n(p, v, 5); }
int f_exchange_n(int *p, int v) { return __atomic_exchange_n(p, v, 5); }
_Bool f_compare_exchange_n(int *p, int *e, int d) { return __atomic_compare_exchange_n(p, e, d, 0, 5, 5); }
_Bool f_compare_exchange(int *p, int *e, int *d) { return __atomic_compare_exchange(p, e, d, 0, 5, 5); }
void f_thread_fence(void) { __atomic_thread_fence(5); }
void f_signal_fence(void) { __atomic_signal_fence(5); }
_Bool f_is_lock_free(unsigned long n, int *p) { return __atomic_is_lock_free(n, p); }
_Bool f_always_lock_free(void) { return __atomic_always_lock_free(sizeof(int), 0); }
_Bool f_test_and_set(unsigned char *p) { return __atomic_test_and_set(p, 5); }
void f_clear(unsigned char *p) { __atomic_clear(p, 5); }
int f_fetch_add(int *p, int v) { return __atomic_fetch_add(p, v, 5); }
int f_fetch_sub(int *p, int v) { return __atomic_fetch_sub(p, v, 5); }
int f_fetch_and(int *p, int v) { return __atomic_fetch_and(p, v, 5); }
int f_fetch_or(int *p, int v) { return __atomic_fetch_or(p, v, 5); }
int f_fetch_xor(int *p, int v) { return __atomic_fetch_xor(p, v, 5); }
int f_fetch_nand(int *p, int v) { return __atomic_fetch_nand(p, v, 5); }
int f_add_fetch(int *p, int v) { return __atomic_add_fetch(p, v, 5); }
int f_sub_fetch(int *p, int v) { return __atomic_sub_fetch(p, v, 5); }
int f_and_fetch(int *p, int v) { return __atomic_and_fetch(p, v, 5); }
int f_or_fetch(int *p, int v) { return __atomic_or_fetch(p, v, 5); }
int f_xor_fetch(int *p, int v) { return __atomic_xor_fetch(p, v, 5); }
int f_nand_fetch(int *p, int v) { return __atomic_nand_fetch(p, v, 5); }

static int bad;
static void row(const char *n, long long got, long long x, long long want, long long wx) {
  printf("%s %lld %lld\n", n, got, x);
  if (got != want || x != wx) { printf("  wanted %lld %lld\n", want, wx); bad = 1; }
}

int main(void) {
  int x, e, d; unsigned char c; volatile unsigned long four = sizeof(int);
  /* the read-modify-writes: x 12 (1100), v 10 (1010); fetch_ the old value, _fetch the new, nand ~(a & b) */
  static const struct { int (*f)(int *, int); const char *n; int old, new_; } rmw[] = {
    {f_fetch_add, "fetch_add", 12, 22}, {f_fetch_sub, "fetch_sub", 12, 2}, {f_fetch_and, "fetch_and", 12, 8},
    {f_fetch_or, "fetch_or", 12, 14}, {f_fetch_xor, "fetch_xor", 12, 6}, {f_fetch_nand, "fetch_nand", 12, -9},
    {f_add_fetch, "add_fetch", 22, 22}, {f_sub_fetch, "sub_fetch", 2, 2}, {f_and_fetch, "and_fetch", 8, 8},
    {f_or_fetch, "or_fetch", 14, 14}, {f_xor_fetch, "xor_fetch", 6, 6}, {f_nand_fetch, "nand_fetch", -9, -9}};
  long long r; /* each call its own statement: a call's arguments are evaluated in no set order */
  x = 12; r = f_load_n(&x); row("load_n", r, x, 12, 12);
  x = 12; f_store_n(&x, 7); row("store_n", 0, x, 0, 7);
  x = 12; r = f_exchange_n(&x, 10); row("exchange_n", r, x, 12, 10);
  x = 12; e = 12; r = f_compare_exchange_n(&x, &e, 10); row("compare_exchange_n hit", r, x, 1, 10);
  x = 12; e = 5; r = f_compare_exchange_n(&x, &e, 10); row("compare_exchange_n miss", r, e, 0, 12);
  x = 12; e = 12; d = 10; r = f_compare_exchange(&x, &e, &d); row("compare_exchange hit", r, x, 1, 10);
  x = 12; e = 5; d = 10; r = f_compare_exchange(&x, &e, &d); row("compare_exchange miss", r, e, 0, 12);
  f_thread_fence(); row("thread_fence", 0, 0, 0, 0);
  f_signal_fence(); row("signal_fence", 0, 0, 0, 0);
  r = f_is_lock_free(four, &x); row("is_lock_free", r, 0, 1, 0);
  r = f_always_lock_free(); row("always_lock_free", r, 0, 1, 0);
  c = 0; r = f_test_and_set(&c); row("test_and_set clear", r, c != 0, 0, 1);
  r = f_test_and_set(&c); row("test_and_set set", r, c != 0, 1, 1);
  f_clear(&c); row("clear", 0, c, 0, 0);
  for (int i = 0; i < 12; i++) { x = 12; r = rmw[i].f(&x, 10); row(rmw[i].n, r, x, rmw[i].old, rmw[i].new_); }
  return bad;
}
