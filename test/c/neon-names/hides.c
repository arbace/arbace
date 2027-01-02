/* A typedef's name taken by another declaration, and from where on (C23 6.2.1p7): a beekeeper's book, `comb` a type of 64 bytes and `queen` one
   of 8 until something nearer has the name. Each assertion is gcc 15.2.0's answer, on aarch64; the numbers are the same on x86-64. Own code. */
typedef char comb[64];
typedef double queen;
#define SAME(a, b) _Static_assert ((a) == (b), "")

int enumerators (int n)
{
  /* behind its own value the name is a number: in `comb = sizeof (comb)` it is the type still */
  enum { hive, comb = sizeof (comb), queen, drone = (queen) - 1, };
  SAME (comb, 64); SAME (queen, 65); SAME (drone, 64); SAME (sizeof (comb), sizeof (int));
  return n + (comb) - (queen) + hive;
}

int first (void) { enum { comb = sizeof (comb), jars = sizeof (comb) }; SAME (jars, sizeof (int)); return (comb) - jars; }
int nested (void) { enum { hive, comb = sizeof (enum { queen = sizeof (comb) }) + queen }; SAME (comb, 68); return (queen) - comb; }
int marked (void) { enum { hive, comb __attribute__ ((unused)) = sizeof (comb), queen }; return (queen) - comb; }

/* gcc declares a variable behind its attributes, and before its value */
int attribute (void)
{
  int comb __attribute__ ((aligned (sizeof (comb)))) = sizeof (comb), jars[sizeof (comb)];
  SAME (_Alignof (comb), 64); SAME (sizeof (jars), 16);
  return (comb) - sizeof (jars);
}

int of_any_type (void) { __auto_type comb = (char) sizeof (comb); const __auto_type queen = (short) 1; SAME (sizeof (comb), 1); return (comb) - queen; }
int labels (int n) { __label__ comb, out; if (n) goto comb; n++; out: return n; comb: SAME (sizeof (comb), 64); goto out; }

/* read right before too: declarators, parameters, old-style ones, a loop's, members, `goto` */
int declarators (void) { int a[sizeof (comb)], comb = 1, b[sizeof (comb)]; SAME (sizeof (a), 256); SAME (sizeof (b), 16); return (comb) - 1; }
int itself (void) { int comb[sizeof (comb)]; SAME (sizeof (comb), 256); return 0; }
int parameters (int (*a)[sizeof (comb)], int comb, int (*b)[sizeof (comb)]) { SAME (sizeof (*a), 256); SAME (sizeof (*b), 16); return (comb) - 1; }
int prototype (comb *comb, int queen, int jars[(queen) - 1]);
int old_style (a, b) comb *a; queen b; { return (queen) -1 + b + (a != 0); }
int loop (int n) { for (int comb = 0, jars = (comb) - 1; (comb) - n; comb++) n += (comb) - jars; return n; }
struct yard { int hives; comb comb; queen queen, drone; } yard;
int members (struct yard *y) { return (queen) -1 + y->queen + sizeof (y->comb); }
int jumps (int n) { comb: if (--n > 3) goto comb; SAME (sizeof (comb), 64); return n; }
