/* one object under two names (cgo-alias-1224): an alias of an object, of an array, a structure, a static, a weak one, an alias of an alias, another type's,
   a static alias, an asm label's, and functions' beside. cgo made x a Go variable of its own and lost `y++`. gcc 15.2's lines, -O0 and -O2 alike.
   Control alias-var (cgo_faults): the objects as Go variables again. */
#include <stdio.h>

int x = 5; extern int y __attribute__ ((alias ("x")));
static int t[4] = { 1, 2, 3, 4 }; extern int u[4] __attribute__ ((alias ("t")));
struct s { int a; short b; long c; } st = { 1, 2, 3 }; extern struct s sa __attribute__ ((alias ("st")));
static long l = 7; extern long l1 __attribute__ ((alias ("l"))), l2 __attribute__ ((weak, alias ("l")));
double d = 1.5; extern double wd __attribute__ ((weak, alias ("d")));
int ch = 1; extern int ch1 __attribute__ ((alias ("ch"))); extern int ch2 __attribute__ ((alias ("ch1")));
int raw = 0x01020304; extern unsigned char bytes[4] __attribute__ ((alias ("raw")));
const int ci = 9; extern const int ci1 __attribute__ ((alias ("ci")));
static int si; static int sj __attribute__ ((alias ("si")));
volatile int lb = 3; extern volatile int lb1 __asm__ ("lb");

int fn (int v) { return v + x; } extern int fn1 (int) __attribute__ ((alias ("fn"))); 
static int fs (void) { return ++y; } static int fs1 (void) __attribute__ ((alias ("fs")));
static void label (void) { lb1 = 8; printf ("%d %d\n", lb, lb1); } /* cgo's: the machine */
int main (void)
{
  y++; printf ("%d %d\n", x, y); x += 10; printf ("%d %d %d\n", x, y, &x == &y);
  u[1] = 9; t[2] = 8; printf ("%d %d %d\n", t[1], u[2], &t[3] == &u[3]);
  sa.b = 20; st.c = 30; printf ("%d %ld\n", st.b, sa.c); struct s q = sa; sa = (struct s) { 4, 5, 6 }; printf ("%d %d %d\n", q.b, st.a, st.b);
  l1 = 70; l2++; printf ("%ld %ld %ld\n", l, l1, l2); wd *= 2; printf ("%g %g\n", d, wd);
  ch2 = 6; ch1++; printf ("%d %d %d\n", ch, ch1, ch2); bytes[0] = 7; raw += 256; printf ("%x %d\n", raw, bytes[1]);
  printf ("%d %d\n", ci1, ci); sj = 3; si++; printf ("%d %d\n", si, sj);
  label ();
  printf ("%d %d %d %d\n", fn1 (1), fs1 (), fn1 == fn, x);
  return 0;
}
