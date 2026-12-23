/* ci-run verdict: exit 0. <stdatomic.h>'s generic functions (C23 7.17): each on every standard integer type, _Bool, float, double and an
   8-byte structure, with a constant and a variable memory order; the result's type and value, wrapping, an operand evaluated once,
   atomic_flag, the fences, volatile and const objects. atomic_fetch_add of an atomic pointer adds bytes, as gcc's does. The text is
   gcc 15.2.0's, -O0 and -O2, C11 and C23. */
#include <stdatomic.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stdarg.h>
/* every line printed, against gcc's */
static char got[4096]; static size_t len;
static int put(const char *f, ...) { va_list a; va_start(a, f); len += vsnprintf(got + len, sizeof got - len, f, a); va_end(a); return 0; }
#define TY(x) _Generic((x), _Bool: "bool", char: "char", signed char: "schar", unsigned char: "uchar", short: "short", unsigned short: "ushort", int: "int", unsigned: "uint", long: "long", unsigned long: "ulong", long long: "llong", unsigned long long: "ullong", float: "float", double: "double", int *: "int*", struct s3: "s3", default: "other")
struct s3 { short a, b, c, d; };
static int evals; static _Atomic int garr[4]; static _Atomic int *next(void) { return &garr[evals++]; }
#define T(NAME, V1, V2) do { _Atomic NAME a; atomic_init(&a, (V1)); volatile memory_order o = memory_order_seq_cst; memory_order r = memory_order_relaxed; \
  NAME e = (V2), l = atomic_load(&a); int c1 = atomic_compare_exchange_strong(&a, &e, (V2)); int e1 = e == (NAME)(V1); int c2 = atomic_compare_exchange_strong_explicit(&a, &e, (V2), memory_order_acq_rel, memory_order_acquire); \
  NAME x = atomic_exchange_explicit(&a, (V1), o); atomic_store_explicit(&a, (V2), memory_order_release); NAME y = atomic_exchange(&a, (V1)); atomic_store(&a, (V2)); \
  put("%s %s %s: %d %d %d %d %d %d %d %d\n", #NAME, TY(atomic_load(&a)), TY(atomic_exchange(&a, (V2))), l == (NAME)(V1), c1, e1, c2, x == (NAME)(V2), y == (NAME)(V2), atomic_load_explicit(&a, r) == (NAME)(V2), atomic_load_explicit(&a, o) == (NAME)(V2)); } while (0)
#define I(NAME, V1, V2) do { _Atomic NAME a = (V1); volatile memory_order o = memory_order_relaxed; long long q[11]; \
  q[0] = atomic_fetch_add(&a, (V2)); q[1] = atomic_fetch_sub_explicit(&a, 1, memory_order_acquire); q[2] = atomic_fetch_or(&a, 0x15); q[3] = atomic_fetch_xor_explicit(&a, (V2), o); q[4] = atomic_fetch_and(&a, (V1)); \
  q[5] = a; q[6] = a++; q[7] = --a; q[8] = a += 300; q[9] = a -= (V2); q[10] = a ^= -1; put("%s %s:", #NAME, TY(atomic_fetch_add(&a, 1))); for (int i = 0; i < 11; i++) put(" %lld", q[i]); put("\n"); } while (0)
static const char want[] =
  "_Bool bool bool: 1 0 1 1 1 1 1 1\n"
  "char char char: 1 0 1 1 1 1 1 1\n"
  "signed char schar schar: 1 0 1 1 1 1 1 1\n"
  "unsigned char uchar uchar: 1 0 1 1 1 1 1 1\n"
  "short short short: 1 0 1 1 1 1 1 1\n"
  "unsigned short ushort ushort: 1 0 1 1 1 1 1 1\n"
  "int int int: 1 0 1 1 1 1 1 1\n"
  "unsigned uint uint: 1 0 1 1 1 1 1 1\n"
  "long long long: 1 0 1 1 1 1 1 1\n"
  "unsigned long long ullong ullong: 1 0 1 1 1 1 1 1\n"
  "float float float: 1 0 1 1 1 1 1 1\n"
  "double double double: 1 0 1 1 1 1 1 1\n"
  "char char: 100 -56 -57 -41 -77 32 32 32 76 -24 23\n"
  "signed char schar: 100 -56 -57 -41 -77 32 32 32 76 -24 23\n"
  "unsigned char uchar: 200 44 43 63 91 72 72 72 116 16 239\n"
  "short short: 32000 -32536 -32537 -32521 -31969 256 256 256 556 -444 443\n"
  "unsigned short ushort: 65000 464 463 479 567 32 32 32 332 64868 667\n"
  "int int: 2000000000 -294967296 -294967297 -294967297 -1721846785 286560256 286560256 286560256 286560556 -1713439444 1713439443\n"
  "unsigned uint: 4000000000 705032704 705032703 705032703 295648255 731136 731136 731136 731436 3295698732 999268563\n"
  "long long: -5 2 1 21 18 18 18 18 318 311 -312\n"
  "unsigned long ulong: -9223372036854775808 0 -1 -1 9223372036854775807 0 0 0 300 -9223372036854775508 9223372036854775507\n"
  "long long llong: 77 -22 -23 -3 96 64 64 64 364 463 -464\n"
  "bool 6 1 0\n"
  "1\n"
  "ptr 0 4 int*\n"
  "0 1\n"
  "struct 3 1 7 9 s3 8 8\n"
  "evals 4 3 4 5 0\n"
  "flag 0 1 0 0 0 0 bool\n"
  "8 10 12 lf 1 1 1 kd short 4\n"
  "conv 7 4464 4464 40000\n"
  "12\n"
  "lock-free\n";
int main(void) {
  T(_Bool, 1, 0); T(char, 5, -3); T(signed char, 5, -3); T(unsigned char, 250, 3); T(short, -5, 9); T(unsigned short, 65535, 9); T(int, 1 << 30, -7); T(unsigned, ~0u, 7); T(long, 1L << 40, -1); T(unsigned long long, ~0ull, 2); T(float, 1.5f, -2.5f); T(double, 1e300, 0.5);
  I(char, 100, 100); I(signed char, 100, 100); I(unsigned char, 200, 100); I(short, 32000, 1000); I(unsigned short, 65000, 1000); I(int, 2000000000, 2000000000); I(unsigned, 4000000000u, 1000000000u); I(long, -5, 7); I(unsigned long, 1ul << 63, 1ul << 63); I(long long, 77, -99);
  { _Atomic _Bool b = 0; put("bool %d %d %d\n", atomic_fetch_or(&(atomic_int){6}, 1), b |= 4, atomic_exchange(&b, 0)); b++; put("%d\n", (int) b); }
  { int v[8] = {0}; int *_Atomic p = v; int *q = atomic_fetch_add(&p, 4); put("ptr %d %d %s\n", (int)(q - v), (int)((char *) atomic_load(&p) - (char *) v), TY(atomic_load(&p))); p = v; p += 2; p++; int *w = v + 3; put("%d %d\n", (int)(p - v), atomic_compare_exchange_strong(&p, &w, v)); }
  { _Atomic struct s3 s; atomic_init(&s, ((struct s3){1, 2, 3, 0})); struct s3 g = atomic_load(&s), n = {4, 5, 6, 0}, x = atomic_exchange(&s, n); int ok = atomic_compare_exchange_strong(&s, &n, ((struct s3){7, 8, 9, 0})); g.a += x.b; x = atomic_load_explicit(&s, memory_order_acquire); put("struct %d %d %d %d %s %d %d\n", g.a, ok, x.a, x.c, TY(atomic_load(&s)), (int) sizeof s, (int) _Alignof (_Atomic struct s3)); }
  { atomic_store(next(), 3); atomic_fetch_add(next(), 4); int e = 0; atomic_compare_exchange_strong(next(), &e, 5); int l = atomic_load(next()); put("evals %d %d %d %d %d\n", evals, garr[0], garr[1], garr[2], l); }
  { atomic_flag f = ATOMIC_FLAG_INIT; static atomic_flag sf = ATOMIC_FLAG_INIT; volatile memory_order o = memory_order_acquire; int a = atomic_flag_test_and_set(&f), b = atomic_flag_test_and_set_explicit(&f, o); atomic_flag_clear(&f); int c = atomic_flag_test_and_set_explicit(&f, memory_order_acquire); atomic_flag_clear_explicit(&f, memory_order_release); volatile atomic_flag vf = ATOMIC_FLAG_INIT; put("flag %d %d %d %d %d %d %s\n", a, b, c, atomic_flag_test_and_set(&f), atomic_flag_test_and_set(&sf), atomic_flag_test_and_set(&vf), TY(atomic_flag_test_and_set(&f))); }
  { atomic_int i = 3; volatile atomic_long vl = 9; const atomic_int ci = 12; volatile memory_order o = memory_order_seq_cst; atomic_thread_fence(memory_order_acquire); atomic_signal_fence(o); atomic_thread_fence(o); int e = 3; while (!atomic_compare_exchange_weak(&i, &e, 4)) e = 3; e = 4; while (!atomic_compare_exchange_weak_explicit(&i, &e, 8, memory_order_acq_rel, memory_order_relaxed)) e = 4; atomic_fetch_add(&vl, 1);
    put("%d %ld %d lf %d %d %d kd %s %d\n", (int) i, (long) vl, atomic_load(&ci), atomic_is_lock_free(&i), atomic_is_lock_free(&vl), (int) sizeof (atomic_is_lock_free(&i)), TY(kill_dependency((short) 3)), (int) sizeof (memory_order)); }
  { atomic_int a = 1; short s = 7; atomic_store(&a, s); atomic_int b = 40000; atomic_ushort u; atomic_init(&u, 70000); put("conv %d %d %d %d\n", atomic_load(&a), atomic_exchange(&u, -1), u, atomic_fetch_and(&b, 0xff0f)); atomic_int *p = &a; int desired = 5; atomic_store(p, desired + *p); put("%d\n", *p); }
#if ATOMIC_INT_LOCK_FREE == 2 && ATOMIC_BOOL_LOCK_FREE && ATOMIC_POINTER_LOCK_FREE == 2 && defined ATOMIC_LLONG_LOCK_FREE
  put("lock-free\n");
#endif
  return strcmp(got, want) != 0;
}
