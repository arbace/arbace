/* ci-run verdict: exit 0. <stdatomic.h> (C23 7.17): the atomic types, the lock-free macros and the memory orders (the
   operations: atomic-generic.c). Each macro's value, size and signedness and each type's size, alignment and signedness; the
   status is the count of those that differ. The values are gcc 15.2.0's with its own headers (README). */
#include <stdatomic.h>
static int bad;
#define M(X, V, S, G) bad += (long long) (X) != (V) || sizeof (X) != (S) || ((__typeof__ (X)) -1 < 0) != (G);
#define T(N, S, A, G) bad += sizeof (N) != (S) || _Alignof (N) != (A) || ((__typeof__ ((N) 0)) -1 < 0) != (G);
int main(void) {
  M (ATOMIC_BOOL_LOCK_FREE, 2, 4, 1) M (ATOMIC_CHAR_LOCK_FREE, 2, 4, 1) M (ATOMIC_CHAR8_T_LOCK_FREE, 2, 4, 1)
  M (ATOMIC_CHAR16_T_LOCK_FREE, 2, 4, 1) M (ATOMIC_CHAR32_T_LOCK_FREE, 2, 4, 1) M (ATOMIC_WCHAR_T_LOCK_FREE, 2, 4, 1)
  M (ATOMIC_SHORT_LOCK_FREE, 2, 4, 1) M (ATOMIC_INT_LOCK_FREE, 2, 4, 1) M (ATOMIC_LONG_LOCK_FREE, 2, 4, 1)
  M (ATOMIC_LLONG_LOCK_FREE, 2, 4, 1) M (ATOMIC_POINTER_LOCK_FREE, 2, 4, 1) M (__STDC_VERSION_STDATOMIC_H__, 202311, 8, 1)
  M (kill_dependency(4), 4, 4, 1) M (memory_order_relaxed, 0, 4, 1) M (memory_order_consume, 1, 4, 1)
  M (memory_order_acquire, 2, 4, 1) M (memory_order_release, 3, 4, 1) M (memory_order_acq_rel, 4, 4, 1)
  M (memory_order_seq_cst, 5, 4, 1) T (atomic_bool, 1, 1, 0) T (atomic_char, 1, 1, 1) T (atomic_schar, 1, 1, 1)
  T (atomic_uchar, 1, 1, 0) T (atomic_short, 2, 2, 1) T (atomic_ushort, 2, 2, 0) T (atomic_int, 4, 4, 1) T (atomic_uint, 4, 4, 0)
  T (atomic_long, 8, 8, 1) T (atomic_ulong, 8, 8, 0) T (atomic_llong, 8, 8, 1) T (atomic_ullong, 8, 8, 0)
  T (atomic_char8_t, 1, 1, 0) T (atomic_char16_t, 2, 2, 0) T (atomic_char32_t, 4, 4, 0) T (atomic_wchar_t, 4, 4, 1)
  T (atomic_intptr_t, 8, 8, 1) T (atomic_uintptr_t, 8, 8, 0) T (atomic_size_t, 8, 8, 0) T (atomic_ptrdiff_t, 8, 8, 1)
  T (atomic_intmax_t, 8, 8, 1) T (atomic_uintmax_t, 8, 8, 0) T (atomic_int_least8_t, 1, 1, 1) T (atomic_uint_least8_t, 1, 1, 0)
  T (atomic_int_least16_t, 2, 2, 1) T (atomic_uint_least16_t, 2, 2, 0) T (atomic_int_least32_t, 4, 4, 1)
  T (atomic_uint_least32_t, 4, 4, 0) T (atomic_int_least64_t, 8, 8, 1) T (atomic_uint_least64_t, 8, 8, 0)
  T (atomic_int_fast8_t, 1, 1, 1) T (atomic_uint_fast8_t, 1, 1, 0) T (atomic_int_fast16_t, 4, 4, 1)
  T (atomic_uint_fast16_t, 4, 4, 0) T (atomic_int_fast32_t, 4, 4, 1) T (atomic_uint_fast32_t, 4, 4, 0)
  T (atomic_int_fast64_t, 8, 8, 1) T (atomic_uint_fast64_t, 8, 8, 0) T (memory_order, 4, 4, 0)
  return bad;
}
