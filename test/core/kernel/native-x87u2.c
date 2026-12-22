/* CR12-P72 (cr12-x87u-1222, BACKEND-PILOT.md §23.9): x87's unsupported encodings (values 2 to 6), the pseudo-denormal (7),
   1.0 and +inf through + - * /, the conversions to long, unsigned long, __int128 (libgcc's __fixxfti), _Float128
   (__extendxftf2) and _Float16 (__truncxfhf2), and !x and (_Bool)x, each with its flags. native-x87u2.out is gcc 15.2's run
   at -O0 on x86-64 (the queue's data/x87u, answers-amd64.txt, its comment line left out) less its lflag and ulflag lines,
   which this build prints for gcc alone (-DRV_GCC): the flags of the conversions to long and unsigned long are item 476's.
   __fixxfti is x87 arithmetic of its own (an unsupported encoding 8000000000000000 in both words, +inf 0, FE_INVALID; 1.0
   FE_INEXACT, from its high word's conversion); __extendxftf2 and __truncxfhf2 read the bits as they stand, the integer bit
   unread (crt's qunraw); a truth test of an unsupported encoding raises FE_INVALID. A C program built without musl
   (CI_NO_MUSL=1 bin/ci nodes) into native-x87u2.nodes, raised into native-x87u2.core (arbace.kernel.cstruct/flat-text,
   unit name native-x87u2). The program as given (review rv12's probe), its two flag lines gcc's alone: */
/* cr12-x87u-1222's probe for main (gcc 15.2, x86-64, -O0): x87's unsupported encodings (as x87u.c's values 2 to 6, with
   value 7, the pseudo-denormal, and 0, 1.0, as controls) through the operations x87u.c does not reach: + - * / with 1.0
   (the x87's arithmetic), the conversions to long and unsigned long (fistp, gcc's sequence), to __int128 (libgcc's __fixxfti),
   to _Float128 (libgcc's __extendxftf2) and to _Float16 (libgcc's __truncxfhf2), and to bool and through !x (a compare with 0).
   Each result's bits and FE_INVALID/FE_INEXACT printed. Build for gcc with -DRV_GCC; for ci as is. */
#ifdef RV_GCC
#include <fenv.h>
#include <unistd.h>
static long __syscall3(long n, long a, long b, long c) { (void)n; return write((int)a, (void *)b, (unsigned long)c); }
#else
long __syscall3(long, long, long, long);
int feclearexcept(int);
int fetestexcept(int);
#endif
static void say(const char *tag, int i, unsigned long v) {
  char b[64]; int k = 0;
  while (*tag) b[k++] = *tag++;
  b[k++] = ' '; b[k++] = "0123456789abcdef"[i >> 4]; b[k++] = "0123456789abcdef"[i & 15]; b[k++] = ' ';
  for (int s = 60; s >= 0; s -= 4) b[k++] = "0123456789abcdef"[(v >> s) & 15];
  b[k++] = '\n';
  __syscall3(1, 1, (long)b, k);
}
#ifdef RV_GCC
#define FLAG(t, i, f) say(t, i, f)
#else
#define FLAG(t, i, f) ((void)(f))
#endif
union L { long double l; unsigned long m[2]; };
union Q { _Float128 q; unsigned long m[2]; };
union H { _Float16 h; unsigned short u; };
static volatile unsigned long vm[][2] = {
  { 0x8000000000000000ul, 0x3fff },  /* 0: 1.0 */
  { 0x8000000000000000ul, 0x7fff },  /* 1: +inf */
  { 0x0000000000000000ul, 0x7fff },  /* 2: pseudo-infinity */
  { 0x4000000000000123ul, 0x7fff },  /* 3: pseudo-NaN (quiet bit 1) */
  { 0x0000000000000001ul, 0x7fff },  /* 4: pseudo-NaN (quiet bit 0) */
  { 0x4000000000000000ul, 0x3fff },  /* 5: unnormal */
  { 0x0000000000000000ul, 0x1234 },  /* 6: pseudo-zero */
  { 0x8000000000000000ul, 0x0000 },  /* 7: pseudo-denormal */
  { 0x8000000000000000ul, 0x407f },  /* 8: 2^128 (c-byval-1222: __int128's low word's 2^63 subtracted inexactly) */
  { 0xfffffffffffffffful, 0xfffe },  /* 9: -LDBL_MAX */
};
static long double ld(int i) { union L u; u.m[0] = vm[i][0]; u.m[1] = vm[i][1]; return u.l; }
static void wide(const char *tag, int i, long double r, int f) { union L u; u.l = r; say(tag, i, u.m[0]); say(tag, i, (u.m[1] & 0xffff) | (unsigned long)f << 32); }
int main(void) {
  int n = sizeof vm / sizeof vm[0];
  for (int i = 0; i < n; i++) {
    long double x = ld(i), one = 1.0L;
    feclearexcept(63); long double r = x + one; wide("add", i, r, fetestexcept(33));
    feclearexcept(63); r = one - x; wide("sub", i, r, fetestexcept(33));
    feclearexcept(63); r = x * one; wide("mul", i, r, fetestexcept(33));
    feclearexcept(63); r = one / x; wide("div", i, r, fetestexcept(33));
    feclearexcept(63); long l = (long)x; say("long", i, (unsigned long)l); FLAG("lflag", i, fetestexcept(33));
    feclearexcept(63); unsigned long ul = (unsigned long)x; say("ulong", i, ul); FLAG("ulflag", i, fetestexcept(33));
    feclearexcept(63); __int128 t = (__int128)x; say("i128", i, (unsigned long)(t >> 64)); say("i128", i, (unsigned long)t); say("tflag", i, fetestexcept(33));
    feclearexcept(63); union Q q; q.q = (_Float128)x; say("f128", i, q.m[1]); say("f128", i, q.m[0]); say("qflag", i, fetestexcept(33));
    feclearexcept(63); union H h; h.h = (_Float16)x; say("f16", i, h.u); say("hflag", i, fetestexcept(33));
    feclearexcept(63); int bz = !x; int bb = (_Bool)x; say("not", i, (unsigned long)(bz | bb << 4)); say("nflag", i, fetestexcept(33));
  }
  return 0;
}
