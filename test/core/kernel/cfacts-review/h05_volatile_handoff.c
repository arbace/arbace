#include <pthread.h>
static int g = 1, k = 1; static volatile int flag; static struct { int a; volatile int st; } dev;
static int f(const int *p) { int v = *p; flag = 1; while (flag != 2) ; __asm__ volatile ("" ::: "memory"); return v * 10 + *p; }
static int h(int *p) { *p = 1; __atomic_store_n(&flag, 3, __ATOMIC_SEQ_CST); while (__atomic_load_n(&flag, __ATOMIC_SEQ_CST) != 4) ; return *p; }
static int j(int *p) { *p = 1; __sync_synchronize(); flag = 5; while (flag != 6) ; return 0; }
static int l(int *p) { *p = 1; __sync_lock_test_and_set(&flag, 7); return 0; }
static void *t(void *a) { while (flag != 1) ; __sync_synchronize(); g = 9; flag = 2; while (flag != 3) ; k += 40; __sync_synchronize(); flag = 4; return 0; }
int main(void) { pthread_t q; pthread_create(&q, 0, t, 0); int r = f(&g), s = h(&k); pthread_join(q, 0); j == l; return r != 19 || s != 41; }
