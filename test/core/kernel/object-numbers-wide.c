/* How many bits a comparison has where a bit-field wider than int stands in it (doc/core/SPEC.md §15.55): beside an int the field's own 40, beside a long, an unsigned long or 128 bits those of the wider one, so that
   `-0x8000000001 < h->low` holds of every number and `h->high == -1L` of none, though -0x8000000001 has no 40 bits and -1 made one of 40 is the field's greatest. Two fields: the wider one's, of one width the unsigned one's.
   `cold` is a call that gcc 15.2 keeps where the comparison may be true, and only warns of. The mutant sites-own-wide cuts the literal to the field's 40 bits whatever stands beside it, as a first cure of object-numbers-below.c did
   (2026-12-31, never landed): `least` then loses its call, which the run makes. Written from gcc's reading of C's rules: that such a field has a type of its own width is gcc's, clang takes the declared one. Arbace's own. */
/* c2r-flags: -O2 */
/* c2r-mutant: sites-own-wide */
/* c2r-mutant: sites-own-bits */
#define KNOWN(x) __builtin_constant_p(x)
struct hold { unsigned long high : 40; long low : 40; long more : 50; };
extern void cold(int) __attribute__((__warning__("told")));
/* beside a long, an unsigned long, 128 bits: known whatever the field holds */
int least(struct hold *h, int n) { int t = h->more != 77 && -0x8000000001 < h->low; if ((KNOWN(n) | 1) && t) cold(1); return t; }
int most(struct hold *h, int n) { int t = h->more != 77 && h->high < 0x10000000000UL; if ((KNOWN(n) | 1) && t) cold(2); return t; }
int great(struct hold *h, int n) { int t = h->more != 77 && h->high < (__int128)0x10000000000; if ((KNOWN(n) | 1) && t) cold(3); return t; }
int both(struct hold *h, int n) { int t = h->more != 77 && h->low != 0x8000000001 && h->high > -1L; if ((KNOWN(n) | 1) && t) cold(13); return t; }
int low(struct hold *h, int n) { int t = -0x8000000001 < h->low || h->more == 77; if ((KNOWN(n) | 1) && !t) cold(12); return t; }
int none(struct hold *h, int n) { int t = h->high == -1L; if ((KNOWN(n) | 1) && t) cold(4); return t; }
int never(struct hold *h, int n) { int t = h->high == (__int128)-1; if ((KNOWN(n) | 1) && t) cold(5); return t; }
/* beside a long too, and not known */
int full(struct hold *h, int n) { int t = h->low == -1L; if ((KNOWN(n) | 1) && t) cold(6); return t; }
int past(struct hold *h, int n) { int t = h->high + 1L == 0x10000000000; if ((KNOWN(n) | 1) && t) cold(7); return t; }
/* beside an int, and beside another field */
int ones(struct hold *h, int n) { int t = h->high == -1; if ((KNOWN(n) | 1) && t) cold(8); return t; }
int round(struct hold *h, int n) { int t = h->high + 1 == 0; if ((KNOWN(n) | 1) && t) cold(9); return t; }
int alike(struct hold *h, int n) { int t = h->high == h->low; if ((KNOWN(n) | 1) && t) cold(10); return t; }
int apart(struct hold *h, int n) { int t = h->more < h->high; if ((KNOWN(n) | 1) && t) cold(11); return t; }
