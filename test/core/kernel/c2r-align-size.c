/* An object's alignment from its size in c2r (c-align16-1224; doc/core/SPEC.md §15.20): an object whose address a function reads as an
   integer has the builder's alignment, gcc's on x86-64, in its Rust type (c2r_rt::AlignN). One nothing casts keeps its type's. The fault
   C2R_FAULT=seen-align gives every object its type's alignment, and the run ends 1. gcc 15.2's answers. */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#define LOW(x, n) ((int) ((uintptr_t) (x) & ((n) - 1)))
struct s40 { char c[40]; };
static char c1 = 1;
static char arena[100];
static char c2 = 2;
static struct s40 st = { "y" };
static char c3 = 3;
char filled[17] = "sixteen bytes +1";
char c4 = 4;
static char own[64] __attribute__ ((aligned (2)));
static char c5 = 5;
static char plain[21];
static size_t used;

static char *take (size_t n)
{
  uintptr_t at = ((uintptr_t) arena + used + 15) & ~(uintptr_t) 15;
  if (at + n > (uintptr_t) (arena + sizeof arena)) return 0;
  used = at + n - (uintptr_t) arena;
  return arena + (used - n);
}

static int automatic (int depth)
{
  char k1 = 1, a[16], k2 = 2;
  struct s40 s;
  static char k3 = 3, in[50];
  memset (a, k1, sizeof a);
  memset (&s, k2, sizeof s);
  in[depth] = k3;
  return LOW (a, 16) + LOW (&s, 16) + LOW (in, 32) + a[15] + s.c[39] + in[depth] + (depth ? automatic (depth - 1) : 0);
}

int main (void)
{
  int blocks = 0;
  char *p;
  while ((p = take (16))) { *p = 7; blocks++; }
  plain[0] = 9;
  printf ("%d %d %d %d\n", LOW (arena, 32), LOW (&st.c[8], 32), LOW (&filled[0], 16), LOW (own, 2));
  printf ("%d %s %d %d\n", blocks, filled, automatic (2), plain[0]);
  return c1 + c2 + c3 + c4 + c5 != 15 || blocks != 6 || LOW (arena, 32) || automatic (1) != 12;
}
