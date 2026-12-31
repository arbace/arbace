/* K2's c2r, GNU's nested functions (doc/core/SPEC.md §15.3): a nested function named as a file-scope object. Each is an item in
   Rust, and one name stands for one item (rustc's E0428). Printed all the same, the program called something that is no
   function, and stopped. A rename would translate it, so it is "not yet", until c2r renames it, and no refusal by principle
   (c2r-nested).
   c2r-expect: tick not-yet shape: the nested function tick's name defined twice, a file-scope object's or its owner's local's
   Arbace's own, EPL-1.0. */
#include <stdio.h>
int tick = 5;
static int f(void) { int tick(void) { return 7; } return tick(); }
int main(void) { printf("tick %d %d\n", f(), tick); return 0; }
