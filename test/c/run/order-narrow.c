/* gcc's order of the operands of an operation computed in a narrower type (c-order-narrow-1224; doc/c/SPEC.md 13.3): `int i = g + fl ()`, g an
   int and fl a long's function, is computed as an int's sum, so that g, of the sum's own type, is read after the call. Every call of f, fl, fs,
   fuc sets the variables, 1 before, to 100 and gives 3: a row is 103, 300, 0 or 103 where the variable is read last, 4, 3, 1 or 3 where first.
   The answers are gcc 15.2's at -O0 and -O2. Controls: narrow-marks (the checker's marks not read: ci, and through the raising cgo and c2r) and
   late-mark (cstruct's :c.late not written: cgo, c2r). */
#include <stdio.h>

static int g, k = 1, z, a[4]; static long gl; static short sh; static unsigned gu; static signed char gc; static unsigned char uc;
static unsigned short us; static _Bool gb; static __int128 gq; static int *p = &g;
static struct s { int x; short y; } T;
static struct { unsigned f : 5, n : 12; int m : 20; unsigned long w : 40; } B;

static void set (int v) { g = gl = sh = gu = gc = uc = us = gq = T.x = T.y = a[1] = v; gb = v > 1; }
static long fl (void) { set (100); return 3; }
static int f (void) { set (100); return 3; }
static short fs (void) { set (100); return 3; }
static unsigned char fuc (void) { set (100); return 3; }
static _Bool fb (void) { set (100); return 1; }

static long as_long (long x) { return x; }
static long as_int (int x) { return x; }
static long as_short (short x) { return x; }
static int ret_int (void) { return g + fl (); }
static short ret_short (void) { return sh + f (); }
static long ret_long (void) { return g + fl (); }

static int row;
static void say (long v) { printf ("%s%ld", row++ % 10 ? " " : row > 1 ? "\n" : "", v); }
/* the value of an expression stored in a T, by an assignment; and an assignment itself, its object R */
#define V(T, ...) do { set (1); T v_; v_ = __VA_ARGS__; say (v_); } while (0)
#define S(R, ...) do { set (1); __VA_ARGS__; say (R); } while (0)

/* each operation as by assignment, the variable of the target's width; the last three: no width of it, a -, a wider target */
static void targets (void)
{
  V (int, g + fl ()); V (int, g * fl ()); V (int, g & fl ()); V (int, g | fl ()); V (int, g ^ fl ()); V (short, sh + f ()); V (unsigned, g + fl ());
  V (char, gc + f ()); V (short, us + f ()); V (unsigned short, sh + f ()); V (char, uc + f ()); V (int, gq + fl ()); V (long, gl + (__int128) fl ());
  V (int, g + (__int128) fl ()); V (int, gl + fl ()); V (char, gl + fl ()); V (int, g + (long) f ()); V (int, sh + fl ()); V (int, g - fl ()); V (long, g + fl ());
}

/* a cast computes it narrower before gcc folds it, each cast by itself */
static void casts (void)
{
  V (long, (int) (g + fl ())); V (long, (short) (sh + f ())); V (long, (short) (int) (g + fl ())); V (short, (int) (g + fl ())); V (long, (unsigned) (g + fl ()));
  V (long, (char) (sh + f ())); V (long, (int) (gl + fl ())); V (int, (long) g + f ()); V (int, (unsigned) g + fl ()); V (long, (unsigned) g + f ());
  V (long, (int) gu + f ()); V (int, (long) (int) gu + fl ()); V (int, (short) g + fl ()); V (short, (short) g + f ()); V (int, (int) gl + fl ()); V (long, (long) g + f ());
}

