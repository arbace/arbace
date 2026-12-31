/* Our own writing: the caller of a64/hosted-asm.c. */
#include <stdio.h>
struct held { float a[3]; double b; };
double root(double); float rootf(float); double most(double, double); double tied(double, double, long *); long nearest(double); int whole(float); long bits(double);
double fused(double, double, double, double *); double kept(double); int ones(unsigned long); void member(struct held *, int); double busy(double, double, double); void mixed(double, long *, long, double *);
double into(double), out_of(double), both_named(double, double), beside(double, double), tied_named(double); float single_named(float);
int main(void) {
  long f, at[2]; double more; struct held h = { { 8, 5, 6 }, 1.25 };
  printf("%a %a %a %a\n", root(2), rootf(3), most(1, 2), most(3, -2)); printf("%a", tied(1, 2, &f)); printf(" %lx", f); printf(" %a", tied(2, 2, &f)); printf(" %lx\n", f);
  printf("%ld %ld %d %d %lx\n", nearest(2.5), nearest(-7.25), whole(2.5f), whole(-3.75f), bits(-1.5)); printf("%a", fused(1.5, 2.5, 0.125, &more)); printf(" %a %a %d\n", more, kept(0.1), ones(0xf0f1f3));
  member(&h, 1); printf("%a %a %a %a\n", h.a[0], h.a[1], h.a[2], h.b); printf("%a\n", busy(1.5, 2.5, 3.5)); mixed(0.75, at, 5, &more); printf("%lx %ld %a\n", at[0], at[1], more);
  printf("%g %g %g %g %g %g\n", into(1.5), out_of(2.5), both_named(7, 2), single_named(4.5f), beside(9, 4), tied_named(3.5));
  return 0;
}
