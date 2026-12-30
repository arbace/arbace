/* kernel-1226: -fms-extensions: a member of a structure or union type alone, tagged or by a typedef's name, is an unnamed member; of any
   other type it declares nothing, as without the option.
   Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <stddef.h>
struct in { int a, b; };
typedef struct named { short s; char t; } named;
typedef union { long l; int half[2]; } either;
typedef int number;
struct out { char head; struct in; const named; either; number; enum { IN_OUT = 3 }; struct here { char x, y; }; int tail; };
union mix { struct in; long whole; };
static int sum (const struct out *p) { return p->a + p->b * 10 + p->s * 100 + p->half[0] * 1000 + p->tail * 10000 + p->x * 100000; }
int main (void)
{
  struct out v = { 1, { 2, 3 }, { 4, 5 }, { 6 }, { 7, 8 }, 9 }, w = { .b = 1, .half[1] = 2, .y = 3, .tail = IN_OUT };
  union mix m = { .a = 1, .b = 2 };
  struct here h = { 1, 2 };
  printf ("%d %d %d\n", (int) sizeof v, sum (&v), sum (&w));
  printf ("%d %d %d %d %d\n", (int) offsetof (struct out, a), (int) offsetof (struct out, s), (int) offsetof (struct out, l), (int) offsetof (struct out, x), (int) offsetof (struct out, tail));
  printf ("%d %d %d\n", (int) sizeof m, m.whole == 0x200000001, h.y + v.t);
  return 0;
}
