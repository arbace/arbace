/* ci-run verdict: exit 0. Item 226's fix round (F4): every reader of a declaration's or a type's attributes takes C23's [[...]]
   only as gcc 15.2 does (arbace.c.check's attr-items): an unprefixed packed or aligned, or clang's, is ignored, gnu:: is GNU's.
   sizeof 8, 8 and 5; _Alignof 4 and 64; an unprefixed weak ignored (a strong definition, called). */
#include <stdio.h>
struct [[packed]] a { char c; int i; };
struct [[clang::packed]] b { char c; int i; };
struct [[gnu::packed]] c { char c; int i; };
[[aligned (64)]] int x;
[[gnu::aligned (64)]] int y;
[[weak]] int w (void) { return 3; }
int main (void) {
  printf ("%zu %zu %zu %zu %zu %d\n", sizeof (struct a), sizeof (struct b), sizeof (struct c), _Alignof (x), _Alignof (y), w ());
  return !(sizeof (struct a) == 8 && sizeof (struct b) == 8 && sizeof (struct c) == 5 && _Alignof (x) == 4 && _Alignof (y) == 64 && w () == 3);
}
