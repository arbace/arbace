/* ci-atomics-1222 (the user, 2026-12-22: "real atomics reach C's builder"): each of gcc's __atomic builtins that C++'s and Rust's
   lowered C had as -D macros of plain operations until ci-atomics-1222 (arbace.cpp.run's and arbace.rust.run's ci-atomics), one
   function each, written as the lowering writes them (a pointer, the order as a number: 5 seq_cst). test/cpp/selftest/ci-atomics.ae
   reads this file with each crop's own options (arbace.cpp.run/opts, arbace.rust.run/opts) and requires each function's atomic
   nodes (arbace.c.build's ald ast armw acas fence, doc/core/BACKEND-PILOT.md §31) to be ci-atomics.ops's; then runs it on ci, one
   thread: the values each builtin gives (gcc's manual, "__atomic Builtins"), worked out by hand, the ones the macros gave too.
   The review's round (MEDIUM 1): each order 0 to 5 (relaxed, consume, acquire, release, acq_rel, seq_cst) and the weak flag, as the
   lowering writes them (rsi's std: `__atomic_compare_exchange_n(p, e, d, 1, 4, 2)`, `__atomic_load_n(p, 2)`) and C's own; an
   order an operation does not take (a load's release, a store's acquire, a failure's release) is seq_cst, as gcc's: the .ops
   lines hold each node's order, so a builder that drops one fails. A value other than the one wanted returns 1. Arbace's own,
   EPL-1.0. */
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

