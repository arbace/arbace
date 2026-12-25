/* inline's kinds: C's with an extern declaration, a static one, gnu_inline's extern inline beside the function's own definition, always_inline
   (cgo-alias-1224): c2r's Rust named the function c twice. gcc 15.2's lines, -O0 and -O2 alike. Control inline-twice (c2r_faults). */
#include <stdio.h>
inline int a (void) { return 1; } extern inline int a (void);
static inline int b (void) { return 2; }
extern inline __attribute__ ((gnu_inline)) int c (void) { return 3; }
int c (void) { return 4; }
inline __attribute__ ((always_inline)) static int d (void) { return 5; }
int main (void)
{
  int (*p) (void) = c;
  printf ("%d %d %d %d %d\n", a (), b (), c (), d (), p ());
  return 0;
}
