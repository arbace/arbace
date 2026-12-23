/* ci-run verdict: exit 139. A thread's stack overflow into its guard page with no SIGSEGV handler: the default action ends the
   program, status 139, as Linux's (the review of e2b2989a27, S1: with Mem.StackLo walking through the guard, the access into
   it is the fault, no longer ci's "stack overflow"; stack-guard-handler.c's handler runs). Checks itself (gcc's run on x86-64
   to confirm). */
#include <stdio.h>
#include <string.h>
#include <pthread.h>
static long deep(int n) { volatile char b[1024]; memset((char *)b, n, sizeof b); return deep(n + 1) + b[n % 1024]; }
static void *run(void *x) { (void)x; return (void *)deep(0); }
int main(void) {
  pthread_attr_t at; pthread_attr_init(&at); pthread_attr_setstacksize(&at, 65536);
  pthread_t t;
  pthread_create(&t, &at, run, 0);
  pthread_join(t, 0);
  printf("not reached\n");
  return 1;
}
