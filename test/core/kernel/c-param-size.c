/* An array size with an effect in a parameter's declared type (doc/core/SPEC.md §15.25): C23 6.9.2p10 evaluates every such size
   at the function's entry, in order, the array's own too, though the parameter is a pointer; gcc and ci do. No operation of the body
   holds it, so both raisers lost it in silence. c2r refuses such a function by name; cgo leaves it to the machine tier, which runs
   ci's code. A size with no effect, a constant one and a function type's prototype's (never evaluated) leave the function
   printed. Control param-size in both raisers. Arbace's own, EPL-1.0.
   c2r-refused: c2r-vla
   c2r-expect: arrow c2r-vla an effect in the array size of parameter a, evaluated at the function's entry: not yet
   c2r-expect: called c2r-vla an effect in the array size of parameter a, evaluated at the function's entry: not yet
   c2r-expect: unnamed c2r-vla an effect in the array size of parameter 1, evaluated at the function's entry: not yet
   c2r-expect: row c2r-vla an effect in the array size of parameter a, evaluated at the function's entry: not yet
   c2r-expect: vol c2r-vla an effect in the array size of parameter a, evaluated at the function's entry: not yet
   c2r-expect: typed c2r-vla an effect in the array size of parameter a, evaluated at the function's entry: not yet */
#include <stdio.h>

static int calls;
static int tick(void) { return ++calls; }
static int arrow(int n, int *p, int a[(*p)++]) { return n + a[0]; }
static int called(int n, int a[tick()]) { return n + a[0]; }
static int unnamed(int n, int[n++], int b[static n++]) { return n + b[0]; }
static int row(int n, int (*a)[n++]) { return n * 10 + (int) (sizeof *a / sizeof(int)); }
static int vol(int n, volatile int *v, int a[*v]) { return n + a[0]; }
static int typed(int n, int a[sizeof(int[n++])]) { return n + a[0]; }
static int none(int n, int a[n + 1], int b[sizeof(struct { int x; }) * 2], int (*f)(int k, int c[k++])) { return n + a[0] + b[1] + f(1, a); }
static int cb(int k, int *c) { return k + c[1]; }

int main(void) {
  int x = 1, b[6] = {5, 6, 7, 8, 9, 10}, r;
  volatile int v = 2;
  r = arrow(1, &x, b);
  printf("arrow %d %d\n", r, x);
  r = called(2, b);
  printf("called %d %d\n", r, calls);
  printf("unnamed %d\n", unnamed(3, b, b));
  printf("row %d\n", row(3, (int (*)[3]) b));
  printf("vol %d\n", vol(3, &v, b));
  printf("typed %d\n", typed(3, b));
  printf("none %d\n", none(3, b, b, cb));
  return 0;
}
