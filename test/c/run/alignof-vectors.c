/* ci-run verdict: exit 0. C's _Alignof of a type is at most the target's largest alignment, 16 on x86-64, but where the program
   aligned the type itself; GNU's __alignof__ is the type's own, a vector's of 32 bytes 32 (gcc's min_align_of_type; c-reads-1224: ci
   gave 32 for both, the forms telling the two apart no more). The numbers are gcc 15.2's own run's, by -O0 and -O2. Checks itself. */
#include <stdio.h>
#include <stdalign.h>
typedef float V8 __attribute__((vector_size (32)));
typedef int V16 __attribute__((vector_size (64)));
typedef short V2 __attribute__((vector_size (2)));
typedef V8 AV __attribute__((aligned (32)));
struct D { char c; V8 v; };
struct N { struct { V8 q; } a; };
struct E { V8 v __attribute__((aligned (64))); };
struct T { AV v; };
struct R { V8 v; } __attribute__((aligned (32)));
union U { V8 a; int b; };
V8 gv;

static int bad;
#define ROW(T, std, gnu) do { if (_Alignof (T) != std || alignof (T) != std || __alignof__ (T) != gnu || __alignof (T) != gnu) { \
    printf ("%s: %zu %zu, not %d %d\n", #T, _Alignof (T), __alignof__ (T), std, gnu); bad = 1; } } while (0)
_Static_assert (_Alignof (V8) == 16 && __alignof__ (V8) == 32);
/* a member declaration without a declarator declares nothing but for a structure or union without a tag; ci laid each out as a member */
typedef int I;
struct M { int; I; long double; const long; struct Q { int z; }; char c, d; int; };
_Static_assert (sizeof (struct M) == 2 && sizeof (struct { int; struct { char x, y; }; char z; }) == 3);

int main (void) {
  ROW (V8, 16, 32); ROW (V16, 16, 64); ROW (V2, 2, 2); ROW (AV, 32, 32); ROW (struct D, 16, 32); ROW (struct N, 16, 32);
  ROW (struct E, 64, 64); ROW (struct T, 32, 32); ROW (struct R, 32, 32); ROW (union U, 16, 32); ROW (V8[2], 16, 32); ROW (const V8, 16, 32);
  ROW (struct { V8 a[2]; int x; }, 16, 32); ROW (struct __attribute__((packed)) { V8 a; }, 1, 1); ROW (typeof (gv), 16, 32);
  ROW (long double, 16, 16); ROW (_Complex double, 8, 8); ROW (__int128, 16, 16); ROW (V8 *, 8, 8);
  if (__alignof__ (gv) != 32 || sizeof (struct D) != 64) { printf ("gv %zu, D %zu\n", __alignof__ (gv), sizeof (struct D)); bad = 1; }
  if (!bad) puts ("alignof-vectors: ok");
  return bad;
}
