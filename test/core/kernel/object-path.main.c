/* object-path.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
void trace(int v) { printf(" %d", v); }
void trace_end(void) { printf(" end\n"); }
int near_sum(int);
int walk(int);
int held_once(void);
int guard_names(int);
int turns(int);
int desc_sum(int);
int far(int);
int leaf_sum(int);
int aligned_low(int);
extern int counted;
int started(int), arch_name(int);
int arch_setup(int v) { return v * 2 + 1; }
int main(void) {
  printf("= %d\n", walk(2));
  printf("= %d\n", walk(4));
  printf("= %d\n", walk(9));
  printf("= %d\n", held_once());
  printf("= %d\n", guard_names(7));
  for (int i = 0; i < 9; i++) printf("= %d\n", turns(i));
  printf("= %d\n", desc_sum(4));
  printf("= %d\n", leaf_sum(70));
  printf("%d %d\n", aligned_low(1), aligned_low(2));
  printf("%d %d\n", counted, far(3));
  printf("%d %d\n", near_sum(1), near_sum(0));
  printf("%d %d\n", started(4), arch_name(1));
  return 0;
}
