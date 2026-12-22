/* c-atomics-1222 (doc/core/SPEC.md §34, BACKEND-PILOT.md §31): the passes beside C's atomic accesses. A kept_ function's loads,
   atomic accesses and fences are as many after the passes as before (arbace.kernel.passes check): a load of g on each side of an
   acquire is two loads, whatever its value was. main's status is 42; atomic-weak, which takes an atomic access for a load of its
   own place and a fence for nothing, gives another. */
int g, h;
_Atomic int a;
int kept_fence(void) { int x = g; __atomic_thread_fence(__ATOMIC_ACQUIRE); return x + g; }
int kept_signal(void) { int x = g; __atomic_signal_fence(__ATOMIC_SEQ_CST); return x + g; }
int kept_acquire(void) { int x = g, y = __atomic_load_n(&h, __ATOMIC_ACQUIRE); return x + y + g; }
int kept_release(void) { int x = g; __atomic_store_n(&h, 1, __ATOMIC_RELEASE); return x + g; }
int kept_relaxed(void) { return __atomic_load_n(&g, __ATOMIC_RELAXED) + __atomic_load_n(&g, __ATOMIC_RELAXED); }
int kept_unused(void) { (void) __atomic_load_n(&g, __ATOMIC_RELAXED); a; return 0; }
int kept_spin(void) { int n = 0; while (__atomic_load_n(&g, __ATOMIC_RELAXED) == 0) n++; return n; }
int main(void) {
  int s;
  g = 5; s = g; s += __atomic_fetch_add(&g, 2, __ATOMIC_SEQ_CST); s += g;                 /* 17 */
  h = g; __atomic_exchange_n(&h, 3, __ATOMIC_ACQ_REL); s += h;                            /* 20 */
  h = 4; s += __sync_bool_compare_and_swap(&h, 4, 6); s += h;                             /* 27 */
  a = 1; a += 2; s += a++; s += a;                                                        /* 34 */
  h = 1; __atomic_store_n(&h, 0, __ATOMIC_RELAXED); s += h;
  s += kept_unused(); s += kept_spin(); s += kept_fence() == 14; s += kept_signal() == 14; s += kept_acquire() == 14; s += kept_release() == 14;
  s += kept_relaxed() == 14; s += 3 * h;                                                  /* 42 */
  return s;
}
