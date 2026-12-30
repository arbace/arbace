/* A block's statics whose initializers are lists, or reach a part of an object through a constant pointer (doc/core/SPEC.md §15.39, rule 8): a clockmaker's function keeps its wheels in a table of its own, a wheel's stamp with its bytes turned about, a tooth's place by the clock's address, beside a number
   that a `static const` of the block has. Judged against gcc's object of this file, linked with object-static-again.main.c. Arbace's own, EPL-1.0. */
/* c2r-printed: wound turned */
/* c2r-mutant: static-again */
/* c2r-mutant-refused: a block-scope static's initializer not constant */
struct clock { long wound; short teeth[4]; };
struct clock clock = { 3, { 60, 12, 24, 8 } };
int turned(unsigned i) {
  static const unsigned spare = 5;
  static struct wheel { unsigned short stamp; short *tooth; struct { int by; unsigned long gap; } last; } wheels[] = {
    { __builtin_bswap16(0x0300), &(&clock)->teeth[1], { __builtin_ctz(16), &clock.teeth[3] - clock.teeth } },
    { .last = { .gap = (unsigned long)&((struct clock *)0)->teeth[2], .by = spare }, .tooth = (&clock)->teeth },
  };
  struct wheel *w = &wheels[i % 2];
  w->last.by += w->stamp;
  return *w->tooth * 1000 + w->last.by * 10 + (int)w->last.gap;
}
long wound(long more) { static long *spring = &(&clock)->wound; static long most = 63 - __builtin_clzl(1ul << 20); *spring += more; return *spring > most ? most : *spring; }
