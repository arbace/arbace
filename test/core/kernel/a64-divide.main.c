/* a64-divide.c's harness, plain C: a64-divide.out is gcc 15.2.0's. Arbace's own, EPL-1.0. */
#include <setjmp.h>
#include <signal.h>
#include <stdio.h>
#define SHARES(name, type) type each_##name(type, type), left_##name(type, type);
SHARES(schar, signed char) SHARES(uchar, unsigned char) SHARES(short, short) SHARES(ushort, unsigned short) SHARES(int, int) SHARES(uint, unsigned int) SHARES(long, long)
SHARES(ulong, unsigned long) SHARES(wide, __int128) SHARES(uwide, unsigned __int128)
long keep(long, signed char); int both(int, int), of_seven(int), by_minus(int), by_none(int); unsigned long left_by_none(unsigned long);
static sigjmp_buf back;
static void stop(int s) { siglongjmp(back, 1); }
static void wide(unsigned __int128 v) { printf(" %lx:%lx", (unsigned long)(v >> 64), (unsigned long)v); }
#define SHOW(name, a, b) printf(#name " %ld %ld; %ld %ld; %ld %ld\n", (long)each_##name(a, 0), (long)left_##name(a, 0), (long)each_##name(b, -1), (long)left_##name(b, -1), (long)each_##name(a, 5), (long)left_##name(a, 5));
int main(void) {
  __int128 least = (__int128)1 << 127, some = ((__int128)5 << 64) | 9, v[4] = { 7, -7, some, -some };
  SHOW(schar, -77, -128) SHOW(uchar, 200, 255) SHOW(short, -777, -32768) SHOW(ushort, 60000, 65535) SHOW(int, -7777, -2147483647 - 1) SHOW(uint, 4000000000u, 4294967295u)
  SHOW(long, -77777777777, -9223372036854775807L - 1) SHOW(ulong, 1ul << 63, ~0ul)
  printf("wide"); for (int i = 0; i < 4; i++) { wide(each_wide(v[i], 0)); wide(left_wide(v[i], 0)); wide(each_uwide(v[i], 0)); wide(left_uwide(v[i], 0)); }
  printf("\nits least"); wide(each_wide(least, -1)); wide(left_wide(least, -1)); wide(left_wide(least, 0)); wide(each_wide(-some, 7)); wide(left_wide(-some, 7));
  printf("\n%ld %ld %d %d %d %d\n", keep(100, 0), keep(100, 7), both(9, 0), both(9, 4), of_seven(0), by_minus(-2147483647 - 1));
  int sig[4] = { SIGTRAP, SIGABRT, SIGILL, SIGFPE }; struct sigaction a = { .sa_handler = stop };
  for (int i = 0; i < 4; i++) sigaction(sig[i], &a, 0);
  if (sigsetjmp(back, 1)) puts("stops"); else printf("%d\n", by_none(8));
  if (sigsetjmp(back, 1)) puts("stops"); else printf("%lu\n", left_by_none(8));
  return 0;
}
