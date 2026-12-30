/* ci-run verdict: exit 0. A structure's literal under a range designator. Of one element it is stored into the element itself, member by member, so its values
   see the members before them, through a comma and a conditional as well; of several it is evaluated once, before any is stored, and copied into each
   (arbace.c.build's literal-stores and build-init-stores). gcc 15.2's answers at -O0, -O1, -O2 and -Os (arm64). Checks itself. */
#include <stdio.h>

struct bed { int row, seeds, next; };
static int bad, dug;
static int dig (int n) { dug++; return n; }

static void want (const char *what, const struct bed *b, int row, int seeds, int next)
{
  if (b->row == row && b->seeds == seeds && b->next == next) return;
  printf ("%s: %d %d %d, not %d %d %d\n", what, b->row, b->seeds, b->next, row, seeds, next);
  bad = 1;
}

int main (int argc, char **argv)
{
  int n = argc + 6;
  struct bed one[4] = { [2 ... 2] = (struct bed) { .row = dig (n), .seeds = one[2].row * 2, .next = one[2].seeds + 1 } };
  want ("one", &one[2], 7, 14, 15);
  want ("beside one", &one[1], 0, 0, 0);
  struct bed many[5] = { [1 ... 3] = (struct bed) { .row = dig (n), .seeds = many[1].row * 2, .next = many[3].row + 1 }, { .row = many[3].row } };
  want ("the first of many", &many[1], 7, 0, 1);
  want ("the last of many", &many[3], 7, 0, 1);
  want ("after many", &many[4], 7, 0, 0);
  struct bed said[2] = { [1 ... 1] = (dig (0), (struct bed) { .row = n, .seeds = said[1].row + 1 }) };
  want ("after a comma", &said[1], 7, 8, 0);
  struct bed which[2] = { [0 ... 0] = n > 9 ? (struct bed) { .row = 1 } : (struct bed) { .row = n, .next = which[0].row + 2 } };
  want ("the arm taken", &which[0], 7, 0, 9);
  if (dug != 3) { printf ("dug %d times, not 3\n", dug); bad = 1; }
  if (!bad) puts ("sown");
  return bad;
}
