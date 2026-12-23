/* ci-run verdict: exit 0. sigaltstack(2) as Linux answers it: none at first (SS_DISABLE), the stack set and given back as old,
   EINVAL for a bad mode, ENOMEM below MINSIGSTKSZ; a handler under SA_ONSTACK runs on it (its local inside the stack, ss_flags
   SS_ONSTACK there, a change EPERM), one without SA_ONSTACK on the thread's own stack; a new thread starts with none. crt's
   sigaltstack answered 0 and kept nothing, every handler on the main thread's stack (leftovers-1223, crt-signals). Checks
   itself (gcc's run on x86-64 to confirm). */
#define _GNU_SOURCE
#include <stdio.h>
#include <errno.h>
#include <pthread.h>
#include <signal.h>
#include <string.h>
#include <unistd.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static long res(long r) { return r < 0 ? -errno : r; }
static char alt[65536];
static volatile int onalt, flags, eperm;
static void h(int s) {
  volatile char here = 0;
  stack_t cur, nw = {.ss_sp = alt, .ss_size = sizeof alt};
  (void)s;
  onalt = (char *)&here >= alt && (char *)&here < alt + sizeof alt;
  sigaltstack(0, &cur);
  flags = cur.ss_flags;
  eperm = res(sigaltstack(&nw, 0));
}
static long tflags;
static void *run(void *a) {
  stack_t cur;
  (void)a;
  sigaltstack(0, &cur);
  tflags = cur.ss_flags;
  return 0;
}
int main(void) {
  stack_t ss = {0}, old;
  struct sigaction sa = {0};
  pthread_t t;
  memset(&old, 0x55, sizeof old);
  want("none at first", res(sigaltstack(0, &old)), 0);
  want("  ss_flags SS_DISABLE", old.ss_flags, SS_DISABLE);
  ss.ss_sp = alt; ss.ss_size = 1024;
  want("ss_size 1024: ENOMEM", res(sigaltstack(&ss, 0)), -ENOMEM);
  ss.ss_size = sizeof alt; ss.ss_flags = 4;
  want("ss_flags 4: EINVAL", res(sigaltstack(&ss, 0)), -EINVAL);
  ss.ss_flags = 0;
  want("set", res(sigaltstack(&ss, 0)), 0);
  memset(&old, 0x55, sizeof old);
  sigaltstack(0, &old);
  want("  given back: its ss_sp", old.ss_sp == alt, 1);
  want("  its ss_size", old.ss_size, sizeof alt);
  want("  its ss_flags", old.ss_flags, 0);
  sa.sa_handler = h;
  sa.sa_flags = SA_ONSTACK;
  sigaction(SIGUSR1, &sa, 0);
  raise(SIGUSR1);
  printf("a handler under SA_ONSTACK\n");
  want("  on the stack", onalt, 1);
  want("  ss_flags SS_ONSTACK there", flags, SS_ONSTACK);
  want("  a change there: EPERM", eperm, -EPERM);
  sa.sa_flags = 0;
  sigaction(SIGUSR1, &sa, 0);
  raise(SIGUSR1);
  printf("a handler without SA_ONSTACK\n");
  want("  on the stack", onalt, 0);
  want("  ss_flags", flags, 0);
  pthread_create(&t, 0, run, 0);
  pthread_join(t, 0);
  want("a new thread's: SS_DISABLE", tflags, SS_DISABLE);
  ss.ss_flags = SS_DISABLE;
  want("SS_DISABLE", res(sigaltstack(&ss, 0)), 0);
  sigaltstack(0, &old);
  want("  then ss_flags", old.ss_flags, SS_DISABLE);
  return bad;
}
