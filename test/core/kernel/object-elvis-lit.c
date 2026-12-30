/* kernel-random-1226 (doc/core/SPEC.md §15.66): `x ?: y` whose x is a constant, where the value is a method's receiver: the
   variable that holds x has C's type. Arbace's own, EPL-1.0. */
/* c2r-mutant: elvis-lit */
/* c2r-text: let c2r_t1 = 128i32; */
int scaled(int k, int by) { return (128 ?: k) * by; }
unsigned long far(unsigned long k, unsigned long by) { return (0xffffffffffUL ?: k) * by; }
unsigned less(unsigned k, unsigned by) { return (0u ?: k) - by; }
long neg(long k, long by) { return (-5L ?: k) * by; }
int plain(int k) { return 7 ?: k; }
