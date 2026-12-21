/* Queue 887's fix round (the non-author review's finding 4, its probes r6 and r7): ++ and -- of a complex integer, GNU C's (gcc's
   build_unary_op: the real part's ++ or --, the imaginary part kept), as ci's builder computes them (incdec: the value plus a
   complex 1 or -1 at its own type, each part wrapping), prefix and postfix, a prefix's value used, through a pointer too.
   A postfix's value is not used: ci's builder gives a complex postfix's value as the new one (incdec saves the place's
   address, a complex value's node kind :m, arbace/c/build.ae), gcc and C the old, as c2r's Rust prints it (887's fix round:
   `_Complex int i = 1i, a = i++;` ci's __real__ a 1, gcc's 0; ci's bug, reported, outside c2r).
   c2r-run: equal
   Arbace's own, EPL-1.0. */
#include <stdio.h>

typedef _Complex unsigned char cuc;
typedef _Complex signed char csc;

int main(void) {
  cuc u = 255 + 1i;
  u++;
  printf("uchar %d %d\n", __real__ u, __imag__ u);
  --u;
  printf("uchar %d %d\n", __real__ u, __imag__ u);
  csc s = -128 + 7i;
  cuc w = 0;
  s--;
  printf("schar %d %d\n", __real__ s, __imag__ s);
  _Complex int i = 0 + 1i;
  i++;
  _Complex int b = ++i;
  printf("int %d %d %d %d\n", __real__ b, __real__ i, __imag__ i, __imag__ b);
  i--;
  _Complex int d = --i;
  printf("int %d %d %d\n", __real__ d, __real__ i, __imag__ d);
  _Complex unsigned long long l[2] = { 18446744073709551615ULL + 3i, 5 };
  _Complex unsigned long long *p = l;
  (*p)++;
  ++p[1];
  printf("ullong %llu %llu %llu %llu\n", __real__ l[0], __imag__ l[0], __real__ l[1], __imag__ l[1]);
  _Complex double z = 1.5 + 2i;
  z++;
  --z;
  --z;
  printf("double %g %g\n", __real__ z, __imag__ z);
  w--;
  printf("uchar %d %d\n", __real__ w, __imag__ w);
  return 0;
}
