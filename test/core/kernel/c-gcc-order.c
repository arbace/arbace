/* Two rules of gcc's order that ci, cgo and c2r share (doc/c/SPEC.md 13.3), each road's run held to gcc 15.2's own output, c-gcc-order.gcc
   (the same at -O0 and -O2): a fault in one is in ci's run too, so ci can't judge it. `narrow`: an operation computed in a narrower type; `long_one`: one of
   more than 256 operands, which arbace.c.reorder leaves to the checker's marks (the control narrow-marks: 4 for 103). `rewritten`: what gcc
   rewrites before it orders it (the control order-model: 5 for 104). Arbace's own. */
#include <stdio.h>

static volatile int vi; static volatile short vs; static volatile unsigned vu; static volatile long vl;
static volatile int zero;
static int g; static unsigned gu;

static void set (int v) { vi = vs = vu = vl = g = gu = v; }
static int f (void) { set (100); return 3; }
static long fl (void) { set (100); return 3; }
static unsigned fu (void) { set (100); return 3; }

/* the variable is read after the call where the sum is an int's, a short's or an unsigned's, before it where it is a long's */
static void narrow (void)
{
  int i; short s; unsigned u; long l;
  set (1); i = vi + fl (); printf ("%d ", i);
  set (1); i = vi * fl (); printf ("%d ", i);
  set (1); s = vs + f (); printf ("%d ", s);
  set (1); u = vu + fl (); printf ("%u ", u);
  set (1); l = (int) (vi + fl ()); printf ("%ld ", l);
  set (1); l = vi + fl (); printf ("%ld ", l);
  set (1); i = vl + fl (); printf ("%d\n", i);
}

static void rewritten (void)
{
  unsigned u; int i;
  set (1); u = gu + 1 + fu (); printf ("%u ", u);
  set (1); i = 500 - (g + f ()); printf ("%d ", i);
  set (1); i = f () - (g - 5); printf ("%d ", i);
  set (1); i = (f () + 1) * 2 + g; printf ("%d ", i);
  set (1); i = -g + f (); printf ("%d\n", i);
}

#define X4(e) e e e e
static void long_one (void)
{
  int i;
  set (1); i = vi + (fl () X4 (X4 (X4 (X4 (^ zero))))); printf ("%d\n", i);
}

int main (void) { narrow (); rewritten (); long_one (); return 0; }
