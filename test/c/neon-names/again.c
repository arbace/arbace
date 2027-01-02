/* A typedef's name that a block, a parameter list or a loop had for itself is the type again behind it: a tide table, `tide` a type of 32 bytes
   and `moon` one of 2. Each assertion is gcc 15.2.0's answer, on aarch64; the numbers are the same on x86-64. Own code. */
typedef char tide[32];
typedef short moon;
#define TYPES _Static_assert (sizeof (tide) == 32 && sizeof (moon) == 2, "")

/* the names between a function type's parentheses end there, in a cast, a size, a parameter, `__typeof__`, and outside any function */
int (*ebb) (int) = (int (*) (int tide)) 0;
extern char flood[sizeof (int (*) (int moon))], spring[sizeof (tide)];
TYPES;
int cast (int n) { ebb = (int (*) (int tide)) 0; TYPES; moon m = (moon) -1; return n + m; }
int sizes (void) { return sizeof (int (*[2]) (int tide)) + (moon) -1 + sizeof (tide); }
int nameless (int (int tide, int moon), int (*a)[sizeof (tide)]) { _Static_assert (sizeof (*a) == 128, ""); return sizeof (moon); }
int counted (void) { __typeof__ (int (*) (enum { neap, tide, moon } at)) q = 0; TYPES; return q == 0; }

int blocks (int n)
{
  {
    enum { neap, tide, moon };
    n += (tide) - (moon);
  }
  TYPES;
  moon m = (moon) -1;
  {
    int tide __attribute__ ((aligned (sizeof (tide)))) = n, moon = (tide) - 1;
    n = (moon) - tide;
  }
  tide *at = 0;
  return n + m + (at == 0);
}

/* read right before too: a loop, a statement with no braces, a statement expression, a parameter list */
int loops (int n) { for (int tide = 0; tide < n; tide++) n--; TYPES; for (moon tide = 0, moon = 3; tide < moon; tide++) n += (moon) - 1; TYPES; return n; }
int branch (int n) { if (sizeof (enum { tide = 3, moon }) > 1) n = (tide) - 1; else n = (moon) - 1; TYPES; return n + (moon) -1; }
int turns (int n) { do { int tide = 1; n -= tide; } while ((moon) -1 > n); while (n > (int) sizeof (enum { neap, tide })) n = (tide) - 2; TYPES; return n; }
int inner (int n) { int a = ({ int tide = n; (tide) - 1; }), b[sizeof (tide)]; _Static_assert (sizeof (b) == 128, ""); return a; }
int declared (int tide), height[sizeof (tide)];
enum { neap, high = sizeof (tide) } list (enum { slack, moon = 7 } a, int (*b)[moon]) { _Static_assert (sizeof (*b) == 28, ""); return high - a; }
int last (int tide) { return (tide) - 1; }
TYPES;
