/* A compound literal of thread storage (C23 6.5.2.5, `(static thread_local T){..}` in a function): one object a thread, set
   before the thread starts; a second thread counts from 10 again (doc/core/SPEC.md §15.26). gcc 15 -std=gnu23 -pthread and ci:
   1112 11126 13 1. cgo leaves a function that uses one machine, by name, so cf2g's function reads ci's object; c2r refuses it by
   name, and the functions naming tl (§15.27). Control thread-literal-auto (cgo's). Arbace's own, EPL-1.0.
   c2r-expect: bump not-yet compound-lit: a compound literal of thread storage: not yet
   c2r-expect: run not-yet static: the object of thread storage tl: not yet
   c2r-expect: main not-yet static: the object of thread storage tl: not yet */
#include <stdio.h>
#include <pthread.h>
static _Thread_local int tl = 1;
/* the frame with room for one more int between c and l: cgo's fault thread-literal-auto puts the literal there */
static int cstep(char *p) { return ++*p; }
static int lstep(long *p) { return ++*p; }
static int bump(void) { char c = 1; long l = 2; int r = cstep(&c) + lstep(&l) - 5; int *p = &(static thread_local int){10}; return ++*p + r; }
static void *run(void *a) { (void)a; int x = bump(); x = x * 100 + bump(); tl += 5; return (void *)(long)(x * 10 + tl); }
int main(void) { int a = bump(); a = a * 100 + bump(); pthread_t t; void *r; pthread_create(&t, 0, run, 0); pthread_join(t, &r);
  printf("%d %ld %d %d\n", a, (long)r, bump(), tl); return 0; }
