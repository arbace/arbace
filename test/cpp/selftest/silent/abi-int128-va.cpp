// va_arg of `struct S1 { __int128 v; }` (main's clang++ answer on abi-review, queue 967ade8a2e): clang's code reads it from the
// overflow area rounded up to 16, where its caller put it (`ptr byval([16 x i8]) align 16`, abi-int128-stack.cpp). The lowered C
// passes a byval as a struct of bytes, aligned to 8 at most, and ci's overflow slots round to 8, never 16 (arbace/cpp/lower.ae's
// va_arg), so the IR right natively would read the wrong slot there: refused by name, as before, until the lowered C keeps the
// alignment. Built as recommended, not ruled by the user.
#include <stdarg.h>
#include <stdio.h>
struct S1 { __int128 v; };
static S1 mk(long hi, long lo) { S1 s; s.v = ((__int128)hi << 64) + lo; return s; }
static long val(S1 s) { return (long)(s.v >> 64) * 10 + (long)s.v; }
long va(int k, int n, ...) {
  va_list ap; va_start(ap, n);
  long r = 0;
  for (int i = 0; i < k; ++i) r += va_arg(ap, long);
  for (int i = 0; i < n; ++i) r = r * 100 + val(va_arg(ap, S1));
  va_end(ap);
  return r;
}
int main() {
  printf("%ld %ld\n", va(0, 4, mk(1, 1), mk(2, 2), mk(3, 3), mk(4, 4)), va(5, 2, 1L, 2L, 3L, 4L, 5L, mk(1, 1), mk(2, 2)));
  return 0;
}
