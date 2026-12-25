/* ci-run verdict: exit 0. GNU's mode on an enumeration's definition (after `enum`) is its size, as gcc's finish_enum takes the
   mode's precision (c-words-1224, adfca's mode-enum.c and mode-enum2.c: gcc 15.2's answers "1 2 1" and "1 2 2 8"; ci kept 4):
   QI, HI and DI on a tagged and an untagged enumeration, beside a mode on a declarator (an enumeration's object, a typedef, a
   member), which ci kept. Checks itself. */
int printf (const char *, ...);
enum __attribute__ ((mode (QI))) e { A, B };
typedef enum { C, D } e2 __attribute__ ((mode (HI)));
typedef enum __attribute__ ((mode (QI))) { E0, E1 } t;
enum e3 { F0, F1 };
enum e3 v __attribute__ ((mode (HI)));
struct s { enum e3 x __attribute__ ((mode (QI))); char y; };
enum __attribute__ ((mode (DI))) f { F };
enum __attribute__ ((mode (HI))) h { H = -1 };
int main (void)
{
  int bad = 0;
  enum e x = B;
  e2 w = D;
  if (sizeof (enum e) != 1 || sizeof x != 1 || x != 1) bad |= 1;
  if (sizeof w != 2) bad |= 2;
  if (sizeof (t) != 1 || sizeof v != 2 || sizeof (struct s) != 2) bad |= 4;
  if (sizeof (enum f) != 8) bad |= 8;
  enum h y = H;
  if (sizeof (enum h) != 2 || y >= 0) bad |= 16;
  if (bad) printf ("enum-mode: %d\n", bad);
  return bad;
}
