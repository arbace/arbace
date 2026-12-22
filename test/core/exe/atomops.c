/* c-atomics-1222 (doc/core/BACKEND-PILOT.md §31): every atomic operation of C on every size, on one thread: gcc's __atomic_ and
   __sync_ builtins, the generic forms, _Atomic objects' reads, writes, compound assignments, ++ and --. A line a group,
   atomops.out gcc 15.2.0's output; ci, the core's evaluator and an executable of either ISA give the same. */
#include <stdio.h>
#include <string.h>
#include <stdatomic.h>

#define OPS(T, F, A, B) do { \
  T o = (T) A, e = (T) B, r = 0; \
  printf(#T ":"); \
  __atomic_store_n(&o, (T) A, __ATOMIC_SEQ_CST); printf(" " F, __atomic_load_n(&o, __ATOMIC_SEQ_CST)); \
  __atomic_store_n(&o, (T) B, __ATOMIC_RELEASE); printf(" " F, __atomic_load_n(&o, __ATOMIC_ACQUIRE)); \
  __atomic_store_n(&o, (T) A, __ATOMIC_RELAXED); printf(" " F, __atomic_load_n(&o, __ATOMIC_RELAXED)); \
  printf(" " F, __atomic_exchange_n(&o, (T) B, __ATOMIC_ACQ_REL)); printf(" " F, o); \
  printf(" " F, __atomic_fetch_add(&o, (T) A, __ATOMIC_SEQ_CST)); printf(" " F, __atomic_add_fetch(&o, (T) A, __ATOMIC_RELAXED)); \
  printf(" " F, __atomic_fetch_sub(&o, (T) B, __ATOMIC_SEQ_CST)); printf(" " F, __atomic_sub_fetch(&o, (T) A, __ATOMIC_RELEASE)); \
  printf(" " F, __atomic_fetch_and(&o, (T) A, __ATOMIC_SEQ_CST)); printf(" " F, __atomic_and_fetch(&o, (T) 0x75, __ATOMIC_ACQUIRE)); \
  printf(" " F, __atomic_fetch_or(&o, (T) B, __ATOMIC_SEQ_CST)); printf(" " F, __atomic_or_fetch(&o, (T) 0x80, __ATOMIC_SEQ_CST)); \
  printf(" " F, __atomic_fetch_xor(&o, (T) A, __ATOMIC_SEQ_CST)); printf(" " F, __atomic_xor_fetch(&o, (T) -1, __ATOMIC_SEQ_CST)); \
  printf(" " F, __atomic_fetch_nand(&o, (T) A, __ATOMIC_SEQ_CST)); printf(" " F, __atomic_nand_fetch(&o, (T) B, __ATOMIC_SEQ_CST)); \
  printf("\n  cas:"); \
  o = (T) A; e = (T) B; \
  printf(" %d", __atomic_compare_exchange_n(&o, &e, (T) 5, 0, __ATOMIC_SEQ_CST, __ATOMIC_RELAXED)); printf(" " F " " F, o, e); \
  printf(" %d", __atomic_compare_exchange_n(&o, &e, (T) 5, 0, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE)); printf(" " F " " F, o, e); \
  e = (T) A; r = (T) 5; \
  printf(" %d", __atomic_compare_exchange(&o, &r, &e, 0, 5, 5)); printf(" " F, o); \
  __atomic_exchange(&o, &r, &e, 5); printf(" " F " " F, o, e); __atomic_load(&o, &e, 5); __atomic_store(&o, &r, 5); printf(" " F " " F, o, e); \
  printf("\n  sync:"); \
  o = (T) A; \
  printf(" " F, __sync_fetch_and_add(&o, (T) B)); printf(" " F, __sync_sub_and_fetch(&o, (T) 3)); printf(" " F, __sync_fetch_and_nand(&o, (T) B)); \
  printf(" %d", __sync_bool_compare_and_swap(&o, o, (T) 9)); printf(" " F, __sync_val_compare_and_swap(&o, (T) 8, (T) 7)); \
  printf(" " F, __sync_val_compare_and_swap(&o, (T) 9, (T) A)); printf(" " F, o); \
  printf(" " F, __sync_lock_test_and_set(&o, (T) 1)); printf(" " F, o); __sync_lock_release(&o); printf(" " F "\n", o); \
} while (0)

