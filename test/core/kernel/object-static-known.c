/* A block's static made of the numbers of others that nobody writes, `static const`, which gcc takes for constants (doc/core/SPEC.md §15.3): through arithmetic, a conversion and a third one; one that is read and written is as long as
   the program runs. Judged with object-static-known.main.c. Arbace's own, EPL-1.0. */
/* c2r-printed: tiles rounds narrow */
/* c2r-mutant: static-known */
/* c2r-mutant-refused: a block-scope static's initializer not constant */
unsigned long tiles(unsigned long n) {
  static const unsigned long edge = 1UL << 40 | 12;
  static const unsigned long both = edge | 1UL << 5, rest = ~edge & 0xffff;
  static unsigned long sum = both + rest;
  sum += n; return sum ^ (edge >> 3);
}
int rounds(int n) { static const int start = -7; static int now = start * 3 - 1; return now += n; }
int narrow(void) { static const signed char low = (signed char)200; static const _Bool some = 6; static int both = low + some; return both--; }
