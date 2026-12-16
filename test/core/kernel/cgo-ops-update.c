/* CR4b's operation coverage, places (doc/core/SPEC.md §11.3, §14; queue task 669), a program of bin/core-kernel cgo-sample: its
   run must equal ci's. Every compound assignment (+= -= *= /= %= <<= >>= &= |= ^=) on every integer width and on float and
   double, each a statement and a value; pre and post ++ and -- as values on every width; pointers to elements of 1, 2, 4 and 8
   bytes and to a struct stepped by ++, --, += and -= (the step is the pointee's size), offset, subtracted and indexed; updates
   through Go locals, array elements, struct members, bit-fields and crt memory (a pointer, a static); loads and stores of every
   scalar type. Narrow results wrap by conversion (modular, gcc's and ci's). */
#include <stdio.h>

/* each compound assignment on a fresh copy of x, as a statement and as a value; shifts of a non-negative value */
#define UPD(NAME, T, F)                                                                                                     \
  static T NAME(T x, T y, int sh) {                                                                                        \
    T a, r;                                                                                                                \
    a = x; a += y; printf(#NAME " += " F, a);                                                                              \
    a = x; a -= y; printf(" -= " F, a);                                                                                    \
    a = x; a *= y; printf(" *= " F, a);                                                                                    \
    a = x; a /= y; printf(" /= " F, a);                                                                                    \
    a = x; a %= y; printf(" %%= " F, a);                                                                                   \
    a = x & 0x3f; a <<= sh; printf(" <<= " F, a);                                                                          \
    a = x; a >>= sh; printf(" >>= " F, a);                                                                                 \
    a = x; a &= y; printf(" &= " F, a);                                                                                    \
    a = x; a |= y; printf(" |= " F, a);                                                                                    \
    a = x; a ^= y; printf(" ^= " F "\n", a);                                                                               \
    a = x; r = (a += y); printf(#NAME " values " F " " F, r, a);                                                           \
    r = (a *= 3); printf(" " F, r);                                                                                        \
    a &= 0x7f; r = (a <<= 1); printf(" " F, r);                                                                                     \
    r = (a %= 5); printf(" " F, r);                                                                                        \
    r = a++; printf(" post++ " F " " F, r, a);                                                                             \
    r = a--; printf(" post-- " F " " F, r, a);                                                                             \
    r = ++a; printf(" pre++ " F " " F, r, a);                                                                              \
    r = --a; printf(" pre-- " F " " F "\n", r, a);                                                                         \
    a++; ++a; a--; --a; --a;                                                                                               \
    return a;                                                                                                              \
  }

UPD(upd_schar, signed char, "%d")
UPD(upd_uchar, unsigned char, "%d")
UPD(upd_short, short, "%d")
UPD(upd_ushort, unsigned short, "%d")
UPD(upd_int, int, "%d")
UPD(upd_uint, unsigned, "%u")
UPD(upd_long, long, "%ld")
UPD(upd_ulong, unsigned long, "%lu")

#define FUPD(NAME, T)                                                                                                       \
  static T NAME(T x, T y) {                                                                                                \
    T a = x, r;                                                                                                            \
    a += y; printf(#NAME " %a", (double)a);                                                                                \
    a -= y * 2; printf(" %a", (double)a);                                                                                  \
    a *= y; printf(" %a", (double)a);                                                                                      \
    a /= y; printf(" %a", (double)a);                                                                                      \
    r = a++; printf(" %a %a", (double)r, (double)a);                                                                       \
    r = a--; printf(" %a %a", (double)r, (double)a);                                                                       \
    r = ++a; printf(" %a", (double)r);                                                                                     \
    r = --a; printf(" %a", (double)r);                                                                                     \
    r = (a += 0.1f); printf(" %a\n", (double)r);                                                                           \
    a++; --a;                                                                                                              \
    return a;                                                                                                              \
  }

FUPD(upd_float, float)
FUPD(upd_double, double)

struct rec { int a; long b; short c; };

static char cs[16];
static short ss[16];
static int is[16];
static long ls[16];
static struct rec rs[8];

/* pointers to elements of every size: ++ -- += -= as statements and values, offsets, differences, indexing */
#define PTR(NAME, T, ARR)                                                                                                   \
  static long NAME(int k) {                                                                                                \
    T *p = ARR, *q;                                                                                                        \
    p++; ++p; p += k; p -= 1; p--; --p;                                                                                    \
    printf(#NAME " %ld", (long)(p - ARR));                                                                                 \
    q = p++; printf(" %ld %ld", (long)(q - ARR), (long)(p - ARR));                                                         \
    q = ++p; printf(" %ld", (long)(q - ARR));                                                                              \
    q = p--; printf(" %ld %ld", (long)(q - ARR), (long)(p - ARR));                                                         \
    q = --p; printf(" %ld", (long)(q - ARR));                                                                              \
    q = (p += 3); printf(" %ld", (long)(q - ARR));                                                                         \
    q = (p -= 2); printf(" %ld", (long)(q - ARR));                                                                         \
    q = p + k; printf(" %ld", (long)(q - p));                                                                              \
    q = q - 1; printf(" %ld", (long)(q - ARR));                                                                            \
    printf(" bytes %ld cmp %d %d %d\n", (long)((char *)q - (char *)p), q > p, q <= p, q != p);                             \
    return (long)(q - ARR) + (long)(&ARR[k] - ARR);                                                                        \
  }

PTR(ptr_char, char, cs)
PTR(ptr_short, short, ss)
PTR(ptr_int, int, is)
PTR(ptr_long, long, ls)
PTR(ptr_rec, struct rec, rs)

/* updates through crt memory: a pointer's pointee, an element, a member, a static */
static int counter;

static void through(int *p, struct rec *r, long *l) {
  *p += 5; *p <<= 2; (*p)++; --*p; p[1] -= 7; p[2] *= p[1];
  r->a += 3; r->b -= 100; r->c |= 0x100; r[1].b = r->b * 2; (r + 1)->c ^= 3;
  *l = 1L << 40; *l /= -3; l[1] = *l % 1000;
  counter += 10; counter--; ++counter;
  int v = (*p += 1) + r->a++ + counter++;
  printf("through %d %d %d %d %ld %d %ld %d %ld %ld %d %d\n", p[0], p[1], p[2], r->a, r->b, r->c, r[1].b, r[1].c, l[0], l[1],
         counter, v);
}

/* updates of Go values: array elements, struct members, bit-fields, an array in a struct */
struct bits { unsigned lo : 3; int mid : 5; unsigned long wide : 20; char tag; short arr[3]; };
/* a bit-field of gcc's 40-bit type: a Go field, its arithmetic only where it wraps as gcc's (a compound + and a conversion) */
struct wide { unsigned lo : 3; unsigned long w : 40; };

static unsigned long wide_bits(unsigned long k) {
  struct wide x = { 5, 0xffffffffffUL };
  x.w += k; x.lo++;
  printf("wide_bits %lu %u\n", (unsigned long)x.w, x.lo);
  return x.w;
}

static int go_values(int k) {
  int a[5] = { 1, 2, 3, 4, 5 };
  struct bits b = { 5, -3, 0xfffffUL, 'x', { 10, 20, 30 } };
  a[k] += 10; a[k + 1] <<= 3; a[0]--; ++a[1]; a[4] %= 3;
  int old = a[2]++;
  b.lo += 4; b.mid -= 20; b.wide += 2; b.tag++; b.arr[k] *= -2; b.arr[2] >>= 1;
  b.lo++; b.mid--;
  printf("go_values %d %d %d %d %d %d | %u %d %lu %d %d %d %d\n", a[0], a[1], a[2], a[3], a[4], old, b.lo, b.mid,
         (unsigned long)b.wide, b.tag, b.arr[0], b.arr[1], b.arr[2]);
  return a[k] + b.mid;
}

/* a load and a store of every scalar type */
static double scalars(_Bool t, signed char c, unsigned char uc, short s, unsigned short us, int i, unsigned u, long l,
                      unsigned long ul, float f, double d) {
  _Bool t2; signed char c2; unsigned char uc2; short s2; unsigned short us2; int i2; unsigned u2; long l2; unsigned long ul2;
  float f2; double d2; char *p2;
  t2 = !t; c2 = c; uc2 = uc; s2 = s; us2 = us; i2 = i; u2 = u; l2 = l; ul2 = ul; f2 = f; d2 = d; p2 = cs + 1;
  t2 = i; c2 = i; uc2 = i; s2 = l; us2 = l; u2 = l; i2 = ul; f2 = d; d2 = f2;
  printf("scalars %d %d %d %d %d %d %u %ld %lu %a %a %ld\n", t2, c2, uc2, s2, us2, i2, u2, l2, ul2, (double)f2, d2,
         (long)(p2 - cs));
  return d2 + f2 + i2;
}

int main(void) {
  long acc = 0;
  acc += upd_schar(100, 50, 2);
  acc += upd_schar(-100, -3, 1);
  acc += upd_uchar(200, 100, 3);
  acc += upd_short(30000, 7000, 4);
  acc += upd_ushort(65000, 1000, 5);
  acc += upd_int(2000000000, 300000000, 7);
  acc += upd_int(-7, 2, 1);
  acc += upd_uint(4000000000u, 500000000u, 9);
  acc += upd_long(-9000000000000000000L, -3L, 11);
  acc += (long)upd_ulong(18000000000000000000UL, 999UL, 13);
  printf("acc %ld\n", acc);
  printf("f %a d %a\n", (double)upd_float(1.5f, 0.25f), upd_double(-2.0, 0.1));
  acc = ptr_char(3) + ptr_short(3) + ptr_int(4) + ptr_long(2) + ptr_rec(1);
  printf("ptr acc %ld\n", acc);
  through(is, rs, ls);
  through(is + 3, rs + 2, ls + 4);
  printf("go_values %d %d\n", go_values(1), go_values(2));
  printf("wide_bits %lu\n", wide_bits(3));
  printf("scalars %a\n", scalars(1, -5, 250, -300, 60000, -70000, 3000000000u, -1L, 1UL << 50, 0.3f, 1.0 / 3));
  return 0;
}
