/* The harness of object-order.c: the section's entries called in their order. Arbace's own, EPL-1.0. */
#include <stdio.h>
extern int (*const __start_order_entries[])(void), (*const __stop_order_entries[])(void);
int order_count(void);
int main(void) {
  for (int (*const *p)(void) = __start_order_entries; p < __stop_order_entries; p++) printf("%d ", *p ? (*p)() : 0);
  printf("of %d\n", order_count());
  return 0;
}
