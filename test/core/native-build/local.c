/* Our own writing: a program with a thread-local object, which two threads have each their own of. */
#include <pthread.h>
#include <stdio.h>
static _Thread_local int mine = 4;
static void *turn(void *p) { mine += *(int *)p; return (void *)(long)mine; }
int main(void) {
  int ten = 10; void *r; pthread_t t;
  if (pthread_create(&t, 0, turn, &ten) || pthread_join(t, &r)) return 1;
  printf("%d here, %ld there\n", mine, (long)r);
  return mine;
}
