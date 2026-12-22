/* The harness of c2r-attrs.c (queue 831): calls the TU's attributed functions by their declarations, the alias by its own
   symbol (resolved to hook's definition only by the alias); the other attributes' effects are the object's (sections,
   bindings), judged apart from the run (c2r_attrs_bad). Expected: `4 40 9 12`. Arbace's own, EPL-1.0. */
#include <stdio.h>
extern int boot_level;
int init_fn(void);
int tu_run(int x);
int hook(int x);
int hook_alias(int x);
int main(void) {
  int a = init_fn();
  int b = tu_run(5);
  int c = hook(-1);
  int d = hook_alias(2);
  printf("%d %d %d %d\n", a, b, c, d);
  return 0;
}