/* each order: the functions f_KIND_oN (order N); the .ops lines name the order each node holds */
#define LOAD(o) int f_load_n_o##o(int *p) { return __atomic_load_n(p, o); }
#define STORE(o) void f_store_n_o##o(int *p, int v) { __atomic_store_n(p, v, o); }
#define XCHG(o) int f_exchange_n_o##o(int *p, int v) { return __atomic_exchange_n(p, v, o); }
#define FADD(o) int f_fetch_add_o##o(int *p, int v) { return __atomic_fetch_add(p, v, o); }
#define FENCE(o) void f_thread_fence_o##o(void) { __atomic_thread_fence(o); }
LOAD(0) LOAD(1) LOAD(2) LOAD(3) LOAD(4)
STORE(0) STORE(2) STORE(3) STORE(4)
XCHG(0) XCHG(1) XCHG(2) XCHG(3) XCHG(4)
FADD(0) FADD(1) FADD(2) FADD(3) FADD(4)
FENCE(0) FENCE(1) FENCE(2) FENCE(3) FENCE(4)
/* compare-exchange: weak, success order, failure order */
_Bool f_cas_n_w1_4_2(int *p, int *e, int d) { return __atomic_compare_exchange_n(p, e, d, 1, 4, 2); }
_Bool f_cas_n_w0_3_0(int *p, int *e, int d) { return __atomic_compare_exchange_n(p, e, d, 0, 3, 0); }
_Bool f_cas_n_w1_2_2(int *p, int *e, int d) { return __atomic_compare_exchange_n(p, e, d, 1, 2, 2); }
_Bool f_cas_n_w0_0_0(int *p, int *e, int d) { return __atomic_compare_exchange_n(p, e, d, 0, 0, 0); }
_Bool f_cas_n_w0_5_3(int *p, int *e, int d) { return __atomic_compare_exchange_n(p, e, d, 0, 5, 3); }
_Bool f_cas_w1_4_2(int *p, int *e, int *d) { return __atomic_compare_exchange(p, e, d, 1, 4, 2); }
_Bool f_test_and_set_o0(unsigned char *p) { return __atomic_test_and_set(p, 0); }
void f_clear_o3(unsigned char *p) { __atomic_clear(p, 3); }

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
  /* libatomic's answer, ci's native and the executables' template alike: gcc 15.2's for 16 bytes and a misaligned 8 is 0 */
  static const struct { unsigned long n, p; int want; } lf[] = {{1, 0, 1}, {2, 0, 1}, {4, 0, 1}, {8, 0, 1}, {16, 0, 0}, {8, 4, 0}, {4, 4, 1}, {8, 8, 1}};
  for (int i = 0; i < 8; i++) { r = f_is_lock_free(lf[i].n, (int *)lf[i].p); row("is_lock_free n p", r, (long long)(lf[i].n * 100 + lf[i].p), lf[i].want, (long long)(lf[i].n * 100 + lf[i].p)); }
  r = f_always_lock_free(); row("always_lock_free", r, 0, 1, 0);
  c = 0; r = f_test_and_set(&c); row("test_and_set clear", r, c != 0, 0, 1);
  r = f_test_and_set(&c); row("test_and_set set", r, c != 0, 1, 1);
  f_clear(&c); row("clear", 0, c, 0, 0);
  for (int i = 0; i < 12; i++) { x = 12; r = rmw[i].f(&x, 10); row(rmw[i].n, r, x, rmw[i].old, rmw[i].new_); }
  /* the orders: on ci each the same value */
  static const struct { int (*f)(int *); const char *n; } loads[] = {
    {f_load_n_o0, "load_n o0"}, {f_load_n_o1, "load_n o1"}, {f_load_n_o2, "load_n o2"}, {f_load_n_o3, "load_n o3"}, {f_load_n_o4, "load_n o4"}};
  static const struct { void (*f)(int *, int); const char *n; } stores[] = {
    {f_store_n_o0, "store_n o0"}, {f_store_n_o2, "store_n o2"}, {f_store_n_o3, "store_n o3"}, {f_store_n_o4, "store_n o4"}};
  static const struct { int (*f)(int *, int); const char *n; int x; } rmws[] = {
    {f_exchange_n_o0, "exchange_n o0", 10}, {f_exchange_n_o1, "exchange_n o1", 10}, {f_exchange_n_o2, "exchange_n o2", 10},
    {f_exchange_n_o3, "exchange_n o3", 10}, {f_exchange_n_o4, "exchange_n o4", 10},
    {f_fetch_add_o0, "fetch_add o0", 22}, {f_fetch_add_o1, "fetch_add o1", 22}, {f_fetch_add_o2, "fetch_add o2", 22},
    {f_fetch_add_o3, "fetch_add o3", 22}, {f_fetch_add_o4, "fetch_add o4", 22}};
  static const struct { _Bool (*f)(int *, int *, int); const char *n; } cass[] = {
    {f_cas_n_w1_4_2, "cas_n weak 1 4 2"}, {f_cas_n_w0_3_0, "cas_n weak 0 3 0"}, {f_cas_n_w1_2_2, "cas_n weak 1 2 2"},
    {f_cas_n_w0_0_0, "cas_n weak 0 0 0"}, {f_cas_n_w0_5_3, "cas_n weak 0 5 3"}};
  for (int i = 0; i < 5; i++) { x = 12; r = loads[i].f(&x); row(loads[i].n, r, x, 12, 12); }
  for (int i = 0; i < 4; i++) { x = 12; stores[i].f(&x, 7); row(stores[i].n, 0, x, 0, 7); }
  for (int i = 0; i < 10; i++) { x = 12; r = rmws[i].f(&x, 10); row(rmws[i].n, r, x, 12, rmws[i].x); }
  for (int i = 0; i < 5; i++) {
    x = 12; e = 12; r = cass[i].f(&x, &e, 10); row(cass[i].n, r, x, 1, 10);
    x = 12; e = 5; r = cass[i].f(&x, &e, 10); row(cass[i].n, r, e, 0, 12);
  }
  x = 12; e = 12; d = 10; r = f_cas_w1_4_2(&x, &e, &d); row("cas weak 1 4 2", r, x, 1, 10);
  f_thread_fence_o0(); f_thread_fence_o1(); f_thread_fence_o2(); f_thread_fence_o3(); f_thread_fence_o4(); row("fences o0-o4", 0, 0, 0, 0);
  c = 0; r = f_test_and_set_o0(&c); row("test_and_set o0", r, c != 0, 0, 1);
  f_clear_o3(&c); row("clear o3", 0, c, 0, 0);
  return bad;
}
