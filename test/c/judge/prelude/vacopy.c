#include <stdarg.h>
#define CP(a, b) __builtin_va_copy (a, b); int z = 0
static int f (int n, ...)
{
  va_list ap, aq; va_start (ap, n); CP (aq, ap);
  int x = va_arg (ap, int), y = va_arg (aq, int); va_end (ap); va_end (aq);
  return x * 10 + y + z;
}
int main (void) { return f (1, 4, 5) != 44; }
