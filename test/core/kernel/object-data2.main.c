/* object-data2.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
int sum_modes(void), empty(void), limited(void), which(unsigned), kinds(int, unsigned, char *, long), in_register(int, long), slot_sum(void);
void *reserve(unsigned long); int second_of(void); extern char pool[]; extern unsigned long pool_end;
int twice(char *, const char *, ...); void *return_of(void *);
int main(void) {
  printf("%d %d\n", sum_modes(), empty());
  for (int i = 0; i < 4; i++) printf("%d ", limited());
  printf("\n%d %d %d %d\n", which('T' << 8 | 16), which('T' << 8 | 32), which('U' << 8 | 16), which(1));
  printf("%d %d %d\n", kinds(5, 6, "x", 7), in_register(40, 3), slot_sum());
  char *a = reserve(40), *b = reserve(20), *c = reserve(20);
  printf("%d %d %d %d %d\n", (int)(a - pool), (int)(b - pool), c == 0, (int)(pool_end - (unsigned long)pool), second_of());
  char line[64];
  printf("%d ", twice(line, "<%d %s %ld>", 7, "seven", 77L));
  printf("%s %d\n", line, return_of(line) == line + 1);
  return 0;
}
