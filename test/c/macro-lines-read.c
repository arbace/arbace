/* A macro's call kept as text whose arguments cross a line's end (c-pp-dg-1224): the :lines print joined the words at the end, `unsigned`
   and `int` one name; a splice with blanks after its backslash; and macros' names of
   other characters (`é` printed as two, a universal character name did not print); and #embed in a
   case's expression, whose line was printed again after the colon; and an index of an initializer that a macro
   made, printed as its number (userland-1230). Read and printed by test/c/float-huge-read.bash. */
#include <stdarg.h>
#define ID(x) x
#define DO(x) x
int f(int n, ...) {
  va_list ap; va_start(ap, n);
  unsigned a = va_arg(ap, unsigned
    int), b = ID(sizeof(unsigned // a comment
    short
    int)); va_end(ap);
  DO(return a
    + /* one */
    b);
}
#define TWO 1 + \  
  1
int two = TWO;
#define CAT(a, b) a \	
 b
int CAT(, y);
#define é 7
#define g\u00e9(\u00e8) \u00e8
int seven = é, eight = g\u00e9(8);
#undef g\u00e9
int g(int x) {
  switch (x) {
  case
#embed "c90-read.h" limit(1)
  : return 1;
  a: case 9:
#pragma GCC unroll 2
  while (x < 0) x++;
  case 10: case 40 ...
#embed "c90-read.h" limit(1) prefix(1 +) suffix(+ 7)
  : return 2; }
  return 0;
}
#define FIRST 0
#define THIRD (1 + 1)
const char *const names[] = { [FIRST] = "a", [THIRD] = "c", [3] = "d", [THIRD + 3] = "f" };
int grid[3][3] = { [FIRST][THIRD] = 7, [1][FIRST] = 8, [FIRST ... 1][1] = 9 };
struct s { int v[4]; } s = { .v[THIRD] = 5 };
