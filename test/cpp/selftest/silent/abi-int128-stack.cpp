// main's clang++ answer on abi-review (queue 967ade8a2e): clang passes `struct S1 { __int128 v; }` as an i128, the route as its two
// INTEGER eightbytes. The two are one in registers (rdi:rsi), and, with fewer than two integer registers left, clang's i128 goes to the
// stack whole at a multiple of 16, as the route's `ptr byval([16 x i8]) align 16` does (the .sig): never align 8, never split. This
// row asks for it after five ints, and after one more int with a second S1, called and defined here (abi-int128-va.cpp its va_arg).
// The .sig is the route's, ours since 4ed9bd0550 and nothing changed for this row; val and mk clang writes with i128 (i128, ret i128).
#include <stdio.h>
struct S1 { __int128 v; };
static S1 mk(long hi, long lo) { S1 s; s.v = ((__int128)hi << 64) + lo; return s; }
static long val(S1 s) { return (long)(s.v >> 64) * 10 + (long)s.v; }
long f6(int a, int b, int c, int d, int e, S1 s) { return a + b + c + d + e + 100 * val(s); }
long f8(int a, int b, int c, int d, int e, S1 s, int g, S1 t) { return a + b + c + d + e + g + 100 * val(s) + 10000 * val(t); }
int main() {
  printf("%ld %ld\n", f6(1, 2, 3, 4, 5, mk(1, 2)), f8(1, 2, 3, 4, 5, mk(1, 2), 6, mk(3, 4)));
  return 0;
}
