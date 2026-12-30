/* The harness of object-asm-imm.c. Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <stdlib.h>

struct shelf { int number; };
extern int __start_asked_for[], __stop_asked_for[];
int shift_all(int), sweet(void), spooned(void), empty_jars(void), full_told(void), empty_told(void);
long add_all(long);
const struct shelf *the_shelf(void);

static int by_number(const void *a, const void *b) { return *(const int *)a - *(const int *)b; }

int main(void) {
  printf("%d\n%d %d %d\n%d %d\n%ld\n%d\n", shift_all(2), sweet(), spooned(), empty_jars(), full_told(), empty_told(), add_all(10), the_shelf()->number);
  int asked[64], n = 0;
  for (int *a = __start_asked_for; a < __stop_asked_for && n < 64; a++) asked[n++] = *a;
  qsort(asked, n, sizeof *asked, by_number);
  /* gcc may copy a statement: each number once */
  for (int i = 0; i < n; i++) if (!i || asked[i] != asked[i - 1]) printf("%d ", asked[i]);
  puts("");
  return 0;
}
