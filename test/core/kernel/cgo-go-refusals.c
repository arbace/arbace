/* C that Go's compiler refused as cgo raised it (core-diff-1223, SPEC §50): a shift's 128-bit count; a switch over an unsigned
   long constant past an int; a variable whose declaration, or every statement, stands in code a goto leaves dead; a char's
   switch with two cases that are one of its type's; an array named only in a branch never taken; a variable read only
   by an initializer a later designator replaces, in a Go value and in the C frame. */
#include <stdio.h>
static int g = 3;
static unsigned __int128 w = 4;

static int shifts(int v) { return (v >> w % 3) + (v << (w - 2)); }

static int constant(unsigned x) {
  switch (-0x2ull) {
  case 1: x = 7; break;
  case -2: x += 2; break;
  default: x = 9;
  }
  return (int)x;
}

static int dead(int a) {
  int r = a;
  if (a > 5) goto out;
  {
    r += 2;
    if ('\xff') goto next;
    {
      unsigned char v = a;
      r = v * r;
      if (a) goto next;
    }
    r = 100;
  }
next:
  r *= 3;
out:
  return r;
}

static int only_set(int a) {
  int u;
  if (a > 5) goto out;
  u = a;
  a += 4;
  goto out;
  g = u;
out:
  return a;
}

static int narrow(signed char c) { switch (c) { case 255: return 1; case -1: return 2; } return 3; }

static int dropped(int a) {
  int v[2] = {a, 1};
  if (0) v[1]++;
  return a;
}

static int replaced(int a) {
  int k = a + 1, m = a + 2, v[2] = {k, 3, [0] = 5}, w[2] = {m, 3, [0] = 6}, *p = w;
  return v[0] + p[0];
}

int main(void) {
  printf("%d %d %d %d %d %d %d %d %d\n", shifts(40), constant(5), dead(1), dead(6), only_set(2), only_set(8), narrow(-1), dropped(4), replaced(4));
  return g - 3;
}
