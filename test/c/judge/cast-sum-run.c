/* The order of a pointer made of an integer and its index (doc/c/SPEC.md §13.3): gcc adds the two as integers, the index first; a pointer that a call or a
   void * gives keeps its place, and so does one a ?: gives. Each row: the value, the calls in their order, and gcc's (15.2 and 16.2, -O0 to -Os alike).
   Checks itself. Arbace's own, EPL-1.0. */
int printf (const char *, ...);
static int ints[16], n, bad; static long one = 1;
static unsigned long f (int k) { n = n * 10 + 1; return (unsigned long) (ints + k); }
static long g (int k) { n = n * 10 + 2; return k; }
static int *h (int k) { n = n * 10 + 1; return ints + k; }
static void *v (int k) { n = n * 10 + 1; return ints + k; }
static void row (int i, void *p, long want, int order) { long at = (char *) p - (char *) ints; if (at != want || n != order) { bad = 1; printf ("%d: %ld %d, not %ld %d\n", i, at, n, want, order); } n = 0; }
int main (void) {
  int *p;
  p = (int *) f (1) + g (2); row (0, p, 12, 21);
  p = &((int *) f (1))[g (2)]; row (1, p, 12, 21);
  p = g (2) + (int *) f (1); row (2, p, 12, 21);
  p = (int *) (f (1) + 8) + g (2); row (3, p, 20, 21);
  p = (int *) (void *) f (1) + g (2); row (4, p, 12, 21);
  p = (int *) f (1) + 1 + g (2); row (5, p, 16, 21);
  p = (int *) f (1) - (g (2) - 3); row (6, p, 8, 21);
  p = (void *) ((char *) f (1) + g (2)); row (7, p, 6, 21);
  p = h (1) + g (2); row (8, p, 12, 12);
  p = g (2) + h (1); row (9, p, 12, 12);
  p = (int *) v (1) + g (2); row (10, p, 12, 12);
  p = (int *) f (3) - g (2); row (11, p, 4, 12);
  p = (int *) (one ? f (1) : 0) + g (2); row (12, p, 12, 12);
  p = (int *) (f (1) + g (2) * 4); row (13, p, 12, 12);
  if (!bad) printf ("ok\n");
  return bad;
}
