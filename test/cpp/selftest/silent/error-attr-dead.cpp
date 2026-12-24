// error-attr's second control: calls of a function with GNU's error attribute in code no execution reaches, which g++ 15.2 takes at
// -O0 in all four places (clang++ 23 in all but the constant's `if (b)`, main's run of 2026-12-24): the program runs to its output
#include <stdio.h>
extern "C" int f() __attribute__((error("f must not be called")));
extern "C" int f() { return 1; }
int main() {
  if (0) f();
  const bool b = false;
  if (b) f();
  while (false) f();
  printf("ok\n");
  return 0;
  f();
}