/* a function's result and argument, a place of each kind, an initializer */
static void places (void)
{
  V (long, ret_int ()); V (long, ret_short ()); V (long, ret_long ()); V (long, as_int (g + fl ())); V (long, as_short (sh + f ())); V (long, as_long (g + fl ()));
  S (a[0], a[0] = g + fl ()); S (*p, *p = g + fl ()); S (T.y, T.y = sh + f ()); S (sh, sh = sh + f ()); S (g, g += fl ()); S (a[0], a[0] = 5; a[0] += g + fl ());
  S (B.f, B.f = uc + f ()); S (B.f, B.f = g + fl ()); S (B.n, B.n = us + f ()); S (B.n, B.n = uc + f ()); S (B.m, B.m = g + fl ()); S (B.w, B.w = gl + (__int128) fl ());
  S (B.w, B.w = g + fl ()); S (T.x, T = (struct s) { g + fl () }); S (a[0], int b[2] = { g + fl () }; a[0] = b[0]); S (T.y, struct s q = { .y = sh + f () }; T = q);
  S (a[0], int b[3] = { 1, [2] = g + fl () }; a[0] = b[2]); V (int, (int[]) { 7, g + fl () }[1]); V (double, g + fl ()); V (double, (int) (g + fl ()));
}

/* what the conversion passes to reach the sum, and what it does not */
static void ways (void)
{
  V (int, k ? g + fl () : 7); V (int, !k ? 7L : g + fl ()); V (int, -(g + fl ())); V (int, ~(g + fl ())); V (int, (g + fl ()) + 2L); V (int, 2L + (g + fl ()));
  V (int, 500L - (g + fl ())); V (int, (g + fl ()) & 0xffffL); V (int, (g + fl ()) + gu); V (int, (0, g + fl ())); V (int, ({ g + fl (); })); V (unsigned, (g + fl ()) << 1);
  V (int, (g + fl ()) >> 0); V (int, g + (long) (g + f ())); V (int, (g * fl ()) * 2L); V (int, (uc + fuc ()) & 63);
  V (int, (g + fl ()) << 1); V (int, (g + fl ()) >> 1); V (int, (g + fl ()) * 2L); V (int, (g + fl ()) / 2); V (int, ({ z++; g + fl (); })); V (int, (gl = g + fl ()));
  V (int, (int) ({ g + fl (); })); V (int, g + fl () + 0.0); V (int, T.x + fl ()); V (int, a[1] + fl ());
}

/* & | ^ of one narrower type, and a comparison of narrower types of one sign, are computed there whatever takes them */
static void same (void)
{
  V (int, sh & fs ()); V (int, sh | fs ()); V (long, sh ^ fs ()); V (int, uc & fuc ()); V (int, sh & (short) f ()); V (long, g | (long) f ()); V (int, (long) g & (long) f ());
  V (int, uc & fs ()); V (int, sh | fuc ()); V (int, us & fs ()); V (int, sh + fs ()); V (int, sh | f ()); V (long, g + (long) f ());
  V (int, sh == fs ()); V (int, uc < fuc ()); V (int, g < (long) f ()); V (int, sh < (signed char) f ()); V (int, gb < fb ()); V (int, uc < fs ()); V (int, gu < (unsigned long) f ());
}

/* a conversion to the type itself, a pointer as a long, _Bools; a bit-field wider than an int in the right operand (order-narrow-ci.c: what c2r prints not) */
static double d;
static double fd (void) { set (100); d = 100; return 3; }
static int *fp (void) { p = a + 1; return a + 1; }
static unsigned fu (void) { set (100); return 3; }
static void forms (void)
{
  d = 1; V (int, (double) d + fd ()); d = 1; V (int, (float) d + fd ()); p = a; V (int, (long) p == (long) fp ()); p = a; V (int, (char *) p == (char *) fp ());
  V (int, gb ^ fb ()); V (int, gb & fb ());
  B.w = 7; V (int, g + (B.w & fu ())); V (int, g + (B.w << fu ())); V (unsigned short, us + (B.w + fu ())); V (unsigned short, us ^ (B.w ^ fu ()));
  V (unsigned char, (int) uc + (B.w + fu ())); V (long, g + (B.w & fu ())); V (long, gl + (B.w & fu ()));
}

int main (void)
{
  targets (); casts (); places (); ways (); same (); forms ();
  putchar ('\n');
  return 0;
}
