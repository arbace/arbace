#include "../found.h"
#define g(x) x
int b = g (1; // { dg-error "unterminated argument list invoking macro .g." "" { target *-*-* } 4 }
int main () { return 0; }
