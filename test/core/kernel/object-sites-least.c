/* A static function with a body of its own, called with blocks of several sizes, and an assertion in it on what is behind its pointer: gcc carries the range of what the calls hand into the body and sees that none is too small; the Rust is
   handed the number, and its first statement says the least that any call hands (doc/core/SPEC.md §15.56), without which LLVM keeps the trap that stands for the assertion. Here a boat is rowed, by three oars, and a race of four by its score. A size that every call hands alike, and one that the
   running program alone has, say no least. Judged with object-sites-least.main.c. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fstrict-flex-arrays=3 */
/* c2r-text: let c2r_os0_1 = c2r_os0_1.max(32); */
/* c2r-text: let c2r_os1_1 = c2r_os1_1.max(16); */
/* c2r-mutant: os-least */
#define PLACES(p) __builtin_object_size(p, 1)
void overboard(void) __attribute__((__error__("more rowers than the boat has places")));
int wind(int);
struct boat { long oars[3]; };
struct quay { struct boat moored; int ropes; };
struct score { int home[4], away[4]; };

static inline __attribute__((__always_inline__)) void aboard(unsigned long places, unsigned long crew) { if (__builtin_constant_p(crew)) { if (__builtin_constant_p(places - crew) && places < crew) overboard(); } }
/* (long enough that gcc makes no copy of a body for each call) */
#define STROKES(oar, n) for (int k = n; k > 0; k--) { oar -= wind(k * n) % 11; oar ^= wind(n + 4) + k; oar += wind(3 - k) * 5; } for (int k = 0; k < n; k++) { oar ^= wind(k - 6 * n); oar += wind(n * 2) >> 1; oar -= wind(n ^ k) * 2; }

static int rowed(struct boat *b, int n) {
  long way = b->oars[0] - b->oars[2];
  aboard(PLACES(b), sizeof *b);
  STROKES(b->oars[1], n) STROKES(b->oars[2], n)
  for (int k = 0; k < n; k++) way += b->oars[wind(k) % 3u] * 2;
  return (int)(way ^ b->oars[1]);
}
static int raced(int n, int *points) {
  int best = points[3];
  aboard(PLACES(points), 4 * sizeof *points);
  for (int k = 0; k < n; k++) points[wind(k + n) & 3] ^= k - 9;
  STROKES(points[0], n) STROKES(points[2], n)
  for (int k = 0; k < 4; k++) if (points[k] > best) best = points[k];
  return best;
}
int harbour(struct boat *b, int n) { struct quay q = { { { 4, 40, 7 } }, 2 * n }; return rowed(&q.moored, n + 2) - 10 * rowed(b, n) + q.ropes; }
int regatta(int n, int *points) { struct score s = { { 3, 1 }, { 0, 6 } }; return raced(n + 1, s.away) * 100 + raced(n, points) - s.home[0]; }
