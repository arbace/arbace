/* The order of the operands where one is a compound assignment (doc/c/SPEC.md §13.3; small-check-1230): gcc's parser keeps the value of `sold += buy (1)` first where it has an
   effect, and takes it out in front of the whole operation: buy is called, then the other operand is evaluated, a variable read or a call, then the place and the store in their
   turn (`ask` tells what sold is by then). The last rows begin with no such evaluation: `=`, `++`, a value of no effect. A volatile variable's go by the rule of one operation
   (arbace.c.build's hoisted-form?). Each row: the value, the calls in their order, sold after it, and gcc's (15.2, -O0 and -O2 alike). Checks itself. Arbace's own, EPL-1.0. */
int printf (const char *, ...);
static int till, sold, row[4], hall[60], *seat, *stand, spare, n, bad;
static long safe; static double part, half; static _Complex double wave; static volatile int bell; static struct { int pad; int n : 9; } desk;
static void open (void) { till = 100; sold = 7; row[0] = 3; row[1] = 4; row[2] = 5; row[3] = 6; seat = stand = hall + 9; spare = 0; n = 0; safe = 8; part = 50; half = 2; wave = 60; bell = 90; desk.n = 11; }
static void turn (int k) { n = n * 10 + k; till += 10 * k; seat += k; stand += k; part += 5 * k; wave += 4 * k; bell += 3 * k; }
static int buy (int k) { turn (k); return 2 + k; }
static int ask (int k) { turn (k); return sold & 3; }
static void held (int r, long v, long want, int calls, int after) { if (v != want || n != calls || sold != after) { bad = 1; printf ("%d: %ld %d %d, not %ld %d %d\n", r, v, n, sold, want, calls, after); } }
static void r0 (void)
{
  { open (); long v = till - (sold += buy (1)); held (0, v, 100, 1, 10); }
  { open (); long v = till / (sold -= buy (1)); held (1, v, 27, 1, 4); }
  { open (); long v = till << (sold |= buy (1)); held (2, v, 14080, 1, 7); }
  { open (); long v = till < (sold *= buy (1)); held (3, v, 0, 1, 21); }
  { open (); long v = till - (sold += (buy (1), 2)); held (4, v, 101, 1, 9); }
  { open (); long v = till - (sold += (long) buy (1) + 1); held (5, v, 99, 1, 11); }
}
static void r1 (void)
{
  { open (); long v = till - (int) (safe += buy (1)); held (6, v, 99, 1, 7); }
  { open (); long v = till - (row[1] += buy (1)) * 2; held (7, v, 96, 1, 7); }
  { open (); long v = till + 1 - (desk.n += buy (1)); held (8, v, 97, 1, 7); }
  { open (); long v = till - (row[ask (2)] += buy (1)); held (9, v, 101, 12, 7); }
  { open (); long v = till - (*(ask (2), &sold) += buy (1)); held (10, v, 100, 12, 10); }
  { open (); long v = ask (2) - (sold += buy (1)); held (11, v, -7, 12, 10); }
}
static void r2 (void)
{
  { open (); long v = ask (2) + (sold += buy (1)); held (12, v, 13, 12, 10); }
  { open (); long v = (sold += buy (1)) - ask (2); held (13, v, 8, 12, 10); }
  { open (); long v = ask (3) - (row[ask (2)] += buy (1)); held (14, v, -6, 132, 7); }
  { open (); long v = till - (sold += buy (1)) - (row[1] += ask (2)); held (15, v, 113, 12, 10); }
  { open (); long v = till - (row[1] += ask (2)) - (sold += buy (1)); held (16, v, 113, 21, 10); }
  { open (); long v = till - (sold += (row[1] += buy (1)) + ask (2)); held (17, v, 113, 12, 17); }
}
static void r3 (void)
{
  { open (); long v = till - (row[(sold += buy (1)) & 3] += ask (2)); held (18, v, 112, 21, 10); }
  { open (); long v = till - ({ sold += buy (1); }); held (19, v, 100, 1, 10); }
  { open (); long v = till - (spare ? sold : (sold += buy (1)) + till); held (20, v, -20, 1, 10); }
  { open (); long v = till - (sold %= spare ? ask (2) : buy (1)); held (21, v, 109, 1, 1); }
  { open (); long v = seat - (sold += buy (1)) - hall; held (22, v, 0, 1, 10); }
  { open (); long v = seat[(sold += buy (1))]; held (23, v, 40, 1, 10); }
}
static void r4 (void)
{
  { open (); long v = seat - (stand += buy (1)); held (24, v, -3, 1, 7); }
  { open (); long v = (int) (part - (sold += buy (1))); held (25, v, 45, 1, 10); }
  { open (); long v = (int) (part - (half += buy (1))); held (26, v, 50, 1, 7); }
  { open (); long v = (int) __real__ (wave - (sold += buy (1))); held (27, v, 54, 1, 10); }
  { open (); long v = bell - (sold += buy (1)); held (28, v, 83, 1, 10); }
  { open (); long v = bell / (sold += buy (1)); held (29, v, 9, 1, 10); }
}
static void r5 (void)
{
  { open (); long v = bell < (row[1] <<= buy (1)); held (30, v, 0, 1, 7); }
  { open (); long v = till - (bell += buy (1)); held (31, v, 14, 1, 7); }
  { open (); long v = till - (sold = buy (1)); held (32, v, 97, 1, 3); }
  { open (); long v = till - (sold += 1); held (33, v, 92, 0, 8); }
  { open (); long v = till - ++row[ask (2)]; held (34, v, 93, 2, 7); }
  { open (); long v = till - (row[ask (2)] += 2); held (35, v, 92, 2, 7); }
}
static void r6 (void)
{
  { open (); long v = till - (sold = row[1] += buy (1)); held (36, v, 93, 1, 7); }
}
int main (void)
{
  for (int i = 0; i < 60; i++) hall[i] = 2 * i;
  r0 (); r1 (); r2 (); r3 (); r4 (); r5 (); r6 ();
  return bad;
}
