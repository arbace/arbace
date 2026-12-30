/* cut.c's hosted harness. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct inner { int depth; };
extern int count, first(int), second(int), kept_apart(int), measure(struct inner *);
extern const char *name_of(unsigned long);
int maybe(int x) { return x + 200; } /* the strong one */
int elsewhere(int x) { return x * 1000; }
int main(void) {
  struct inner in = { 4 };
  count = 9;
  printf("%d %d %d %d %d\n", first(1), second(2), maybe(3), kept_apart(4), measure(&in));
  printf("%s %s %d\n", name_of(1), name_of(9), measure(0));
  return 0;
}
