/* ci-run verdict: exit 0. __builtin_object_size of a known pointer that a constant moves (c-words-1224, adfca's t4): gcc -O0 does not know the
   object of one moved back (`&buf[16] - 4`), and ci gave it 0 bytes, so that a right checked copy through it was refused. Each row holds
   gcc 15.2 -O0's four answers (types 0 to 3); the unknown (-1 -1 0 0) is right too, since ci folds less than gcc does (`buf + 4 - 1`).
   gcc -O2 folds more, and answers 1 here. Checks itself; its mutant CI_WORDS_MUTANT=osback. An argument with a side effect
   is unknown and not evaluated (gcc's answers, ab9aa's a.c; the mutant oseffect), so those rows take the unknown alone. A string
   literal plus a constant is followed (`"abc" + 1`, gcc 3 -1 3 0; c-words-roads-2-1224, abf570; the mutant osstr). chosen (small-check-1230): the pointer a conditional
   gives, gcc -O0's four answers alone (E): the arm of a constant condition, either of two alike, and the unknown where the running program chooses, for which gcc
   from -O1 on has the most of the two (types 0 and 1) and the least (2 and 3); the mutants osarm and osarms. */
#include <stdio.h>
#include <string.h>
struct shelf { char lid[6]; char cup[10]; int n; } shelf;
struct rec { char tag[4]; char body[12]; } r, rs[4];
char buf[16];
int a[4];
static int row, bad, n;
static volatile int vol;
static int f (void) { n += 10; return 1; }
static void one (int got, int gcc, int unknown)
{
  if (got != gcc && got != unknown) { bad = 1; printf ("row %d: %d, not %d\n", row, got, gcc); }
}
#define O(p, w, x, y, z) (row++, one ((int) __builtin_object_size (p, 0), w, -1), one ((int) __builtin_object_size (p, 1), x, -1), \
                          one ((int) __builtin_object_size (p, 2), y, 0), one ((int) __builtin_dynamic_object_size (p, 3), z, 0))
#define UNKNOWN(p) O (p, -1, -1, 0, 0)
#define END(x) (&(x)[sizeof (x) / sizeof *(x)])
#define LAST(x) (END (x) - 1)
static void checked (void *d, const void *s, size_t n, size_t room)
{
  if (n > room) { bad = 1; printf ("a copy of %d bytes refused\n", (int) n); }
  else memcpy (d, s, n);
}
#define copy(d, s, n) checked (d, s, n, __builtin_object_size (d, 0))
#define E(p, w, x, y, z) (row++, one ((int) __builtin_object_size (p, 0), w, w), one ((int) __builtin_object_size (p, 1), x, x), \
                          one ((int) __builtin_object_size (p, 2), y, y), one ((int) __builtin_dynamic_object_size (p, 3), z, z))
static void chosen (int k)
{
  enum { YES = 1 }; char *held = buf;
  E (k ? buf : buf + 4, -1, -1, 0, 0); E (k ? buf + 4 : buf, -1, -1, 0, 0); E (k ? shelf.lid : shelf.cup, -1, -1, 0, 0); E (k ? buf : 0, -1, -1, 0, 0);
  E (1 ? buf : buf + 4, 16, 16, 16, 16); E (0 ? buf : buf + 4, 12, -1, 12, 0); E (sizeof (long) > 4 ? shelf.cup : shelf.lid, 14, 10, 14, 10);
  E (YES ? shelf.lid : 0, 20, 6, 20, 6); E ((0 ? buf : shelf.cup) + 2, 12, -1, 12, 0); E (1 ? (0 ? buf : shelf.lid) : buf, 20, 6, 20, 6);
  E (0 ?: buf, 16, 16, 16, 16); E ("on" ? buf : 0, 16, 16, 16, 16); E ('\0' ? buf : shelf.cup, 14, 10, 14, 10); E (.5 ? buf : shelf.cup, 16, 16, 16, 16);
  E (k ? buf : buf, 16, 16, 16, 16); E (k ? shelf.cup : shelf.cup, 14, 10, 14, 10); E (1 ? held : buf, -1, -1, 0, 0); E (1 ? 0 : buf, -1, -1, 0, 0);
  E (_Generic (k, int: shelf.cup, default: buf), 14, 10, 14, 10); E (__builtin_choose_expr (0, buf, shelf.lid), 20, 6, 20, 6);
}
int main (void)
{
  O (buf - 1, -1, -1, 0, 0);
  O (buf + 4 - 1, 13, -1, 13, 0);
  O (&buf[4] - 1, -1, -1, 0, 0);
  O (buf + 16 - 4, 4, -1, 4, 0);
  O (END (buf), 0, 0, 0, 0);
  O (LAST (buf), -1, -1, 0, 0);
  O (END (rs) - 2, -1, -1, 0, 0);
  O (buf + (4 - 1), 13, -1, 13, 0);
  O (buf + -1, -1, -1, 0, 0);
  O (r.body - 4, -1, -1, 0, 0);
  O (r.body + 2 - 2, 12, 12, 12, 12);
  O ((char *) &r + 16 - 12, 12, -1, 12, 0);
  O (a + 1 - 1, 16, 16, 16, 16);
  O ((char *) (a + 1) - 4, 16, 16, 16, 16);
  O (rs[1].body - 4, -1, -1, 0, 0);
  O (&(buf + 4)[2], 10, -1, 10, 0);
  O (&(&buf[4])[-1], -1, -1, 0, 0);
  O (&(buf + 8)[-3], 11, -1, 11, 0);
  O (&rs[1].body[-2], 46, 0, 46, 0);
  O (&rs[-1], 0, 0, 0, 0);
  O (buf + 17, 0, -1, 0, 0);
  O (buf + (size_t) -1, -1, -1, 0, 0);
  O (1 + buf, 15, -1, 15, 0);
  O ((row, buf), 16, 16, 16, 16);
  O ((char *) (unsigned long) &buf[3], 13, 13, 13, 13);
  UNKNOWN ((n++, buf));
  UNKNOWN ((char *) (n++, buf));
  UNKNOWN ((n = 1, buf + 2));
  UNKNOWN ((f (), buf));
  UNKNOWN (buf + (n++, 2));
  UNKNOWN (&buf[n++]);
  UNKNOWN (({ n++; buf; }));
  UNKNOWN (n++ ? buf : buf + 4);
  UNKNOWN ((vol, buf));
  O (((void) 0, buf), 16, 16, 16, 16);
  chosen (n);
  if (n || __builtin_object_size (1 + buf, 0) != 15) bad = 1;
  copy (LAST (rs), "0123456789abcde", 16);
  copy (END (buf) - 4, "end", 4);
  copy ((char *) &r + 16 - 12, "body", 5);
  if (__builtin_object_size ((row, buf), 0) != 16 || __builtin_object_size ((char *) (long) buf, 1) != 16 || __builtin_object_size (&buf[3], 0) != 13)
    bad = 1;
  if (__builtin_object_size ("abc" + 1, 0) != 3 || __builtin_object_size ("abc" + 1, 2) != 3 || __builtin_object_size (1 + "abcdef", 0) != 6)
    bad = 1;
  if (strcmp (rs[3].tag, "0123456789abcde") || strcmp (buf + 12, "end") || strcmp (r.body, "body")) bad = 1;
  return bad;
}
