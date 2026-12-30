/* Our own writing (knative-1226): what gcc's passes know to be a constant, asked by assertions.
 * nobj-no-undef: never
 */
#define APART __attribute__((noinline))
extern void never(void) __attribute__((__error__("an assertion")));
#define MUST(c) do { if (!(c)) never(); } while (0)
/* two parcels tied together: each weight wide, or small by what is written there, and no signed byte; what is over a bag's 240 goes back */
#define FITS(w) ((__typeof__(w)) 200 < 0 ? 8 : sizeof(w) > 4 ? 4 : __builtin_constant_p((long) (w) * 3 < 900) && (long) (w) * 3 < 900 ? 5 : 0)
#define TIED(p, q) ({ __typeof__(q) other = (q); __auto_type one = (p); MUST((FITS(one) | FITS(other)) == 5); \
  one + other > 240 ? one > other ? one - other : other - one > 100 ? 1 : 2 : other; })
/* how many figures a label needs. A number given is worked out in steps, by its bits and the powers of ten, up to five figures; another is counted */
static inline __attribute__((always_inline)) int figures(unsigned long n)
{
  int least = 0;
  if (!__builtin_constant_p(n)) {
    do { n /= 10; least++; } while (n);
    return least;
  }
  if (n > 99999) return -1;
  least = (64 - __builtin_clzll(n | 1)) * 77 / 256;
  return __builtin_constant_p(n / 10) ? n < (least == 5 ? 100000 : least == 4 ? 10000 : least == 3 ? 1000 : least == 2 ? 100 : least ? 10 : 0) ? least : least + 1 : -50;
}
static inline int steps(int k) { int r = 1; if (k > 3) { r = k * 2; } else return -r; int q = r + 1; return q; }
int bags(void) { return (TIED(300 / 3, (short) 180) * 1000 + TIED((short) 290, 4 * 5)) * 1000 + TIED(sizeof(int), (unsigned char) 90); }
APART int labels(unsigned long n) {
  if (figures(7) > 1) never();
  MUST(figures(1000) == 4 && figures(999) == 3); MUST(figures(99999) == 5 && figures(100000) == -1 && figures(0) == 1);
  MUST(steps(5) == 11 && steps(2) == -1);
  return figures(n) * 100 + figures(4096);
}
/* (khost-1226) a local of a few bits, every one of its writes known */
static inline unsigned mixed(unsigned bowl, const unsigned spices) { MUST(spices < 8); return bowl * 10 + spices; }
unsigned soup(unsigned bowl, _Bool salt, int guests) {
  int spices = 1;
  if (salt) spices = 4;
  for (; guests > 2; guests -= 2) bowl += mixed(bowl, spices) % 7;
  if (guests < 2) return mixed(bowl, spices);
  spices ^= 2ul; return mixed(bowl + 5, spices); }
/* a function that, before what it gives, has an assertion of its own, whose name is known in that block alone */
static inline int tooth(const int n) {
  if (n < 2 || n > 6) { extern void blunt(void) __attribute__((__error__("no such tooth"))); blunt(); }
  return n * n + 7; }
int cut(int blank) { MUST(tooth(2) * tooth(3) % 11 == 0); return blank * tooth(6) - tooth(4); }
/* whether a parameter is a constant is all that is asked of it, through a function between */
struct fares { char zone; short child, grown; };
static inline int ticket(const int *stops, const _Bool grown, const struct fares f) {
  if (__builtin_constant_p(grown)) return (grown ? f.grown : f.child) + *stops * f.zone;
  never(); return 0; }
static inline int for_child(const struct fares f, const int *stops) { return ticket(stops, 0, f); }
static const struct fares sunday = { 3, 40, 95 };
int family(const int *stops) { return ticket(stops, 1, sunday) * 2 + for_child(sunday, stops) * 1000; }
