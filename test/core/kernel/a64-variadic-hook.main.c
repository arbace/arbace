/* a64-variadic-hook.c's harness, plain C (doc/core/SPEC.md §15.65); a64-variadic-hook.out is gcc 15.2.0's for x86-64: no line of it hangs on the machine. Arbace's own, EPL-1.0. */
#include <stdarg.h>
#include <stdio.h>
struct post { int (*all)(int *, va_list); int (*one)(va_list *, int); };
void open_post(struct post *); int sorted(struct post *, int, ...);
static int most(int *n, va_list bags) { int top = 0; while (--*n >= 0) { int b = va_arg(bags, int); if (b > top) top = b; } return top; }
int main(void) {
  struct post p; open_post(&p);
  printf("sorted %d\n", sorted(&p, 4, 3, 1, 0, 1));
  printf("many %d\n", sorted(&p, 11, 2, 1, 1, 0, 0, 1, 0, 1, 1, 0, 1));
  p.all = most; printf("most %d\n", sorted(&p, 5, 1, 7, 40, 12, 9));
  return 0;
}
