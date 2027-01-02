/* Numbers below zero, beside a narrower one and beside a bit-field wider than int (doc/core/SPEC.md §15.55). `deg` is a short or a signed char, and -5 an int: the reading of a function's runs held the 16 or 8 bits
   that such a number has against the 32 of -5, found bits there that `deg` never has, and said that no run comes under `deg == -5`; the call of `cold`, which gcc 15.2 keeps and only warns of, was left out of the Rust's
   text without a word (mutant sites-range-bits). `crates` has 40 bits and gcc compares it with -1 in these 40, so that 40 ones are equal; c2r's readings reckoned with the 64 of its declared type, where nothing is, so the
   16 bytes that `shelf` gives then were 32 (mutant sites-own-bits). Written from that idea alone. Arbace's own. */
/* c2r-flags: -O2 */
/* c2r-mutant: sites-range-bits */
/* c2r-mutant: sites-own-bits */
#define KNOWN(x) __builtin_constant_p(x)
struct hold { unsigned long crates : 40; };
extern void cold(int) __attribute__((__warning__("below nought")));
extern char *shelf(unsigned long) __attribute__((__alloc_size__(1), __malloc__));
extern void clear(char *);
int cellar(short deg) { if ((KNOWN(deg) | 1) && deg == -5) cold(deg); return deg + 1; }
int porch(signed char deg) { if ((KNOWN(deg) | 1) && (-7 == deg || deg == -128)) cold(deg); return deg + 2; }
long room(struct hold *h) { char *p = shelf(h->crates == -1 ? 16 : 32); long n = (long)__builtin_dynamic_object_size(p, 0); clear(p); return n; }
long next(struct hold *h) { char *p = shelf(h->crates + 1 == 0 ? 8 : 24); long n = (long)__builtin_dynamic_object_size(p, 0); clear(p); return n; }
