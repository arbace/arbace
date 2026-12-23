/* inline's rule in a unit that starts threads (doc/core/SPEC.md §34.14): a thread spins on a flag of main's frame through a
   leaf, `ready`, while another sets it. The leaf's call is the loop's only switch point of ci's (a call): inlined, the spin
   never lets the setter run. Not defined C11 (a race on a volatile int), the shape PS6 guards. Arguments: a, the loop's one
   call; b, the loop keeps another call, on a branch the spin's turns never take. Each prints its letter and the flag. */
#include <pthread.h>
#include <stdio.h>
/* a frame in memory: never inlined, so the setter keeps its switch points on every route */
static int tick(int i) { volatile int x = i; return x + 1; }
static int ready(volatile int *f) { return *f; }
static void *setter(void *p) {
  for (int i = 0; i < 100000; i = tick(i)) ;
  *(volatile int *)p = 1;
  return 0;
}
int main(int argc, char **argv) {
  volatile int flag = 0;
  pthread_t t;
  char k = argc > 1 ? argv[1][0] : 'a';
  if (pthread_create(&t, 0, setter, (void *)&flag)) return 2;
  if (k == 'a') {
    while (!ready(&flag)) ;
  } else {
    while (!ready(&flag)) {
      if (flag == 2) puts("never");
    }
  }
  pthread_join(t, 0);
  printf("%c %d\n", k, flag);
  return 0;
}
