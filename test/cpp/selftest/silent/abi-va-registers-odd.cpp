// c-va-align-1224: a class aligned at 16 bytes that travels in registers, after one long (abi-va-registers): ci's va_arg read 1340 for 1234, then it was
// refused by name; va-closures-1225 leaves the slot before it empty
#include <stdarg.h>
#include <stdio.h>
struct alignas(16) E { long a, b; };
static long f(const char *t, ...) {
  va_list ap; va_start(ap, t);
  long x = va_arg(ap, long); E s = va_arg(ap, E); long y = va_arg(ap, long);
  va_end(ap);
  return ((x * 10 + s.a) * 10 + s.b) * 10 + y;
}
int main() { E s{2, 3}; printf("%ld\n", f("", 1L, s, 4L)); return 0; }
