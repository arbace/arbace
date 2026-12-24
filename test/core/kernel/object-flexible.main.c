/* The harness of object-flexible.c: its functions called with and giving such structs. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct T { int n; int d[]; };
struct S { double n; double d[]; };
struct N { struct T t; };
struct Z { int n; int d[0]; };
struct T flex_t(int);
struct S flex_s(int);
struct Z flex_z(int);
int flex_f(int, struct T, double, struct S, int, struct N, struct Z, long);
int main(void) {
  struct N n = { { 7 } };
  printf("%d\n", flex_f(1, flex_t(2), 3.5, flex_s(4), 5, n, flex_z(9), 11));
  printf("%d %g %d\n", flex_t(21).n, flex_s(22).n, flex_z(23).n);
  return 0;
}
