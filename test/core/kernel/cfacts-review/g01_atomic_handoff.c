#include <pthread.h>
#include <stdatomic.h>
static int g; static _Atomic int flag;
static int f(int *p) { *p = 1; flag = 1; while (flag != 2) ; return *p; }
static void *t(void *a) { while (flag != 1) ; g += 40; flag = 2; return 0; }
int main(void) { pthread_t h; pthread_create(&h, 0, t, 0); int r = f(&g); pthread_join(h, 0); return r != 41; }
