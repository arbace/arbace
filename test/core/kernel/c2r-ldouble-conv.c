/* Item 481's fix round (the non-author review's F3 and F4, its probes rv481-ldconv.c and rv481-ldconv2.c): long double to
   every integer type at run time, each boundary of x86-64's table (fistp to 16, 32 or 64 bits under truncation, the type's
   value its low bits, past the width's range the integer indefinite; unsigned long long by gcc's sequence; __int128 by
   libgcc's __fixxfti and __fixunsxfti), the specials, and the 387's unsupported encodings (an unnormal, a pseudo-infinity,
   a pseudo-NaN, a pseudo-zero: an invalid operand, a NaN to the arithmetic and the comparisons, crt's qun and xunsup, item
   454; their __int128 8000... in both words, their double and float the default NaN: the second fix round's finding 2), and
   each value to double and float (f80_narrow). gcc 15.2 at -O0 and -O2 prints the integer lines (the queue's
   data/rv481-order); the double and float lines are ci's, gcc's by the re-check's r2-conv.c for the unsupported encodings.
   Controls f80-fist-hi and f80-fist-lo (fistp's bound doubled), f80-width-u16 and f80-width-u32 (unsigned short to 16 bits,
   unsigned to 32), f80-unsup-off (no encoding unsupported), f80-unsup-num (an unsupported encoding a number to the
   arithmetic and the comparisons: its __int128 rows), f80-narrow-num (an unsupported encoding narrowed as a number: unnorm,
   pinf, pnan, -pnanp, pzero's d and f).
   c2r-run: equal */
#include <stdio.h>

static long double mk(unsigned long long lo, unsigned hi) {
  long double x = 0; unsigned long long w[2] = { lo, hi };
  __builtin_memcpy(&x, w, 10);
  return x;
}

static void row(const char *what, long double x) {
  __int128 s = (__int128)x;
  unsigned __int128 u = (unsigned __int128)x;
  printf("%-8s i%d u%u s%d us%u c%d uc%u l%lld ul%llu\n", what, (int)x, (unsigned)x, (short)x, (unsigned short)x,
         (signed char)x, (unsigned char)x, (long long)x, (unsigned long long)x);
  printf("%-8s s %016llx%016llx u %016llx%016llx\n", what, (unsigned long long)(s >> 64), (unsigned long long)s,
         (unsigned long long)(u >> 64), (unsigned long long)u);
  double d = (double)x; float f = (float)x; unsigned long long db; unsigned fb;
  __builtin_memcpy(&db, &d, 8); __builtin_memcpy(&fb, &f, 4);
  printf("%-8s d %016llx f %08x\n", what, db, fb);
}

int main(void) {
  volatile long double one = 1.0L, zero = 0.0L;
  row("0.5", one * 0.5L);
  row("-0.5", -one * 0.5L);
  row("-0.99", -one * 0.99L);
  row("127.5", one * 127.5L);
  row("128", one * 128);
  row("255.9", one * 255.9L);
  row("256", one * 256);
  row("-129", -one * 129);
  row("300", one * 300);
  row("2^15-.5", one * 32767.5L);
  row("2^15", one * 32768);
  row("-2^15-.5", -one * 32768.5L);
  row("-2^15-1", -one * 32769);
  row("40000", one * 40000);
  row("65535.5", one * 65535.5L);
  row("2^16", one * 65536);
  row("70000", one * 70000);
  row("2^31-.5", one * 2147483647.5L);
  row("2^31", one * 2147483648.0L);
  row("-2^31-.5", -one * 2147483648.5L);
  row("-2^31-1", -one * 2147483649.0L);
  row("3e9", one * 3e9L);
  row("-3e9", -one * 3e9L);
  row("2^32-.5", one * 4294967295.5L);
  row("2^32", one * 4294967296.0L);
  row("2^63-1", one * 9223372036854775807.0L);
  row("2^63-.5", one * 0x1.fffffffffffffffep62L);
  row("2^63", one * 0x1p63L);
  row("-2^63", -one * 0x1p63L);
  row("-2^63-1", -one * 9223372036854775809.0L);
  row("2^64-1", one * 18446744073709551615.0L);
  row("2^64", one * 0x1p64L);
  row("2^64+2^12", one * 0x1.0000000000000002p64L);
  row("-2^64", -one * 0x1p64L);
  row("2^127-", one * 0x1.fffffffffffffffep126L);
  row("-2^127", -one * 0x1p127L);
  row("-2^127-", -one * 0x1.0000000000000002p127L);
  row("2^128", one * 0x1p128L);
  row("1e300", one * 1e300L);
  row("inf", one / zero);
  row("-inf", -one / zero);
  row("nan", zero / zero);
  row("+nan", __builtin_nanl("") * one);
  row("denorm", one * 0x1p-16440L);
  row("-denorm", -one * 0x1p-16440L);
  row("-0", -zero);
  /* the 387's unsupported encodings and a pseudo-denormal (memcpy'd bits) */
  row("pdenorm", mk(0x8000000000000000ULL, 0));
  row("-pdenorm", mk(0x8000000000000000ULL, 0x8000));
  row("unnorm", mk(0x4000000000000000ULL, 0x3fff));
  row("-unnorm", mk(0x4000000000000000ULL, 0xbfff));
  row("unnormbig", mk(0x4000000000000000ULL, 0x403f));
  row("pinf", mk(0, 0x7fff));
  row("pnan", mk(0x4000000000000000ULL, 0x7fff));
  row("-pnanp", mk(0x4000000000000123ULL, 0xffff));
  row("pzero", mk(0, 0x3fff));
  return 0;
}
