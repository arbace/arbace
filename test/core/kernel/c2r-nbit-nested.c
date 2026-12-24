/* The rows of c2r-nbit.c's kind that ci computes at the declared type (doc/core/SPEC.md §15.28): the result of an operation on a
   bit-field wider than int has gcc's N-bit type too, so has a comma's, a statement expression's and a conditional's, a switch's
   constants are converted to it, and typeof tells it. In no list: c2r-sample holds a run to ci's. When ci has gcc's answers
   (c-silent-4-1223) it goes into the sample's list with the pin `run: equal`. gcc 15.2's output, -O0 and -O2, is
   c2r-nbit-nested.out; c2r's Rust, by rustc debug and -O, gives it but for the last line, typeof's, the checker's type.
   Arbace's own, EPL-1.0. */
#include <stdio.h>
typedef unsigned long long U; typedef long long S;
struct s { U a : 2; U b : 40; U c : 22; S i : 40; U u33 : 33; };
#define P(x) printf("%s %llx\n", #x, (U)(x))
#define C(x) printf("%s %d\n", #x, (x) != 0)
#define D(x) printf("%s %g\n", #x, (double)(x))
static int plain(struct s *p, int n) {
  switch (p->b - n) { case -1: return 1; case -9 ... -5: return 2; case 0: return 3; default: return 4; } }
static int entered(struct s *p, int n) {
  if (n > 3) goto in;
  switch (p->b - n) { case -1: for (;;) { n--; if (n < 0) return 10 + n; case 5: in: n -= 2; } default: return 4; } }
static int mixed(struct s *p) { switch (p->i + p->b) { case -3: return 1; default: return 0; } }
int main(void) {
  volatile int one = 1, eight = 8;
  struct s s = {1, 2, 3, -5, 0x1ffffffffULL}, *p = &s; long l = -7;
  P(p->b - 8 + 8); P(eight - s.b * 5); P(~s.b); P(~s.u33); P((s.b - 3) * 2); P(((s.u33 + 1) - 1) >> 32); P((s.b - 3) + s.u33);
  P(one ? -1 : s.b); P((one, s.b) - 3); P(({ s.b; }) - 3); D((s.i - s.u33) / 3);
  P((l + s.b) / 2); P((l * s.b) >> 1); C(l + s.b < 0); P((one ? l : s.b) / 2);
  for (int n = 0; n < 12; n++) printf("switch %d %d\n", plain(p, n), entered(p, n));
  printf("switch %d\n", mixed(p));
  { typeof(s.b + 0) t = -1; P(t); }
  return 0;
}
