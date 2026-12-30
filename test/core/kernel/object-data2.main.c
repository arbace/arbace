/* object-data2.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
int sum_modes(void), empty(void), limited(void), which(unsigned), kinds(int, unsigned, char *, long), in_register(int, long), slot_sum(void);
void *taken(unsigned long); int second_of(void); extern char pool[]; extern unsigned long pool_top;
long ordered(int, ...); void *return_of(void *);
/* a dish: its name, how many, the price */
long add_up(int dishes, __builtin_va_list list) {
  long sum = 0;
  while (dishes-- > 0) { const char *name = __builtin_va_arg(list, const char *); int n = __builtin_va_arg(list, int); sum += n * __builtin_va_arg(list, long); printf("%s ", name); }
  return sum;
}
int main(void) {
  printf("%d %d\n", sum_modes(), empty());
  for (int i = 0; i < 4; i++) printf("%d ", limited());
  printf("\n%d %d %d %d %d\n", which(316), which(324), which(516), which(48), which(1));
  printf("%d %d %d\n", kinds(5, 6, "x", 7), in_register(40, 3), slot_sum());
  char *a = taken(40), *b = taken(20), *c = taken(20);
  printf("%d %d %d %d %d\n", (int)(a - pool), (int)(b - pool), c == 0, (int)(pool_top - (unsigned long)pool), second_of());
  printf("%ld\n", ordered(3, "soup", 2, 4L, "bread", 5, 1L, "fish", 1, 11L));
  printf("%d\n", return_of(pool) == pool + 1);
  return 0;
}