#define OBJ(T, F, A, B) do { \
  static _Atomic T g = (T) A; _Atomic T l[3] = { (T) A, (T) B }; struct { char c; _Atomic T m; } s = { 1, (T) B }; _Atomic T *p = l + 1; T v; \
  printf("_Atomic " #T ":"); \
  v = g; printf(" " F, v); v = (g = (T) B); printf(" " F " " F, v, g); v = g += (T) A; printf(" " F " " F, v, g); \
  v = *p -= 1; printf(" " F " " F, v, l[1]); v = s.m *= 3; printf(" " F " " F, v, s.m); v = p[-1] /= 2; printf(" " F, v); \
  v = g++; printf(" " F " " F, v, g); v = ++s.m; printf(" " F " " F, v, s.m); v = (*p)--; printf(" " F " " F, v, *p); v = --*p; printf(" " F " " F, v, *p); \
  v = l[0] = (T) B; p[1] = (T) A; l[2] += l[0]; printf(" " F " " F " " F "\n", v, l[0], p[1]); \
} while (0)

struct two { int a, b; };
struct three { long a, b, c; };
struct flags { _Alignas(8) char c[8]; };
enum e { E0, E1, E2 };

static int calls;
static _Atomic int *at(_Atomic int *p) { calls++; return p; }

int main(void) {
  OPS(signed char, "%d", -100, 77); OPS(unsigned char, "%u", 200, 99); OPS(short, "%d", -30000, 12345); OPS(unsigned short, "%u", 60000, 9999);
  OPS(int, "%d", -2000000000, 1234567890); OPS(unsigned, "%u", 4000000000u, 77); OPS(long, "%ld", -9000000000000000000L, 1234567890123L);
  OPS(unsigned long, "%lu", 18000000000000000000ul, 5000000000ul);
  OBJ(signed char, "%d", -100, 77); OBJ(unsigned char, "%u", 200, 99); OBJ(short, "%d", -30000, 12345); OBJ(unsigned short, "%u", 60000, 9999);
  OBJ(int, "%d", -2000, 12345); OBJ(unsigned, "%u", 4000000000u, 77); OBJ(long, "%ld", -9000000000000L, 1234567890123L);
  OBJ(unsigned long, "%lu", 18000000000000000000ul, 5000000000ul); OBJ(float, "%g", 1.5, -7.25); OBJ(double, "%g", 1e300, 0.1);

  _Atomic int i = 0x1234; i &= 0xff0; printf("%x", i); i |= 0xf; printf(" %x", i); i ^= -1; printf(" %x", i); i <<= 3; printf(" %x", i); i >>= 1; printf(" %x", i); i %= 1000;
  printf(" %d", i); i = 7; i += 2.75; printf(" %d", i); *at(&i) += 5; *at(&i) *= 2; (*at(&i))++; printf(" %d %d\n", i, calls);
  _Atomic _Bool b = 0; _Bool ob = b++; printf("%d %d", ob, b); ob = b++; printf(" %d %d", ob, b); ob = --b; printf(" %d %d", ob, b); b |= 4; printf(" %d", b); b ^= 1; printf(" %d", b); b += 7; printf(" %d\n", b);
  int arr[8] = { 0, 1, 2, 3, 4, 5, 6, 7 }; int *_Atomic q = arr; q++; printf("%d", *q); q += 4; printf(" %d", *q); q -= 2; printf(" %d", *--q); int *was = q--; printf(" %d %d", *was, *q);
  int *raw = arr; __atomic_fetch_add(&raw, 3 * sizeof(int), 5); printf(" %d\n", *raw);
  _Atomic enum e en = E1; en++; printf("%d", en); en = E0; printf(" %d\n", en);
  _Atomic(struct flags) st = { "abcdefg" }; struct flags t = st; printf("%s", t.c); t.c[0] = 'z'; st = t; t = atomic_load(&st); printf(" %s", t.c);
  struct flags want = t, neu = { "changed" }; printf(" %d", atomic_compare_exchange_strong(&st, &want, neu)); printf(" %d", atomic_compare_exchange_strong(&st, &want, t)); printf(" %s\n", want.c);
  double d = 2.5, d2 = 9, d3; __atomic_exchange(&d, &d2, &d3, 5); printf("%g %g\n", d, d3);
  atomic_flag f = ATOMIC_FLAG_INIT; printf("%d", atomic_flag_test_and_set(&f)); printf(" %d", atomic_flag_test_and_set(&f)); atomic_flag_clear(&f); printf(" %d", atomic_flag_test_and_set(&f));
  int word = 0x01020300; printf(" %d", __atomic_test_and_set(&word, 5)); printf(" %x", word); __atomic_clear((char *) &word + 3, 3); printf(" %x\n", word);
  atomic_int k; atomic_init(&k, 41); printf("%d", atomic_fetch_add(&k, 1)); atomic_store_explicit(&k, 43, memory_order_release); printf(" %d", atomic_load_explicit(&k, memory_order_consume));
  int ex = 43; while (!atomic_compare_exchange_weak(&k, &ex, 44)); printf(" %d", atomic_exchange(&k, 45)); atomic_thread_fence(memory_order_seq_cst); atomic_signal_fence(memory_order_acq_rel); __sync_synchronize();
  printf(" %d %d\n", k, atomic_is_lock_free(&k));
  return 0;
}
