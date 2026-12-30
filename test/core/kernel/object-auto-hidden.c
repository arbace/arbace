/* kernel-random-1226 (doc/core/SPEC.md §15.66): a statement expression in an __auto_type object's initializer declares the object's
   name for itself, as a macro used in its own argument does. Arbace's own, EPL-1.0. */
/* c2r-mutant: auto-hidden */
#define CARRIED(x) ({ __auto_type sum_ = (x); sum_ + (sum_ >> 3); })
int once(int n) { return CARRIED(CARRIED(n * 5)); }
int beside(int n) { return CARRIED(n + CARRIED(30)); }
long thrice(long n) { return CARRIED(CARRIED(n * 9) - CARRIED(CARRIED(n))); }
int other(int n) { __auto_type r_ = ({ short r_ = n; r_ + 1; }); return r_; }
int block(int n) { __auto_type r_ = ({ int c = n; { int r_ = 5; c += r_; } c; }); return r_; }
