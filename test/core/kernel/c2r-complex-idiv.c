/* A division of GNU's complex integers (queue 864, round 15; 818-D2's refusal left), as ci's builder divides them (icarith:
   gcc's wide method, expand_complex_div_wide, with integer division): with a, b the dividend's parts and c, d the
   divisor's, when |c| < |d| ratio = c/d, div = c*ratio + d, re = (a*ratio + b)/div, im = (b*ratio - a)/div, else ratio =
   d/c, div = d*ratio + c, re = (b*ratio + a)/div, im = (b - a*ratio)/div; each intermediate computed in 64 bits and wrapped
   to the part type, the division in its signedness. Signed and unsigned parts, narrow ones wrapping, both branches, and a
   compound assignment. Queue 886: the part type of two narrow complex operands their own (gcc's c_common_type, no
   promotion), so the uchar and short lines are gcc 15.2's (0 0 and 395 0, data/864p2); |c| and |d| ABS_EXPR in the part
   type, the minimum its own, compared in its signedness (the min lines). */
#include <stdio.h>
#include <limits.h>

static _Complex int cdiv(_Complex int x, _Complex int y) { return x / y; }

int main(void) {
  _Complex int a = 7 + 3i, b = 1 + 2i;
  _Complex int q = cdiv(a, b);
  printf("int %d %d\n", __real__ q, __imag__ q);
  q = cdiv(a, 3 + 1i);
  printf("int %d %d\n", __real__ q, __imag__ q);
  q = cdiv(-100 + 57i, -4 - 9i);
  printf("int %d %d\n", __real__ q, __imag__ q);
  q = cdiv(2147483647 + 5i, 2 + 3i);
  printf("int %d %d\n", __real__ q, __imag__ q);
  q = cdiv(9 + 4i, 2 + 2i);
  printf("int %d %d\n", __real__ q, __imag__ q);
  q = cdiv(9 + 4i, -3);
  printf("int %d %d\n", __real__ q, __imag__ q);
  q = cdiv(9 + 4i, 2i);
  printf("int %d %d\n", __real__ q, __imag__ q);
  _Complex unsigned int u = 4000000000u + 7i, v = 3 + 5i;
  u /= v;
  printf("uint %u %u\n", __real__ u, __imag__ u);
  _Complex signed char c = 100 + 90i, e = -7 + 5i;
  _Complex signed char r = c / e;
  printf("schar %d %d\n", __real__ r, __imag__ r);
  _Complex unsigned char uc = 250 + 13i, ue = 3 + 200i;
  uc = uc / ue;
  printf("uchar %u %u\n", __real__ uc, __imag__ uc);
  _Complex long long l = 9000000000000LL - 12345i, m = -77 + 1000000i;
  _Complex long long n = l / m;
  printf("llong %lld %lld\n", __real__ n, __imag__ n);
  _Complex short s = -30000 + 29999i, t = 7 - 7i;
  s /= t;
  printf("short %d %d\n", __real__ s, __imag__ s);
  _Complex signed char sa = 100 + 100i, sb = 1 + 1i;
  printf("schar %d %d\n", __real__ (sa / sb), __imag__ (sa / sb));
  _Complex unsigned short ua = 65535 + 1i, ub = 2 + 3i;
  printf("ushort %d %d\n", __real__ (ua / ub), __imag__ (ua / ub));
  q = cdiv(7 + 5i, INT_MIN + 3i);
  printf("int min %d %d\n", __real__ q, __imag__ q);
  q = cdiv(7 + 5i, 3 + INT_MIN * 1i);
  printf("int min %d %d\n", __real__ q, __imag__ q);
  _Complex short sm = 7 + 5i, sn = SHRT_MIN + 3i;
  sm /= sn;
  printf("short min %d %d\n", __real__ sm, __imag__ sm);
  _Complex long long lm = 7 + 5i, ln = LLONG_MIN + 3i;
  lm /= ln;
  printf("llong min %lld %lld\n", __real__ lm, __imag__ lm);
  return 0;
}
