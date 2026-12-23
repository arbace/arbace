/* ci-run verdict: exit 142. An interval timer armed through syscall() alone (the program names no function of cf2g's watch
   names) and a spin with no call: SIGALRM's default action ends the program at the expiry, status 142, as on Linux. cf2g's
   loops counted only in a program naming sigaction, setitimer, a thread's start or their kin, and this spin went on (the
   reading of crt-signals-1223's smaller notes: F2's class by another door). */
#define _GNU_SOURCE
#include <stdio.h>
#include <sys/syscall.h>
#include <sys/time.h>
#include <unistd.h>
static volatile long n;
int main(void) {
  struct itimerval t = {{0, 0}, {0, 50000}};
  if (syscall(SYS_setitimer, ITIMER_REAL, &t, 0)) { puts("setitimer"); return 1; }
  puts("armed");
  fflush(stdout);
  while (n >= 0)
    n++;
  return 0;
}
