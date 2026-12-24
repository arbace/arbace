/* ci-run verdict: exit 0. What gcc 15.2 takes of a builtin's operands where a default had answered (c2r-silent-1224):
   __builtin_classify_type of a _Bool (promoted: an integer's 1), a vector (19), the floating types C2y and GNU add and the
   decimal ones (8), nullptr (-1) and a wide bit-field's own type (1, a _BitInt's 18); __builtin_assume_aligned's offset evaluated; __builtin_OP_overflow_p held to a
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
int main(void) {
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
