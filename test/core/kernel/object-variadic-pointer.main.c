/* object-variadic-pointer.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdarg.h>
#include <stdio.h>
typedef int say_t(const char *f, ...);
extern int touched;
int through(say_t *say, short n), by_member(int n), choose(int v), own_through(void), named(int n), named_fixed(void);
void named_only(void);
int loud(const char *f, ...) { va_list ap; va_start(ap, f); printf("loud: "); int r = vprintf(f, ap); va_end(ap); return r; }
int quiet(const char *f, ...) { va_list ap; va_start(ap, f); printf("quiet: "); int r = vprintf(f, ap); va_end(ap); return -r; }
int step(int by) { return by * 100 + touched; }
int main(void) {
  printf("%d\n", through(loud, -3));
  printf("%d\n", through(0, 1));
  printf("%d\n", by_member(4));
  printf("%d\n", choose(0));
  printf("%d\n", choose(9));
  printf("%d\n", by_member(5));
  printf("%d\n", own_through());
  printf("%d\n", named(6));
  printf("%d %d\n", named_fixed(), touched);
  named_only();
  printf("%d\n", touched);
  return 0;
}
