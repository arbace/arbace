/* Our own writing: the caller of hosted-asm.c. */
#include <stdio.h>
struct held { float a[3]; double b; };
double root(double); float rootf(float); double most(double, double); double tied(double, double, int *); long bits(double); long whole(long double); long double turned(long double, long double);
long double left(long double, long double); double both(double, double *); void member(struct held *, int); double busy(double, double, double);
double named_in(double, double); double named_out(double, double); float named_both(float, float);
int main(void) {
  int f; double c; struct held h = { { 8, 5, 6 }, 1.25 };
  printf("%a %a %a %a\n", root(2), rootf(3), most(1, 2), most(3, -2)); printf("%a", tied(1, 2, &f)); printf(" %x", f); printf(" %a", tied(2, 2, &f)); printf(" %x\n", f);
  printf("%lx\n", bits(-1.5)); printf("%a\n", both(1, &c)); printf("%a\n", c); member(&h, 1); printf("%a %a %a %a\n", h.a[0], h.a[1], h.a[2], h.b); printf("%a\n", busy(1.5, 2.5, 3.5));
  /* (more of them than the x87 stack has places) */
  for (int i = 0; i < 12; i++) printf("%La %La %ld\n", left(1e30L + i, 7.5L), turned(3, 4 + i), whole(i + 0.5L));
  printf("%a %a %a\n", named_in(1.5, 20), named_out(7, 2.25), named_both(7, 2)); return 0;
}
