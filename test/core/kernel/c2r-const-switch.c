/* c2r-run: equal
   C that rustc refused as c2r printed it (core-diff-1223, SPEC §50): a switch over an unsigned long constant past an i32 (its
   literal typed); a conditional of constants past an i32 as a condition; a switch whose only break stands in an if of a constant 0 (the label with it left out).
   And cgo's wrong value: a clause whose last statement is an if of a constant 1 with a break fell into the next. Fault const-break. */
#include <stdio.h>

static int constant(unsigned x) {
  switch (-0x2ull) {
  case 1: x = 7; break;
  case -2: x += 2; break;
  default: x = 9;
  }
  return (int)x;
}

static int no_break(int a) {
  switch (a % 10) {
  case 9 ... 11: a += 3; break;
  case -6l:
  default:
    a *= 2;
    if ((5ull > 9ll) >> 3) break;
  }
  return a;
}

static int ends(int a) {
  switch (a) {
  case 1:
    a += 10;
    if ((5ull > 3ll) < 45464ull) break;
  case 2:
    a += 100;
  }
  return a;
}

static int truth(int a) {
  _Bool b = 0x1cc5 - 1 ? -0x800000000000020L - (_Bool)1 : 0x66a9785568d6ebafUL >= 3;
  return b + ((a ? 0x100000000L : 0) != 0);
}

int main(void) {
  printf("%d %d %d %d %d %d %d\n", constant(5), no_break(9), no_break(4), truth(1), truth(0), ends(1), ends(2));
  return 0;
}
