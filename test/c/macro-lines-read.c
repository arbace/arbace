/* A macro's call kept as text whose arguments cross a line's end (c-pp-dg-1224): the :lines print joined the words at the end, `unsigned`
   and `int` one name; a splice with blanks after its backslash; and macros' names of
   other characters (`é` printed as two, a universal character name did not print). Read and printed by test/c/float-huge-read.bash. */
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
