/* ci-run verdict: exit 0. A van's load, asked for by what C evaluates though it looks like a type or a constant: an offsetof whose index is no constant, its
   effects once and a negative one before the member; __builtin_convertvector, each lane converted as C converts a value of it; and the sizes in the type of a
   cast, a compound literal and a va_arg, by the row that is stepped over then, each asked once. The raised unit (arbace.kernel.cstruct) has all three (doc/core/SPEC.md
   §15.3, §15.72); its faults offset-base, vec-convert and type-sizes (bin/lib/core/c2r's c2r_faults). Checks itself. */
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>

struct load { char mark; short parts; struct { int kind; long mass[3]; } rows[4]; long extra[]; };
typedef int kilos __attribute__ ((vector_size (16)));
typedef float tons __attribute__ ((vector_size (16)));
typedef short tags __attribute__ ((vector_size (8)));

static int bad, picks;
static void want (const char *what, long got, long is) { if (got != is) { printf ("%s: %ld, not %ld\n", what, got, is); bad = 1; } }
static int pick (int n) { picks++; return n; }

/* so many bytes for a load with n more masses at its end */
static long room (int n) { return (long) offsetof (struct load, extra[n]); }
static long place (int row, unsigned char i) { return (long) offsetof (struct load, rows[pick (row)].mass[i]); }

static void weigh (const kilos *from)
{
  tons t = __builtin_convertvector (*from, tons);
  tags g = __builtin_convertvector (*from, tags);
  kilos back = __builtin_convertvector (t * 0.5f, kilos);
  want ("a lane as a float", (long) (t[1] * 2), -140000);
  want ("a lane cut to a short", g[1], -4464);
  want ("a lane back, its fraction cut", back[0], 3);
  want ("a lane beside", back[3] + g[3], 13);
}

/* the masses of a van stand in one line, WIDE of them a row: the one at I in the row after the first */
static long next_row (void *from, int wide, int i) { int (*rows)[wide] = from; return rows[1][i]; }

/* the last mass of each van's second row; a van's rows are as wide as twice the vans still to come */
static long last_masses (int vans, ...)
{
  long all = 0;
  int wide = 1;
  va_list floors;
  va_start (floors, vans);
  for (; vans > 0; vans--)
    {
      void *from = va_arg (floors, __typeof__ (int (*)[wide = pick (vans * 2)]));
      all = all * 100 + next_row (from, wide, wide - 1);
    }
  va_end (floors);
  return all;
}

int main (void)
{
  int floor[3][4] = { { 11, 12, 13, 14 }, { 21, 22, 23, 24 }, { 31, 32, 33, 34 } }, small[2][2] = { { 5, 6 }, { 7, 8 } }, wide = 1;
  void *front = floor, *back = floor[1];
  want ("no more", room (0), 136);
  want ("three more", room (3), 160);
  want ("one less", room (-1), 128);
  want ("a mass", place (2, 1), 88);
  want ("the row picked once", picks, 1);
  weigh (&(kilos) { 7, -70000, 5, 9 });
  /* the type says how wide a row is, and the row stepped over is that wide */
  void *from = (int (*)[wide = pick (5)]) front;
  want ("a row of five on, by a cast", next_row (from, wide, 1), 23);
  from = ((int (*[2])[wide = pick (3)]) { front, back })[1];
  want ("a row of three on, by the second of two", next_row (from, wide, 2), 32);
  want ("rows of four and of two on, by arguments", last_masses (2, floor, small), 2408);
  want ("each width asked once", picks, 5);
  if (!bad) puts ("loaded");
  return bad;
}
