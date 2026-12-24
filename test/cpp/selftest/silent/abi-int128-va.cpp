// va_arg of `struct S1 { __int128 v; }` (main's clang++ answer on abi-review, queue 967ade8a2e): clang's code reads it from the
// overflow area rounded up to 16, where its caller put it (`ptr byval([16 x i8]) align 16`, abi-int128-stack.cpp). The IR does the
// same, and its lowered C keeps a byval's alignment since cpp-loud-1224, so gcc's build is right too (test/cpp/codegen/va-arg-overaligned.cpp).
// ci lays variadic arguments every 8 bytes, unpadded: va(5, ...)'s two would be read from the wrong slot there, so ci's build refuses the call by
// name (class va-align, arbace.c.build; the evaluators' and the direct roads' the same) until ci rounds by the type's alignment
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
