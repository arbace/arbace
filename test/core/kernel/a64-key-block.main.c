/* a64-key-block.c's harness, plain C: which lamps are lit, and what the statements noted, each place once. a64-key-block.out is gcc 15.2.0's. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct lamp { int on; int watts; struct { int on; } spare; };
extern struct lamp hall;
struct lamp porch = { 1, 40, { 0 } }, row[3] = { { 1, 1, { 0 } }, { 0, 2, { 1 } }, { 1, 3, { 0 } } }, cellar[4] = { { 0, 5, { 0 } }, { 1, 6, { 0 } }, { 1, 7, { 0 } }, { 1, 8, { 0 } } };
int porch_lit(void), rows(void), cellars(void), halls(int), attics(void);
long *own(void);
extern long __start_seen[], __stop_seen[];
int main(void) {
  printf("%d %d %d %d %d\n", porch_lit(), rows(), cellars(), halls(4), attics());
  row[0].on = 0; cellar[3].on = 0; row[1].spare.on = 0; hall.on = 1;
  printf("%d %d %d %d\nnoted:", porch_lit(), rows(), cellars(), halls(5));
  long base[5] = { (long)&porch, (long)row, (long)cellar, *own(), (long)&hall }, size[5] = { sizeof porch, sizeof row, sizeof cellar, sizeof porch, sizeof porch }; int known = 0;
  for (int b = 0; b < 5; b++) for (int o = 0; o < size[b]; o++) { int n = 0; for (long *p = __start_seen; p < __stop_seen; p++) n += *p == base[b] + o; known += n; if (n) printf(" %d+%d", b, o); }
  printf("\nof no lamp: %d\n", (int)(__stop_seen - __start_seen) - known);
  return 0;
}
