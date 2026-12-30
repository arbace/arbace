#include <stdio.h>
#include <sys/syscall.h>
#include <unistd.h>
struct trio { int a, b, c; };
struct mix { struct trio t; unsigned low : 5, high : 11; };
struct trio whole(struct mix *); void whole_put(struct mix *, struct trio); unsigned high(struct mix *); void high_put(struct mix *, unsigned);
struct trio *part(struct mix *);
int main(void) {
  static struct mix two[2] = { { { 1, 2, 3 }, 4, 5 }, { { 11, 12, 13 }, 14, 15 } };
  syscall(SYS_arch_prctl, 0x1001, sizeof *two);
  struct trio t = whole(two); unsigned h = high(two);
  whole_put(two, (struct trio) { 7, 8, 9 }); high_put(two, 100);
  printf("%d %d %d %u, %d %d, %d %d, %d\n", t.a, t.b, t.c, h, two[0].t.a, two[0].high, two[1].t.a, two[1].high, (void *) part(two) == two);
  return 0;
}
