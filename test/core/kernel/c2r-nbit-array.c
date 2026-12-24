/* An array of a wide bit-field's own type, and a struct's member of one: not yet, by name, in c2r and cgo (their unit's types hold the
   field's declared type of a value alone; c2r-bits-1224). gcc 15.2 prints `ffffffffff ffffffffff`.
   c2r-refused: c2r-wide
   Arbace's own, EPL-1.0. */
#include <stdio.h>
struct s { unsigned long long b : 40; };
static struct s s = {2};
struct h { typeof(s.b + 0) m; };
static int arr(void) { typeof(s.b + 0) a[2] = {-1, 1}; return printf("%llx ", (unsigned long long)a[0]); }
static int mem(void) { struct h h = {-1}; return printf("%llx\n", (unsigned long long)h.m); }
int main(void) { arr(); mem(); return 0; }
