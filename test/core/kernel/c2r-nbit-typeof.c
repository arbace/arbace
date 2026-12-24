/* Variables of a wide bit-field's own type, which typeof tells: 40 bits, so an assignment, an update and an initializer keep 40, and what is
   computed from them is (doc/core/SPEC.md §15.28). Until c2r-bits-1224 c2r and cgo gave them the field's declared type and printed
   `t ffffffffffffffff`. An array of the type is not yet, by name: the unit's types hold no such one (c2r-nbit-array.c). A _Bool's update,
   the short form of ?:, a switch and a call's parameter at the field's own width.
   c2r-run: equal
   Arbace's own, EPL-1.0. */
#include <stdio.h>
struct s { unsigned long long b : 40; long long i : 40; unsigned long long h : 36; };
static struct s S = {2, -3, 5};
typedef typeof(S.b + 0) u40;
typedef typeof(S.i + 0) i40;
static u40 gu = -1;
static unsigned long long gn = ~(u40)1;
static u40 id(u40 x) { return x + 1; }
static i40 neg(i40 x) { return -x; }
static int sw(struct s *p) { switch (p->b) { case -1: return 1; case 7: return 2; default: return 3; } }
int main(void) {
  struct s s = S;
  typeof(s.b + 0) t = -1; printf("t %llx\n", (unsigned long long)t);
  t += 2; printf("t += 2 %llx\n", (unsigned long long)t);
  t -= 3; printf("t -= 3 %llx\n", (unsigned long long)t);
  t++; ++t; printf("t++ %llx\n", (unsigned long long)t);
  t = 1; t <<= 39; printf("<<= %llx %llx\n", (unsigned long long)t, (unsigned long long)(t << 1));
  t *= 3; printf("*= %llx\n", (unsigned long long)t);
  printf("(t = -5) %llx\n", (unsigned long long)(t = -5));
  printf("t++ value %llx, ", (unsigned long long)t++); printf("then %llx\n", (unsigned long long)t);
  t = -1; printf("t++ wraps %llx ", (unsigned long long)t++); printf("%llx\n", (unsigned long long)t);
  i40 i = -7; printf("i %lld %d\n", (long long)i, i < 0);
  i = 0xffffffffffLL; printf("i = %lld\n", (long long)i);
  i /= 2; i -= 9; printf("i / %lld %lld\n", (long long)i, (long long)(i >> 1));
  printf("gu %llx %llx\n", (unsigned long long)gu, (unsigned long long)(gu + 1));
  gu++; printf("gu %llx\n", (unsigned long long)gu);
  printf("id %llx neg %lld\n", (unsigned long long)id(-1), (long long)neg(12));
  u40 *p = &t; *p = 0; --*p; printf("*p %llx\n", (unsigned long long)*p);
  s.b = -1; printf("~ %llx - %llx\n", (unsigned long long)~s.b, (unsigned long long)-s.b);
  printf("s.b ?: %llx %llx\n", (unsigned long long)(s.b ?: -1), (unsigned long long)((s.b + 1) ?: -2));
  _Bool b = 1; b += s.b; printf("b %d\n", b); b = 0; b += s.b; printf("b %d\n", b);
  unsigned long long w = 1; w += s.b; printf("w %llx\n", w); w = 5; w += (s.b + s.b); printf("w %llx\n", w);
  int k = 3; k += s.b; printf("k %d\n", k); k = 100; k /= s.h; printf("k %d\n", k); k = -1; k /= s.b; printf("k / %d\n", k);
  printf("max %llx cmp %d %d\n", (unsigned long long)(s.b + s.h), s.i > -1, s.i < s.b);
  printf("%d", sw(&s)); s.b = 7; printf("%d", sw(&s)); s.b = 8; printf("%d\n", sw(&s));
  s.b = 1; double d = s.b - 2; printf("d %.0f\n", d); float f = -s.b; printf("f %.0f\n", f);
  printf("chain %llx\n", (unsigned long long)(t = s.b - 3));
  /* a constant's ~ and -, and a compound literal of the type: 40 bits too */
  printf("~1 %llx %llx %llx %d %.0f -1 %llx\n", (unsigned long long)~(u40)1, gn, (unsigned long long)(~(u40)1 >> 1), ~(u40)1 == 0xfffffffffe, (double)~(u40)1, (unsigned long long)-(u40)1);
  printf("literal %llx %llx %llx %lld %llx\n", (unsigned long long)(((u40){-1}) + 1), (unsigned long long)(((u40){-1}) - 1), (unsigned long long)(u40){s.b - 2}, (long long)(((i40){-1}) * 2), ((unsigned long long){-1}) + 1);
  printf("_Bool %d %d %d %d\n", (_Bool){2} + 1, (_Bool){0.5}, (_Bool){(u40){256}}, (_Bool){0} - 1);
  u40 *q = &(u40){-1}; ++*q; printf("*q %llx\n", (unsigned long long)*q);
  return 0; }
