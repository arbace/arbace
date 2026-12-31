/* The order of the operands of an operation whose value an assignment cuts to a narrower type (doc/c/SPEC.md §13.3, small-c2-1231): a product behind a comma is not
   computed in the narrower type and reads its variable first, `short v = (f (), us * f ())`; a complement goes into a difference and into a conditional's arms,
   `short v = ~l ^ (us - f ())` calls f before it reads us; and an arm keeps the narrower type's order where the conditional goes into a temporary. A read that `(x | y) & y`
   absorbs is the kept one's. A mask by a constant and a comparison
   made wider, `i ^ (long) (f () & 15)`, `(long) i | (f () == 3)`, are no widened value any more: i is read first. Among them rows where none of it holds. Each row's value is gcc's (15.2, -O0 and -O2 alike). The fault order-cut. Checks itself. Arbace's own. */
int printf (const char *, ...);
/* the second value where signed types wrap: -fno-strict-overflow, the program run with -DWRAPS */
#ifdef WRAPS
#define W(a, b) (b)
#else
#define W(a, b) (a)
#endif
static unsigned short us; static short s, c; static int i, n, bad; static unsigned u; static long l;
static void state (int k) { us = s = i = u = l = k; }
static int f (void) { n++; state (3 * n + 2); return n; }
static unsigned g (void) { return f (); }
static short h (void) { return f (); }
static int say (int x) { return x; }
static void start (void) { n = 0; c = 1; state (2); }
static void row (int r, long v, long want) { if (v != want) { bad = 1; printf ("%d %ld\n", r, v); } }
int main (void)
{
  { start (); short v = (f (), us * f ()); row (0, v, 10); }
  { start (); unsigned short v = (f (), s * f ()); row (1, v, 10); }
  { start (); short v = c ? (f (), us * f ()) : s; row (2, v, 10); }
  { start (); short v = (f (), (us * f ()) << 1); row (3, v, 20); }
  { start (); short v = (f (), (long) us * f ()); row (4, v, 10); }
  { start (); short v = (0, us * f ()); row (5, v, 5); }
  { start (); short v = (f (), i ? us * f () : 1); row (6, v, 16); }
  { start (); short v = (f (), us * f () + 1); row (7, v, 17); }
  { start (); int v = (f (), us * f ()); row (8, v, 10); }
  { start (); int v = (short) (f (), us * f ()); row (9, v, 16); }
  { start (); short v = ~l ^ (us - f ()); row (10, v, W (-2, -5)); }
  { start (); short v = ~l ^ (c ? us - f () : 1); row (11, v, W (-2, -5)); }
  { start (); unsigned short v = ~l ^ (us - f ()); row (12, v, 65531); }
  { start (); unsigned short v = ~l ^ (c ? us - f () : 1); row (13, v, 65534); }
  { start (); unsigned char v = ~l ^ (c ? us - f () : s); row (14, v, 254); }
  { start (); int v = ~l ^ (us - f ()); row (15, v, W (-5, -2)); }
  { start (); int v = (short) (~l ^ (us - f ())); row (16, v, W (-4, -7)); }
  { start (); short v = ~i ^ (int) (u - g ()); row (17, v, -2); }
  { start (); int v = ~i ^ (int) (u - g ()); row (18, v, -5); }
  { start (); int v = ~i ^ (c ? u - g () : 1); row (19, v, -2); }
  { start (); short v = ~l ^ (1 + (us - f ())); row (20, v, W (-1, -8)); }
  { start (); short v = ~l ^ (s + (us - f ())); row (21, v, -4); }
  { start (); short v = ~l ^ (us + f ()); row (22, v, -4); }
  { start (); short v = ~l ^ (c ? us + f () : 1); row (23, v, -4); }
  { start (); unsigned short v = ~i ^ (c ? us + f () : us); row (24, v, 65532); }
  { start (); short v = ~l ^ (c ? (i ? us + f () : us - f ()) : 2); row (25, v, -4); }
  { start (); unsigned short v = (~((f () << (i & 3))) ^ (g () ? (us - f ()) : (h () & h ()))); row (26, v, 65525); }
  { start (); short v = (say (c * h ()), (us * f ())); row (27, v, 10); }
  { start (); int v = (s | us) & (f (), s); row (28, v, 5); }
  { start (); int v = (s & us) | (f (), s); row (29, v, 5); }
  { start (); int v = (s & us) & (f (), s); row (30, v, 5); }
  { start (); int v = s & (f (), (s | us)); row (31, v, 5); }
  { start (); int v = (f () * 0 + s) | (s | us); row (32, v, 5); }
  { start (); short v = (s | us) & (f (), us); row (33, v, 5); }
  { start (); long v = i ^ (long) (f () & 15); row (34, v, 3); }
  { start (); long v = (long) i | (f () == 3); row (35, v, 2); }
  { start (); long v = (long) i | !f (); row (36, v, 2); }
  { start (); long v = u ^ (unsigned long) (g () & 15); row (37, v, 3); }
  { start (); long v = (long) i ^ (f () && 1); row (38, v, 4); }
  { start (); long v = i ^ (long) (f () & -16); row (39, v, 5); }
  { start (); long v = i ^ (long) (f () | 1); row (40, v, 4); }
  { start (); int v = i ^ (long) (f () & 15); row (41, v, 4); }
  return bad;
}
