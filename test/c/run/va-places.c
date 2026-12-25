/* c-va-align-1224 (its reading's program): where each variadic argument lies in the overflow area, every register used up by named parameters
   first (6 integer, 8 double), so gcc's area and ci's hold the same arguments: the cursor (overflow_arg_area, the tag's word at 8) before each
   va_arg, as an offset from the area's start, and by how much it moves. A structure aligned at 16 of no size moves nothing. */
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
typedef __int128 i128;
struct ld { long double x; };
struct a16 { _Alignas(16) long a; long b; };
struct a32 { _Alignas(32) long a; char c[40]; };
struct a64 { _Alignas(64) int a; };
struct pk { char c; i128 x; } __attribute__((packed));
struct pka { char c; _Alignas(16) long x; } __attribute__((packed));     /* packed, a field aligned */
struct fpk { char c; i128 x __attribute__((packed)); };                  /* a field packed */
struct __attribute__((aligned(16))) t16 { long a; };                     /* the type's own attribute */
typedef struct { long a; } __attribute__((aligned(32))) t32;            /* attribute after the body: the struct's */
typedef struct { long a, b, c; } p24a __attribute__((aligned(32)));    /* the typedef's */
typedef int int16a __attribute__((aligned(16)));
typedef long v2 __attribute__((vector_size(16)));
typedef long v4 __attribute__((vector_size(32)));
typedef _Complex long double cld;
struct e { };
struct e16 { _Alignas(16) char c[0]; };
struct bf { i128 x : 3; long y; };                                      /* a bit-field of __int128 */
union ul { long double x; char c; };
static uintptr_t cur (va_list ap) { uintptr_t p; memcpy (&p, (char *) ap + 8, 8); return p; }
#define R(T) do { uintptr_t b = cur (ap); T v = va_arg (ap, T); (void) v; printf (" %s@%ld+%ld", #T, (long) (b - s), (long) (cur (ap) - b)); } while (0)
static __attribute__((noinline)) void f (const char *fmt, long i2, long i3, long i4, long i5, long i6,
                                        double d1, double d2, double d3, double d4, double d5, double d6, double d7, double d8, ...)
{
  va_list ap; va_start (ap, d8);
  uintptr_t s = cur (ap);
  printf ("%s:", fmt);
  for (const char *p = fmt; *p; p++) switch (*p) {
    case 'i': R (int); break;
    case 'L': R (long double); break;
    case 'q': R (i128); break;
    case 'l': R (struct ld); break;
    case 'a': R (struct a16); break;
    case 'b': R (struct a32); break;
    case 'c': R (struct a64); break;
    case 'k': R (struct pk); break;
    case 'K': R (struct pka); break;
    case 'F': R (struct fpk); break;
    case 't': R (struct t16); break;
    case 'T': R (t32); break;
    case 'S': R (p24a); break;
    case 'j': R (int16a); break;
    case 'v': R (v2); break;
    case 'V': R (v4); break;
    case 'C': R (cld); break;
    case 'e': R (struct e); break;
    case 'E': R (struct e16); break;
    case 'B': R (_BitInt(200)); break;
    case 'G': R (struct bf); break;
    case 'U': R (union ul); break;
  }
  va_end (ap);
  puts ("");
}
#define F(fmt, ...) f (fmt, 2, 3, 4, 5, 6, 1, 2, 3, 4, 5, 6, 7, 8, __VA_ARGS__)
int main (void)
{
  struct ld l = { 1 }; struct a16 a = { 1, 2 }; struct a32 b = { 3 }; struct a64 c = { 4 }; struct pk k = { 5, 6 };
  struct pka K = { 7, 8 }; struct fpk Fk = { 9, 10 }; struct t16 t = { 11 }; t32 T = { 12 }; p24a S = { 13 };
  int16a j = 14; v2 v = { 15, 16 }; v4 V = { 17 }; cld z = 1; struct e e; struct e16 E; _BitInt(200) B = 18;
  struct bf G = { 1, 2 }; union ul U = { 3 };
  printf ("sizes: pk %zu/%zu pka %zu/%zu fpk %zu/%zu t16 %zu/%zu t32 %zu/%zu p24a %zu/%zu e %zu e16 %zu/%zu bf %zu/%zu B %zu/%zu a32 %zu\n",
          sizeof k, _Alignof (struct pk), sizeof K, _Alignof (struct pka), sizeof Fk, _Alignof (struct fpk), sizeof t, _Alignof (struct t16),
          sizeof T, _Alignof (t32), sizeof S, _Alignof (p24a), sizeof e, sizeof E, _Alignof (struct e16), sizeof G, _Alignof (struct bf),
          sizeof B, _Alignof (_BitInt(200)), sizeof b);
  F ("iLiLi", 1, 1.0L, 2, 2.0L, 3);
  F ("iqiq", 1, (i128) 1, 2, (i128) 2);
  F ("ili", 1, l, 2);
  F ("iai", 1, a, 2);
  F ("ibi", 1, b, 2);
  F ("ici", 1, c, 2);
  F ("iciLi", 1, c, 2, 1.0L, 3);
  F ("iki", 1, k, 2);
  F ("iKi", 1, K, 2);
  F ("iFi", 1, Fk, 2);
  F ("iti", 1, t, 2);
  F ("iTi", 1, T, 2);
  F ("iSi", 1, S, 2);
  F ("iji", 1, j, 2);
  F ("ivi", 1, v, 2);
  F ("iVi", 1, V, 2);
  F ("iCi", 1, z, 2);
  F ("ieLi", 1, e, 1.0L, 2);
  F ("iELi", 1, E, 1.0L, 2);
  F ("iBi", 1, B, 2);
  F ("iGi", 1, G, 2);
  F ("iUi", 1, U, 2);
  return 0;
}
