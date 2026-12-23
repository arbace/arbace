/* ci-run verdict: exit 0. A thread's stack overflow into its guard page, a SIGSEGV handler on a sigaltstack (the review of
   e2b2989a27, S1; stk-guard.c, gcc 15.2 on Linux 7.3.9): the handler runs, si_code SEGV_ACCERR (2, the guard a PROT_NONE
   mapping), si_addr in the guard, and the program leaves by _exit. ci took the guard for the stack's end (Mem.StackLo stopped
   at it) and ended the program, "stack overflow" (139), its handler never run. Checks itself. */
#define _GNU_SOURCE
#include <signal.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
static char *lo;
static size_t guard;
static void h(int s, siginfo_t *i, void *u) {
  (void)s; (void)u;
  char *a = i->si_addr;
  int in = a < lo && a >= lo - (guard ? guard : 4096);
  char msg[64];
  int n = snprintf(msg, sizeof msg, "handler ran: code %d, in the guard: %d\n", i->si_code, in);
  write(1, msg, n);
  _exit(i->si_code == 2 && in ? 0 : 1);
}
static long deep(int n) { volatile char b[1024]; memset((char *)b, n, sizeof b); return deep(n + 1) + b[n % 1024]; }
static void *run(void *x) {
  (void)x;
  static char alt[65536];
  stack_t ss = {.ss_sp = alt, .ss_size = sizeof alt};
  sigaltstack(&ss, 0);
  pthread_attr_t a; pthread_getattr_np(pthread_self(), &a);
  void *sp; size_t sz; pthread_attr_getstack(&a, &sp, &sz); pthread_attr_getguardsize(&a, &guard);
  lo = sp;
  return (void *)deep(0);
}
int main(void) {
  struct sigaction sa = {0};
  sa.sa_sigaction = h; sa.sa_flags = SA_SIGINFO | SA_ONSTACK;
  sigaction(SIGSEGV, &sa, 0);
  pthread_attr_t at; pthread_attr_init(&at); pthread_attr_setstacksize(&at, 65536);
  pthread_t t; pthread_create(&t, &at, run, 0);
  pthread_join(t, 0);
  printf("BAD not reached\n");
  return 1;
}
