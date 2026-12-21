/* queue 886: GNU's complex integer arithmetic in the part type, each intermediate wrapped to it, as gcc does. gcc's
   c_common_type forms the operation's type from the parts without promoting a complex operand's part (default_conversion
   promotes integer types only), so _Complex unsigned char / _Complex unsigned char is computed in unsigned char and
   tree-complex.cc's expand_complex_div_wide wraps the ratio, the divisor and both numerators to it before each division;
   a real operand is promoted (_Complex unsigned char + 6 is _Complex int). ci's checker promoted the parts, so the
   operations ran in int: (250+13i)/(3+200i) gave 0 255 (gcc 0 0), (-30000+29999i)/(7-7i) in short -4285 0 (gcc 395 0),
   and a sum, difference or product of narrow parts kept the carry. The wide method's |c| < |d| is ABS_EXPR in the part
   type (the minimum its own absolute value) compared in the part type's signedness.
   Self-checking: status 0 when ci agrees with gcc 15.2's values (x86-64, worked out by its rules: the operations' type by
   c_common_type, each step wrapped; the division rows of uchar and short recorded by gcc at -O0 and -O2), 1..N the first
   check that failed, its line printed. */
#include <stdio.h>
#include <limits.h>

typedef _Complex unsigned char cuc;
typedef _Complex signed char csc;
typedef _Complex short cs;
typedef _Complex unsigned short cus;
typedef _Complex int ci;
typedef _Complex long long cll;

static int fails, n;
static void eq(const char *s, long long re, long long im, long long wre, long long wim) {
  n++;
  if (re != wre || im != wim) {
    printf("%d %s: %lld %lld, gcc %lld %lld\n", n, s, re, im, wre, wim);
    if (!fails) fails = n;
  }
}
static void is(const char *s, long long v, long long w) { eq(s, v, 0, w, 0); }
#define CHK(s, z, wre, wim) eq(s, (long long)__real__ (z), (long long)__imag__ (z), wre, wim)
#define KIND(z) _Generic((z), cuc: 1, csc: 2, cs: 3, cus: 4, ci: 5, default: 0)

__attribute__((noipa)) static void uchar_ops(cuc u, cuc v, cuc w) {
  CHK("uchar /", u / v, 0, 0);            /* im: (13*0 - 250) is 6 in unsigned char, 6/200 */
  CHK("uchar +", u + w, 4, 12);           /* 260, 268 wrapped */
  CHK("uchar -", u - w, 240, 14);         /* 13 - 255 */
  CHK("uchar *", u * w, 209, 136);        /* 2500 - 3315, 63750 + 130 */
  CHK("uchar neg", -u, 6, 243);
  CHK("uchar conj", ~u, 250, 243);
  is("uchar == ", u + w == 4 + 12i, 1);
  is("sizeof uchar /", sizeof (u / v), 2);
  is("_Generic uchar *", KIND(u * w), 1);
  CHK("uchar + int", u + 6, 256, 13);     /* a real operand promoted: _Complex int */
  is("sizeof uchar + int", sizeof (u + 6), 8);
  is("_Generic uchar + uchar scalar", KIND(u + (unsigned char)6), 5);
  CHK("stored", (cuc)(u / v), 0, 0);
  u /= v;
  CHK("uchar /=", u, 0, 0);
}

__attribute__((noipa)) static void short_ops(cs s, cs t, cs k, cs m) {
  CHK("short /", s / t, 395, 0);          /* re: (29999*-1 + -30000) is 5537 in short, 5537/14 */
  CHK("short +", s + s, 5536, -5538);     /* -60000, 59998 wrapped */
  CHK("short -", s - k, 25536, -25537);   /* -40000, 39999 */
  CHK("short *", s * m, -24464, 24461);   /* -90000, 89997 */
  is("sizeof short /", sizeof (s / t), 4);
  s /= t;
  CHK("short /=", s, 395, 0);
}

__attribute__((noipa)) static void narrow_div(csc a, csc b, cus p, cus q) {
  CHK("schar /", a / b, -28, 0);          /* ratio 1, div 2, (100 + 100) is -56 in signed char */
  CHK("ushort /", p / q, 0, 0);           /* im: (1*0 - 65535) is 1 in unsigned short, 1/3 */
}

__attribute__((noipa)) static void mixed(cuc x, csc y, cs s, cus us) {
  CHK("uchar + schar", x + y, 255, 255);  /* the unsigned of one width: -2 is 254 */
  is("_Generic uchar + schar", KIND(x + y), 1);
  CHK("short + ushort", s + us, 65535, 1);
  is("_Generic short + ushort", KIND(s + us), 4);
  is("_Generic uchar + short", KIND(x + s), 3); /* the wider */
}

/* the wide method's branch: |c| < |d| with ABS_EXPR in the part type, the minimum its own absolute value (negative) */
__attribute__((noipa)) static void div_min(ci x, ci y, ci z, cs sx, cs sy, cll lx, cll ly) {
  /* |INT_MIN| < 3: ratio INT_MIN/3, div INT_MIN*ratio + 3 (0 + 3) */
  CHK("int / (INT_MIN+3i)", x / y, -238609291, 238609293);
  /* |3| < |INT_MIN| false: ratio INT_MIN/3, div 3 */
  CHK("int / (3+INT_MINi)", x / z, 238609297, 238609294);
  CHK("short / (SHRT_MIN+3i)", sx / sy, -3637, 3639);
  CHK("llong / (LLONG_MIN+3i)", lx / ly, -1024819115206086197LL, 1024819115206086199LL);
}

int main(void) {
  uchar_ops(250 + 13i, 3 + 200i, 10 + 255i);
  short_ops(-30000 + 29999i, 7 - 7i, 10000 - 10000i, 3);
  narrow_div(100 + 100i, 1 + 1i, 65535 + 1i, 2 + 3i);
  mixed(1 + 1i, -2 - 2i, -1, 1i);
  div_min(7 + 5i, INT_MIN + 3i, 3 + INT_MIN * 1i, 7 + 5i, SHRT_MIN + 3i, 7 + 5i, LLONG_MIN + 3i);
  printf("%d checks, %d failed first\n", n, fails);
  return fails;
}
