/* c2r-tu-names.c's harness. Arbace's own, EPL-1.0. */
#include <stdio.h>
extern int self, self_;
int crate(int), crate_(int), read_it(int *), hook(int), __c2r_weak_hook(int), hooked(int), h$(int);
int c2r_t1 = 50;
int None(int a) { return a * 100; }
int None_(int a) { return a * 1000; }
int main(void) {
  int v = 0, r;
  self++; self_ += self;
  r = read_it(&v);
  printf("%d %d %d %d %d\n", crate(1), crate_(2), r, v, c2r_t1);
  printf("%d %d %d %d\n", hook(1), __c2r_weak_hook(1), hooked(1), h$(1));
  return 0;
}
