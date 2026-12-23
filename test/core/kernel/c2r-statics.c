/* K2's c2r: read-only statics (Rust statics, SPEC §15.3) and a float converted to an integer (c2r_rt's f2i_*), the shapes
   whose run waited on rust-front's G2 and G4 (§15.5, closed); statics initialized to other statics' addresses, a chain of
   them written through, the middle ones named by initializers alone (pr97421-2),
   a static array decayed in another's initializer (builtin-prefetch-3); a block-scope static initialized by a string literal
   (pr88693) and by a static's address. */
#include <stdio.h>

static const int primes[6] = {2, 3, 5, 7, 11, 13};
static int scale = 3;
static double half = 0.5;
static unsigned char zeros[4];
static int cell;
int *one = &cell;
int **two = &one;
static int ***three = &two;
static int digits[3] = {7, 8, 9};
static int *first = digits;   /* an array decayed in an initializer: its first element's address */

static int to_int(double d) { return (int) d; }
static unsigned to_uint(float f) { return (unsigned) f; }
static int letters(int i) { static unsigned char u[5] = "vwxyz"; static int *c = &cell; return u[i] + *c; }

/* a block static set to the address of a static literal (C23) */
static int kept(void) { static int *p = &(static int){40}; return ++*p; }
int main(void) {
  int s = 0, i;
  for (i = 0; i < 6; i++) s += primes[i] * scale + zeros[i & 3];
  printf("s %d half %f int %d uint %u\n", s, half, to_int(-2.75), to_uint(3e9f));
  ***three = 6;   /* two and one named by initializers alone */
  ***three += 1;
  printf("cell %d digits %d %d\n", cell, first[1], first[2]);
  printf("letters %d %d\n", letters(0), letters(4));
  printf("%d", kept()); printf(" %d\n", kept());
  return s == 0;
}
