/* Our own writing: C's own atomic operations in a program's object, each width, and three threads that count together.
 * nobj-with: --hosted
 * nobj-regs: body
 * nobj-mutant: atomic-nolock
 * nobj-no-steps-arm64: its other threads, which nobody steps, meet the marks set in the code
 * nobj-mutant-arm64: atomic-nolock
 */
#include <stdatomic.h>
_Atomic int shared; atomic_flag gate = ATOMIC_FLAG_INIT; long guarded;
void *count(void *times) {
  for (long i = 0; i < (long) times; i++) {
    shared++; atomic_fetch_add_explicit(&shared, 2, memory_order_relaxed); shared ^= 0;
    while (atomic_flag_test_and_set_explicit(&gate, memory_order_acquire)) ;
    guarded++; atomic_flag_clear_explicit(&gate, memory_order_release);
  }
  return 0;
}
int chars(_Atomic signed char *p) { *p += 100; int a = atomic_fetch_sub(p, 3); return a * 1000 + (*p)--; }
unsigned shorts(_Atomic unsigned short *p) { *p *= 3; *p |= 0x8000; *p >>= 1; unsigned a = atomic_exchange(p, 65535); return a + ++*p; }
long longs(_Atomic long *p) { long was = 7; int won = atomic_compare_exchange_strong(p, &was, 9); won += 2 * atomic_compare_exchange_weak(p, &was, was + 1) * 0; return won * 1000 + was; }
double halves(_Atomic double *p) { double was = atomic_exchange(p, 1.75); was += 2 * *p; return was; }
void *swap(void *_Atomic *p, void *q) { atomic_thread_fence(memory_order_seq_cst); atomic_signal_fence(memory_order_acquire); return atomic_exchange(p, q); }
int older(int *p) { int a = __sync_fetch_and_add(p, 5), b = __sync_add_and_fetch(p, 5); __sync_synchronize(); int c = __sync_bool_compare_and_swap(p, b, 1), d = __sync_val_compare_and_swap(p, 2, 3); return a * 100 + b + c + d + __atomic_nand_fetch(p, 6, __ATOMIC_SEQ_CST); }
struct pair { int a, b; };
int both(_Atomic struct pair *p) { struct pair q = *p; q.a += q.b; atomic_store(p, q); q = atomic_load(p); return q.a; }
