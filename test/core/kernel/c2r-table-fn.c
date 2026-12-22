/* K2's c2r, functions named only by a file-scope initializer (doc/core/SPEC.md §15.3; 777's M3, queue 767): reachable follows
   a reached function's file-scope objects into their initializers, so a command table's functions and a pointer's initial
   target are printed (they were not: rustc's E0425, the run refused). Each shape: a const table of structs called through
   its member (777's t19), a static pointer initialized to a function (t18), a table naming another table. Arbace's own,
   EPL-1.0. */
#include <stdio.h>
#include <string.h>

static int fa(int x) { return x + 1; }
static int fb(int x) { return x * 2; }
static int fc(int x) { return x - 3; }
static int leaf(int n) { return n + 1; }

static const struct cmd { const char *n; int (*f)(int); } cmds[] = {{"a", fa}, {"b", fb}};
static int (*cb)(int) = leaf;
static int (*const inner[])(int) = {fc};
static int (*const *const outer[])(int) = {inner};

int main(void) {
  int s = 0;
  for (unsigned i = 0; i < sizeof cmds / sizeof cmds[0]; i++) if (strcmp(cmds[i].n, "b") == 0) s += cmds[i].f(10);
  printf("cmd %d\n", s);
  printf("cb %d\n", cb(3));
  printf("outer %d\n", outer[0][0](10));
  return 0;
}
