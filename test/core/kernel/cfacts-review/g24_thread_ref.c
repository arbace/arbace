#include <pthread.h>
#include <stdatomic.h>
static int g = 1; static _Atomic int flag; static struct { int a, b; } s;
static int f(const int *p) { int v = *p; flag = 1; while (flag != 2) ; return v * 10 + *p; }
static int h(int *p) { for (int i = 0; i < 100000; i++) *p += 1; return *p; }
static void *t(void *a) { while (flag != 1) ; g = 9; flag = 2; for (int i = 0; i < 100000; i++) s.b++; return 0; }
int main(void) { pthread_t q; pthread_create(&q, 0, t, 0); int r = f(&g); int z = h(&s.a); pthread_join(q, 0); return r != 19 || z != 100000; }
