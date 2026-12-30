/* object-typedef-marks.c's harness, hosted (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
extern const unsigned short word_table[3];
extern const struct { unsigned char at, by; } step_table[2];
unsigned sum(void);
int get(void *p);
void put(void *p, long v);
int main(void) {
  static _Alignas(16) unsigned char room[32] = { 9, 1, 2, 3, 4 };
  printf("%d", get(room + 1));
  put(room + 6, 0x1122334455667788);
  printf(" %d %d %d\n", room[5], room[6], room[13]);
  printf("%u %d %d %d %d\n", sum(), word_table[2], step_table[0].by, step_table[1].at, step_table[1].by);
  return 0;
}
