/* Our own writing: the caller of hosted-atomic.c. */
#include <pthread.h>
#include <stdatomic.h>
#include <stdio.h>
extern _Atomic int shared; extern long guarded; void *count(void *); int chars(_Atomic signed char *); unsigned shorts(_Atomic unsigned short *); long longs(_Atomic long *);
double halves(_Atomic double *); void *swap(void *_Atomic *, void *); int older(int *); struct pair { int a, b; }; int both(_Atomic struct pair *);
int main(void) {
  pthread_t t[3]; _Atomic signed char c = 60; _Atomic unsigned short s = 30000; _Atomic long l = 7; _Atomic double d = 0.25; int o = 11; void *_Atomic v = &o; _Atomic struct pair p = { { 3, 4 } };
  for (int i = 0; i < 3; i++) pthread_create(&t[i], 0, count, (void *) 200000L);
  for (int i = 0; i < 3; i++) pthread_join(t[i], 0);
  printf("%d %ld\n", shared, guarded); printf("%d", chars(&c)); printf(" %d\n", c); printf("%u", shorts(&s)); printf(" %u\n", s);
  printf("%ld", longs(&l)); printf(" %ld", l); printf(" %ld", longs(&l)); printf(" %ld\n", l);
  printf("%a\n", halves(&d)); printf("%d %d\n", swap(&v, &d) == &o, v == &d); printf("%d", older(&o)); printf(" %d\n", o); printf("%d\n", both(&p)); return 0;
}
