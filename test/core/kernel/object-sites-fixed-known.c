/* An assertion on a length that is a local's constant, called under a condition that compares that very local: `int n = 8; if (n == sizeof (t->key)) .. cut_in (t->key, n)`. The condition fixes nothing, for the
   number is there without it: gcc 15.2 has the question of `cut_in` answered and calls no `past`; so has c2r, by its reading alone. Judged with object-sites-fixed-known.main.c. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fstrict-flex-arrays=3 */
/* c2r-told: ok, whole; 1 assertion that c2r reads gcc doesn't know the number of: no object says so; 1 trap where a call of assertions would stand */
/* c2r-mutant: sites-fixed-known */
typedef unsigned long size;
#define KNOWN(x) __builtin_constant_p(x)
#define ROOM(p) __builtin_dynamic_object_size(p, 0)
void past(void) __attribute__((__error__("past the key")));
int notches(const char *key, size n);
int punches;
struct tag { char kind, key[8]; };
struct card { short room; char kind, key[8], rest[]; };
struct deck { int n; struct card *top; };
/* a key's notches, and the punch that a longer key than there is room for would need */
static inline __attribute__((__always_inline__)) int cut_in(const char *key, size n) {
  const size room = ROOM(key);
  int deep = notches(key, n);
  if (KNOWN(n) && KNOWN(room - n) && room < n) past();
  while (deep > 9) { deep -= 9; punches++; }
  return deep;
}
static int fits(struct card *c, struct tag *t, int want) {
  int n = sizeof(c->key);
  if (c->kind != t->kind || n != sizeof(t->key)) return 0;
  return cut_in(t->key, n) == cut_in(c->key, n) && want == n;
}
int find(struct deck *d, int at) {
  struct tag one = { 3, { 5, 1, 2, 3, 4, 6, 7, 8 } };
  if (!d->top) return -1;
  return fits(d->top, &one, 8) ? at : 0;
}
