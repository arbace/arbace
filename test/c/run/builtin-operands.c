/* ci-run verdict: exit 0. What gcc 15.2 takes of a builtin's operands where a default had answered (c2r-silent-1224):
   __builtin_classify_type of a _Bool (promoted: an integer's 1), a vector (19), the floating types C2y and GNU add and the
   decimal ones (8), nullptr (-1) and a wide bit-field's own type (1, a _BitInt's 18); __builtin_assume_aligned's offset evaluated; __builtin_expect's second
   operand dropped, its effect with it, where gcc folds the first to a constant, and evaluated elsewhere (no line but at a difference); __builtin_OP_overflow_p held to a
   bit-field third operand's own width, folded in a constant expression too, and that operand evaluated first. Its lines are
   gcc's; a difference returns 1. */
#include <stdio.h>
#include <string.h>
typedef int v4 __attribute__((vector_size(16)));
struct b { unsigned u5 : 5; int i5 : 5; unsigned long u40 : 40; int i32 : 32; unsigned long u64 : 64; _BitInt(50) b40 : 40; } g;
static constexpr struct b k = { 1, 1, 1, 1, 1, 1 };
_Bool b; enum e { E0 } e; v4 v; __float128 q; _Float32x fx; _Float16 h; _Decimal64 dd; _BitInt(9) bi; void *p; int arr[3];
static char tr[8]; static int n;
static int t(char c, int x) { tr[n++] = c; tr[n] = 0; return x; }
static int fails;
static void is(const char *what, const char *got, const char *want) {
  printf("%s: %s\n", what, got);
  if (strcmp(got, want)) fails++;
}
static int a5(int x, int y) { return __builtin_add_overflow_p(x, y, g.u5); }
static int s5(int x, int y) { return __builtin_add_overflow_p(x, y, g.i5); }
static int m40(long x, long y) { return __builtin_mul_overflow_p(x, y, g.u40); }
static int w32(long x, long y) { return __builtin_sub_overflow_p(x, y, g.i32); }
static int w64(unsigned long x, unsigned long y) { return __builtin_add_overflow_p(x, y, g.u64); }
static struct { enum e3 { F0, F3 = 3 } x : 3; } ge; /* narrower than its enum: an integer */
static int e3(int x, int y) { return __builtin_add_overflow_p(x, y, ge.x); }
_Static_assert(__builtin_add_overflow_p(20, 20, k.u5) == 1 && __builtin_add_overflow_p(20, 5, k.u5) == 0 &&
               __builtin_sub_overflow_p(-10, 7, k.i5) == 1, "the folded predicate");
static int offset(int *p, int i) { int *r = __builtin_assume_aligned(p, 16, i++); return r == p ? i : -1; }
static int ox = 5, oy = 3; static volatile int ov = 4;
static int one(void) { return 1; }
/* e's effect, z++, done DONE times */
#define EX(e, done) do { int z = 0; long r = __builtin_expect((e), z++), w = (e); if (z != (done) || r != w) printf("expect %s: %d\n", #e, z), fails++; } while (0)
static void expect(void) {
  EX(0, 0); EX(2 + 3, 0); EX(0 && ox, 0); EX(ox * 0, 0); EX(ox - ox, 0); EX((unsigned)ox >= 0, 0);
  EX((ox, 0), 1); EX(one() && 0, 1); EX(ov * 0, 1); EX(ox, 1); EX(ox > 4, 1); EX(ox ? oy != 0 : 0, 1);
  /* an address: a constant in static storage alone (expect-1228) */
  int on = oy, *at = &on; struct { int m[2]; } os = { { oy, ox } };
  EX((long)&on, 1); EX((long)&os.m[1], 1); EX((long)((char *)&on + 1), 1); EX((long)&ox, 0); EX((long)&k, 0); EX(!&on, 0); EX(at == &on, 1);
  /* two values, two answers; one answer whatever the value */
  EX(ox * 2 == 10, 1); EX(at != 0, 1); EX(ox + 1 == 2, 1); EX((ox & 3) == 1, 1); EX(ox / 5 == 1 && *at > 2, 1); EX(on * 0.5 > 1.0, 1); EX(at && *at == 3, 1);
}
int main(void) {
  expect();
  char s[99];
  sprintf(s, "%d %d %d %d %d %d %d %d %d %d %d %d %d", __builtin_classify_type(b), __builtin_classify_type(e), __builtin_classify_type(v),
          __builtin_classify_type(q), __builtin_classify_type(fx), __builtin_classify_type(h), __builtin_classify_type(dd),
          __builtin_classify_type(bi), __builtin_classify_type(nullptr), __builtin_classify_type(p), __builtin_classify_type(arr),
          __builtin_classify_type(g.u40 + 0), __builtin_classify_type(g.b40 + 0));
  is("class", s, "1 1 19 8 8 8 8 18 -1 5 5 1 18");
  _Alignas(16) int x[2] = { 5, 6 };
  sprintf(s, "%d %d", x[1], offset(x + 1, 4));
  is("offset", s, "6 5");
  sprintf(s, "%d%d %d%d%d %d%d %d%d %d%d %d%d%d", a5(20, 20), a5(20, 5), s5(10, 10), s5(-10, -6), s5(-10, -7), m40(1L << 20, 1L << 20),
          m40(1L << 19, 1L << 20), w32(1L << 31, 0), w32(1L << 31, 1), w64(-1, 1), w64(-1, 0), e3(3, 3), e3(3, 5), e3(0, -1));
  is("width", s, "10 101 10 10 10 011");
  int o = __builtin_mul_overflow_p(t('a', 2), t('b', 3), t('c', 0));
  sprintf(s, "%d %s", o, tr);
  is("order", s, "0 cab");
  return fails ? 1 : 0;
}
