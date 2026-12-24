// error-attr's third control (a32a3ed's review of 9679b7ae7f, e/d14, d15, d26, d35): a call of a function with GNU's error attribute
// behind a branch whose condition is a constant of the IR clang writes at -O0 though it does not fold -- `__builtin_constant_p` of a
// value no constant, a null pointer -- or a switch whose constant no case takes: g++ 15.2 and clang++ 23 take each, and so did main;
// refused at 9679b7ae7f. The program runs to its output.
#include <stdio.h>
extern "C" int er(int) __attribute__((error("er must not be called")));
extern "C" int er(int) { return 1; }
int nn = 3;
int main() {
  int x = nn;
  if (__builtin_constant_p(nn)) er(1);
  int y = __builtin_constant_p(nn) ? er(1) : 7;
  switch (0) { case 1: er(1); }
  if (nullptr) er(1);
  if ((void *)0) er(1);
  printf("%d %d\n", x, y);
  return 0;
}
