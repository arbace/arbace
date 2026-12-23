/* long double and _Float128 converted to every integer type at their ends, in a static executable (doc/core/SPEC.md §12.4,
   op-corners-1223): x87's fistp of the width gcc takes for the type (16 bits for char and short, 32 for int and unsigned
   short, 64 for unsigned and long, the two steps of unsigned long, libgcc's __fixxfti and __fixunsxfti), out of whose range
   its indefinite value, the type's value its low bits; binary128's libgcc's to 32 or 64 bits, the nearest one, its low bits.
   arm64 has neither: c/exe/softfp.c's sf_fix and sf_fix128. A line a value: the results and whether FE_INVALID is raised (not
   FE_INEXACT: ci's conversions raise none). fix.out gcc 15.2.0's output: gcc -O0 -frounding-math -fsignaling-nans -std=gnu23 -static */
#include <stdio.h>
#include <fenv.h>
typedef unsigned long u64; typedef __int128 i128; typedef unsigned __int128 u128;
union L { long double v; u64 w[2]; }; union Q { _Float128 v; u64 w[2]; };
#define X(T) { feclearexcept(FE_ALL_EXCEPT); volatile T r = (T)x; int f = !!fetestexcept(FE_INVALID); printf(" %lx/%x", (u64)r, f); }
#define W(T) { feclearexcept(FE_ALL_EXCEPT); volatile T r = (T)x; int f = !!fetestexcept(FE_INVALID); printf(" %lx.%lx/%x", (u64)(r >> 64), (u64)r, f); }
#define ALL X(signed char) X(unsigned char) X(short) X(unsigned short) X(int) X(unsigned) X(long) X(u64) X(_Bool)
static void show(const char *n, long double y, int both) {
  { volatile long double x = y; printf("%s L", n); ALL W(i128) W(u128) printf("\n"); }
  if (both) { volatile _Float128 x = y; printf("%s Q", n); ALL printf("\n"); }
}
int main(void) {
  static const struct { const char *n; long double v; } t[] = {
    {"0", 0}, {"-0", -0.0L}, {"half", 0.5L}, {"-1.5", -1.5L}, {"127.5", 127.5L}, {"-128.5", -128.5L}, {"300.7", 300.7L}, {"-300", -300},
    {"32767.5", 32767.5L}, {"32768", 32768}, {"-32768.5", -32768.5L}, {"-32769", -32769}, {"65535", 65535}, {"70000", 70000},
    {"2^31-", 2147483647.5L}, {"2^31", 2147483648.0L}, {"-2^31.", -2147483648.5L}, {"3e9", 3e9L}, {"-3e9", -3e9L}, {"2^32", 4294967296.0L},
    {"2^63-", 9223372036854775807.0L}, {"2^63", 9223372036854775808.0L}, {"-2^63", -9223372036854775808.0L}, {"1e19", 1e19L}, {"2^64-", 18446744073709551615.0L},
    {"2^64", 18446744073709551616.0L}, {"-1e19", -1e19L}, {"1e30", 1e30L}, {"-1e30", -1e30L}, {"2^127", 0x1p127L}, {"2^127+", 0x1.8p127L}, {"2^128", 0x1p128L},
    {"1e40", 1e40L}, {"-1e40", -1e40L}, {"tiny", 0x1p-16445L}, {"-tiny", -0x1p-16445L} };
  for (unsigned i = 0; i < sizeof t / sizeof *t; i++) show(t[i].n, t[i].v, 1);
  static const struct { const char *n; union L v; } s[] = {
    {"inf", {.w = {1ul << 63, 0x7fff}}}, {"-inf", {.w = {1ul << 63, 0xffff}}}, {"nan", {.w = {3ul << 62, 0x7fff}}}, {"-nan", {.w = {3ul << 62, 0xffff}}},
    {"unnormal", {.w = {1ul << 62, 16383 + 5}}} };
  for (unsigned i = 0; i < 5; i++) show(s[i].n, s[i].v.v, i < 4);
  return 23;
}
