/* inline's rule in a unit that starts threads (doc/core/SPEC.md §34.14): a thread spins on a flag of main's frame through a
   leaf, `ready`, while another sets it. The leaf's call is the loop's only switch point of ci's (a call): inlined, the spin
   never lets the setter run. Not defined C11 (a race on a volatile int), the shape PS6 guards. Arguments: a, the loop's one
   call; b, the loop keeps another call, on a branch the spin's turns never take; c, a volatile global flag and an empty leaf,
   relax(), the loop's one call (a073's ps3); d, a loop of gotos whose one call is `ready` (a51b's F2: rule (ii)'s labeled arm).
   Each prints its letter and the flag. */
#include <pthread.h>
#include <stdio.h>
/* a frame in memory: never inlined, so the setter keeps its switch points on every route */
static int tick(int i) { volatile int x = i; return x + 1; }
static int ready(volatile int *f) { return *f; }
/* a loop of gotos: its function has a label, which rule (ii) reads as a cycle */
static void spin_d(volatile int *f) {
top:
  if (!ready(f)) goto top;
}
static volatile int gflag;
static void relax(void) {}
static void *gsetter(void *p) {
  (void)p;
  for (int i = 0; i < 100000; i = tick(i)) ;
  gflag = 1;
  return 0;
}
static void *setter(void *p) {
  for (int i = 0; i < 100000; i = tick(i)) ;
  *(volatile int *)p = 1;
  return 0;
}
int main(int argc, char **argv) {
  volatile int flag = 0;
  pthread_t t;
  char k = argc > 1 ? argv[1][0] : 'a';
  if (k == 'c') {
    if (pthread_create(&t, 0, gsetter, 0)) return 2;
    while (!gflag) relax();
    pthread_join(t, 0);
    printf("c %d\n", gflag);
    return 0;
  }
  if (pthread_create(&t, 0, setter, (void *)&flag)) return 2;
  if (k == 'd') {
    spin_d(&flag);
  } else if (k == 'a') {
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
