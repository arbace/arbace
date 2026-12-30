/* a64-value.c's harness: each function called by gcc's side of the calling rules */
#include <stdio.h>
struct one { unsigned char a, b, c; }; struct two { long a, b; }; struct three { long a, b, c; }; struct quad { __int128 v; };
union both { __int128 v; long w[2]; }; struct bits { unsigned int lo : 3, hi : 13; short s; }; struct none { };
long two_sum(int, struct two); struct two two_make(long, long); long three_sum(struct three, int); struct three three_make(long, long, long);
struct one one_turn(struct one); struct bits bits_up(struct bits); __int128 mul(int, __int128); struct quad quad_neg(int, struct quad); union both both_swap(int, union both); int after_none(struct none, int);
long spill(long, long, long, long, long, long, long, struct two, long); _Bool low(unsigned long); short narrow(long);
void keep(struct three (*)(long, long, long)); long kept_sum(void);
int main(void) {
  struct two t = two_make(3, 40); struct three h = three_make(1, 2, 3); struct one o = one_turn((struct one){ 1, 2, 3 });
  struct bits b = bits_up((struct bits){ 5, 8191, 12 }); __int128 m = mul(-3, (__int128)1 << 70); struct quad q = quad_neg(9, (struct quad){ (__int128)5 << 64 });
  printf("two %ld %ld %ld\n", two_sum(2, t), t.a, t.b);
  printf("three %ld %ld %ld %ld\n", three_sum(h, 5), h.a, h.b, h.c);
  printf("one %d %d %d\n", o.a, o.b, o.c);
  printf("bits %u %u %d\n", b.lo, b.hi, b.s);
  printf("mul %ld %lu\n", (long)(m >> 64), (unsigned long)m);
  printf("quad %ld %lu\n", (long)(q.v >> 64), (unsigned long)q.v);
  union both u = both_swap(1, (union both){ .w = { 10, 20 } }); printf("both %ld %ld\n", u.w[0], u.w[1]);
  printf("none %d\n", after_none((struct none){}, 4));
  printf("spill %ld\n", spill(1, 2, 3, 4, 5, 6, 7, (struct two){ 8, 9 }, 10));
  printf("narrow %d %d %d\n", low(256), low(0), narrow(0x18001));
  keep(three_make); printf("kept %ld\n", kept_sum());
  return 0;
}
