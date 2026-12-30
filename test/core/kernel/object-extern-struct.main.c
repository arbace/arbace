/* object-extern-struct.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
struct shop { int city; };
struct sale { long price; int pieces; struct shop *where; };
union coupon { int percent; char code[4]; };
long price(int day);
int coupons(int n);
long weekend(struct sale *s, int day) { return s->price * s->pieces - day - s->where->city; }
long winter(struct sale *s, int day) { return s->price / 2 + day; }
int valid(union coupon *c) { return c->percent > 20; }
long total(long (*rule)(struct sale *, int), int day) { struct shop w = { 3 }; struct sale s = { 100, 4, &w }; return rule(&s, day); }
int count(int (*check)(union coupon *), int n) { int k = 0; for (int i = 0; i < n; i++) { union coupon c = { i * 10 }; k += check(&c); } return k; }
int main(void) {
  for (int d = 0; d < 7; d++) printf("%ld ", price(d));
  printf("%d %d\n", coupons(2), coupons(9));
  return 0;
}
