/* Initializers c2r refuses by name (doc/core/SPEC.md §15.7): a string literal for a flexible array member, whose bytes stand past
   the object's type (it was printed as an empty array, and read as "", in silence); a designator into a static object's compound literal,
   which gcc takes for its list. gcc 15 and ci: abc 3, then 0 3 2 0. Arbace's own, EPL-1.0.
   c2r-expect: tail not-yet shape: a flexible array member initialized by a string literal
   c2r-expect: into not-yet aggregate: a designator into a value */
#include <stdio.h>
struct p { int x, y; };
struct n { int h; struct p q; int t; };
static void tail(void) { static struct { int n; char s[]; } t = {3, "abc"}; printf("%s %d\n", t.s, t.n); }
static void into(void) { static struct n a = {.q = (struct p){1, 2}, .q.x = 3}; printf("%d %d %d %d\n", a.h, a.q.x, a.q.y, a.t); }
int main(void) { tail(); into(); return 0; }
