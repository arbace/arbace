/* Our own writing. */
#include <stdio.h>
#include <stdarg.h>
struct pair { long a, b; }; struct wide { long a[5]; };
int steps; int step(int x) { steps++; printf("step %d at %d\n", x, steps); return x * 3; }
long two(long a, long b) { return a * b; }
struct pair both(long x) { return (struct pair) { x + 1, x * 2 }; }
struct wide five(int x) { return (struct wide) { { x, x + 1, x + 2, x + 3, x + 4 } }; }
void nothing(int x) { printf("nothing %d\n", x); }
int many(int n, ...) { va_list v; va_start(v, n); int a = va_arg(v, int); long b = va_arg(v, long); va_end(v); return n * 100 + a + (int) b; }
int plain(int), through(int), does(int), some(int); long inner(int), pairs(long), fives(int); void none(int); int shifts(const void *);
int main(void) {
  for (int i = 0; i < 3; i++) { printf("%d %d %d %ld %ld %ld %d\n", plain(i), through(i), does(i), inner(i), pairs(i), fives(i), some(i)); none(i); }
  printf("%d %d %d %d\n", steps, shifts(step), shifts(many), shifts(two));
  return 0;
}
