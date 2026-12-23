/* Initializers c2r refuses by name (doc/core/SPEC.md §15.7): a string literal for a flexible array member, whose bytes stand past
   the object's type (it was printed as an empty array, and read as "", in silence); a range designator's value with effects, which C
   evaluates once. gcc 15 and ci: abc 3, then 1 1 1. Arbace's own, EPL-1.0.
   c2r-expect: tail not-yet shape: a flexible array member initialized by a string literal: not yet
   c2r-expect: once not-yet aggregate: a range designator's value with effects: not yet */
#include <stdio.h>
static int calls;
static int tick(void) { return ++calls; }
static void tail(void) { static struct { int n; char s[]; } t = {3, "abc"}; printf("%s %d\n", t.s, t.n); }
static void once(void) { int a[2] = {[0 ... 1] = tick()}; printf("%d %d %d\n", a[0], a[1], calls); }
int main(void) { tail(); once(); return 0; }
