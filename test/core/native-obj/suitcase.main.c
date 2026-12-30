/* Our own writing. */
#include <stdio.h>
#include <stdlib.h>
long summer(const char *, long), winter(const char *, long), empty(long);
long lift(const char *p, long n) { long s = 0; for (long i = 0; i < n; i++) s = s * 3 + p[i]; return s; }
#ifdef __aarch64__
unsigned long __stack_chk_guard = 0x33445566778800;
void __stack_chk_fail(void) { printf("noticed\n"); exit(0); }
#else
#include <signal.h>
#include <unistd.h>
static void fault(int s) { write(1, "noticed\n", 8); _exit(0); }
#endif
int main(int argc, char **argv) {
  static const char things[64] = "socks, a brush, two books and a hat for the rain, one umbrella";
  for (long n = 0; n <= 16; n += 4) printf("%ld %ld %ld\n", summer(things, n), winter(things, n), empty(n));
#ifndef __aarch64__
  signal(SIGSEGV, fault); signal(SIGILL, fault); signal(SIGABRT, fault); fflush(stdout);
#endif
  winter(things, 40); printf("nothing noticed\n");
  return 0;
}
