/* Our own writing (knative-1226): an assertion that is false by what a call gives. nobj-refused: its declaration makes an error */
extern void never(void) __attribute__((__error__("an assertion")));
static inline int bits(unsigned long n) { if (__builtin_constant_p(n)) return 64 - __builtin_clzll(n); return 0; }
int f(void) { if (!(bits(4096) <= 12)) never(); return 1; }
