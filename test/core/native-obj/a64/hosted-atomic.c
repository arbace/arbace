/* Our own writing: atomic operations of each width and order one at a time, where a failed exchange, a sign or a register kept beside them would show.
 * nobj-with: --hosted
 * nobj-regs: body
 */
#include <stdatomic.h>
int r1(_Atomic int *p) { return atomic_load_explicit(p, memory_order_relaxed); }
long r2(_Atomic long *p, long v) { return atomic_fetch_or_explicit(p, v, memory_order_acq_rel) + atomic_fetch_and(p, ~v) + atomic_fetch_xor(p, 5) ; }
#if __has_builtin(__atomic_fetch_max)
int mm(signed char *p, int v) { signed char a = __atomic_fetch_max(p, v, 5), b = __atomic_fetch_min(p, -v, 5); return a * 1000 + b; }
unsigned um(unsigned short *p, unsigned v) { return __atomic_max_fetch(p, v, 5) * 3 + __atomic_min_fetch(p, 3, 5); }
#else
int mm(signed char *p, int v) { signed char a = *p; if (*p < (signed char) v) *p = v; signed char b = *p; if (*p > (signed char) -v) *p = -v; return a * 1000 + b; }
unsigned um(unsigned short *p, unsigned v) { if (*p < (unsigned short) v) *p = v; unsigned r = *p * 3; if (*p > 3) *p = 3; return r + *p; }
#endif
int weak(_Atomic short *p) { short e = -3; int n = 0; while (!atomic_compare_exchange_weak_explicit(p, &e, 4, memory_order_release, memory_order_relaxed)) n++; return n * 10 + e; }
int fail(_Atomic signed char *p) { signed char e = 100; int r = atomic_compare_exchange_strong(p, &e, 1); return r * 1000 + e; }
float ff(_Atomic float *p) { *p += 1.5f; return (*p)--; }
_Bool bb(_Atomic _Bool *p) { _Bool a = atomic_exchange(p, 1); return a ^ atomic_load(p); }
char *pp(char *_Atomic *p) { char *a = (*p)++; *p += 3; return a; }
int tail(int *p) { __atomic_store_n(p, 7, __ATOMIC_RELEASE); atomic_thread_fence(memory_order_acquire); atomic_thread_fence(memory_order_release); return __atomic_sub_fetch(p, 2, __ATOMIC_CONSUME) + __sync_lock_test_and_set(p, 9) + (__sync_lock_release(p), *p); }
int live(int a, int b, int c, int d, int e, int f, _Atomic int *p) { int s = a * b; for (int i = 0; i < 3; i++) s += atomic_fetch_add(p, c * i) + d; return s * e - f + a - b + c; }
