/* K2's c2r, GNU's nested functions (doc/core/SPEC.md §15.3; 768b's review of queue 753, its probes n09 and n20): locals named as module statics
   (M2): a captured object's static f_a beside h's local f_a, and a file-scope g beside a local g; each local printed
   c2r_l_NAME (a let binding shadowing a static is rustc's E0530, which the check-time front does not model: the oracle tier's
   rustc sees it).
   Arbace's own, EPL-1.0. */
#include <stdio.h>
static int g = 3;
static int f(int a) { int in(void) { return a; } return in(); }
static int h(void) { int f_a = 40; return f_a + f(2); }
static int k(void) { int g = 40; return g + 2; }
int main(void) { printf("clash %d %d %d %d\n", f(1), h(), k(), g); return 0; }
