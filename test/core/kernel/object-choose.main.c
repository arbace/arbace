#include <limits.h>
#include <stdio.h>
#ifndef PICK                    /* (c2r-choose.c holds both files) */
struct two { int a, b; };
#endif
long long far_ll(long long); long far_l(long); int far_i(int); int far_s(short); int far_sc(signed char); int far_c(char);
int far_uc(unsigned char); unsigned far_u(unsigned); double far_d(double); int initial(int); int argument(int); int condition(int);
int once(int); void put(int *); void put_back(int *); int place(int); int member(struct two *); int element(int); int called(int);
int by_type(int); int by_type_member(struct two *); int by_type_later(int); unsigned by_type_later_yet(unsigned); int by_type_other(int); int later(int); unsigned later_yet(unsigned); int measured(const char *); int sized(unsigned long); int first(int); int second(int); int conditions(int); int objects(int); int words(int); int taken(int); extern int row[2];
static int bad;
static void want(const char *what, long long got, long long exp) {
  printf("%s %lld\n", what, got); if (got != exp) { printf("BAD %s: want %lld\n", what, exp); bad = 1; }
}
int main(void) {
  /* the least of int, long and long long has no positive one: the next */
  want("ll least+1", far_ll(LLONG_MIN + 1), LLONG_MAX); want("ll greatest", far_ll(LLONG_MAX), LLONG_MAX); want("ll", far_ll(-5000000000), 5000000000);
  want("l least+1", far_l(LONG_MIN + 1), LONG_MAX); want("l greatest", far_l(LONG_MAX), LONG_MAX);
  want("i least+1", far_i(INT_MIN + 1), INT_MAX); want("i greatest", far_i(INT_MAX), INT_MAX); want("i 0", far_i(0), 0);
  want("s least", far_s(SHRT_MIN), 32768); want("s greatest", far_s(SHRT_MAX), 32767);
  want("sc least", far_sc(SCHAR_MIN), 128); want("sc greatest", far_sc(SCHAR_MAX), 127);
  want("c 0x80", far_c((char) 0x80), 128); want("c 0xff", far_c((char) 0xff), 1); want("c 127", far_c(127), 127);
  want("uc 0", far_uc(0), 0); want("uc greatest", far_uc(UCHAR_MAX), 255); want("u greatest", far_u(UINT_MAX), UINT_MAX);
  want("d", (long long) (far_d(-2.5) * 10), 25);
  want("initial", initial(-3), 433); want("argument", argument(-7), 20); want("condition", condition(-3), 2); want("condition 12", condition(12), -1);
  want("once", once(-9), 84);
  int v = 0; put(&v); want("put", v, 12); put_back(&v); want("put_back", v, 15);
  struct two t = { 3, 4 }; want("place", place(4), 222); want("member", member(&t), 35); want("not written", t.b, 4);
  want("element", element(2), 612); want("called", called(-8), 8);
  want("by type", by_type(4), 222); want("by type, member", by_type_member(&t), 35); want("by type, not written", t.b, 4);
  want("by type, later", by_type_later(1), 22); want("by type, later yet", by_type_later_yet(1), 23); want("by type, other", by_type_other(4), 9);
  want("later", later(1), 22); want("later yet", later_yet(1), 23);
  want("measured", measured("four"), 2420); want("sized", sized(9), 240); want("sized 1", sized(1), 40);
  want("first", first(3), 3); want("second", second(3), 4); want("conditions", conditions(1), 4321);
  want("objects", objects(1), 6909); want("objects again", objects(0), 7808); want("row", row[1], 9);
  want("words", words(2), 666); want("taken", taken(-8), 17);
  return bad;
}
