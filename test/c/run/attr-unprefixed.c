/* ci-run verdict: exit 0. Item 226's fix round (F4; the review rv-c2r-ctor's unpref.c, gcc 15.2.0 at its pin prints 0): an
   unprefixed C23 attribute that is not the standard's own, and another vendor's, are no attributes of gcc's (ignored with a
   warning): neither function is a constructor. ci ran both (11). */
#include <stdio.h>
static int n;
[[constructor]] void f (void) { n += 1; }
[[clang::constructor]] void g (void) { n += 10; }
[[__constructor__]] void h (void) { n += 100; }
int main (void) { printf ("%d\n", n); return n != 0; }
