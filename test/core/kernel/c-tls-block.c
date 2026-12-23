/* A block-scope static of thread storage (`static thread_local int n = 10;`): one object a thread, each set to 10 when its thread
   starts (C23 6.2.4p4). cgo printed it a Go package variable, one for every thread, plain, in silence; it leaves the function machine
   now, by name, as a file-scope one, so cf2g's function reads ci's object a thread. c2r refuses it by name (doc/core/SPEC.md §15.27).
   The thread is joined before anything is printed. gcc 15 -pthread and ci: 1112 1112 13. Control tls-block (cgo's). Arbace's own,
   EPL-1.0.
   c2r-expect: bump not-yet static: the object of thread storage n: not yet */
#include <pthread.h>
#include <stdio.h>
static int bump(void) { static thread_local int n = 10; return ++n; }
static void *run(void *a) { (void)a; int x = bump(); x = x * 100 + bump(); return (void *)(long)x; }
int main(void)
{
  int a = bump(); a = a * 100 + bump();
  pthread_t t; void *r;
  if (pthread_create(&t, 0, run, 0) != 0) return 3;
  if (pthread_join(t, &r) != 0) return 4;
  printf("%d %ld %d\n", a, (long)r, bump());
  return 0;
}
