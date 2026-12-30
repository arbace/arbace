/* Our own writing (kclean3-1228): a function in the place of its call weighs on the scale it is handed, or guesses where there is none. The caller's own scale is
 * there: the guess is no code, nor is its call.
 * nobj-with: --place
 * nobj-no-undef: guess
 * nobj-mutant: frame-null
 */
struct scale { int pans[2]; long rest; };
extern int guess(int stones);
extern void settle(struct scale *s);
static inline __attribute__((always_inline)) int weighed(struct scale *s, int stones) {
  if (!s) return guess(stones);
  s->pans[1] = stones;
  settle(s);
  return s->pans[0] - s->pans[1];
}
int market(int k) { struct scale own = { .rest = 5 }; int w = weighed(&own, k * 3); return w * 100 + (int)own.rest; }
int lent(const struct scale *s, int k) { return !s ? 60 - k : s->pans[k & 1]; }
