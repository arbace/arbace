// The floating exceptions are a thread's own (its MXCSR on Linux): a new thread starts from its creator's, a signal handler from
// none, and the interrupted code has its own back. own.gcc: gcc 15.2's output at -O0
#define _GNU_SOURCE
#include <fenv.h>
#include <pthread.h>
#include <signal.h>
#include <stdio.h>
#include <unistd.h>
static volatile double one = 1, three = 3, zero = 0, r; static volatile int in, go, seen, stop;
static void h(int s) { in = fetestexcept(FE_ALL_EXCEPT); r = one / zero; seen = fetestexcept(FE_ALL_EXCEPT); }
static void c(int s) { feclearexcept(FE_ALL_EXCEPT); }
static void *t1(void *a) { in = fetestexcept(FE_ALL_EXCEPT); r = one / zero; seen = fetestexcept(FE_ALL_EXCEPT); return 0; }
static void *t2(void *a) { while (!stop) r = one / three; return 0; }
static void *t3(void *a) { while (!stop) feclearexcept(FE_ALL_EXCEPT); return 0; }
int main(void) {
  pthread_t t; int bad = 0;
  signal(SIGUSR1, h), signal(SIGUSR2, c);
  feclearexcept(FE_ALL_EXCEPT), r = one / three; raise(SIGUSR1);
  printf("handler: enters with %x, sees its own %x, after it %x\n", in, seen, fetestexcept(FE_ALL_EXCEPT));
  raise(SIGUSR2); printf("a handler clears: after it %x\n", fetestexcept(FE_ALL_EXCEPT));
  pthread_create(&t, 0, t1, 0), pthread_join(t, 0);
  printf("thread: enters with %x, has %x, main keeps %x\n", in, seen, fetestexcept(FE_ALL_EXCEPT));
  feclearexcept(FE_ALL_EXCEPT), pthread_create(&t, 0, t2, 0);
  for (int i = 0; i < 30; i++) usleep(1000), bad += fetestexcept(FE_ALL_EXCEPT) != 0;
  stop = 1, pthread_join(t, 0), printf("main beside a computing thread: %d of 30 wrong\n", bad);
  stop = bad = 0, r = one / three, pthread_create(&t, 0, t3, 0);
  for (int i = 0; i < 30; i++) usleep(1000), bad += fetestexcept(FE_ALL_EXCEPT) != FE_INEXACT;
  stop = 1, pthread_join(t, 0), printf("main beside a clearing thread: %d of 30 wrong\n", bad);
}
