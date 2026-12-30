// an access other threads and handlers see, in each of its forms: what the pointer points at may change there
#include <stdatomic.h>
#include <pthread.h>
static int g1, g2, g3, g4, g5, g6; static volatile int v; static _Atomic int at; static int plain; static struct { volatile int f; int n; } s; static volatile struct { int f; } vs;
static volatile int row[2]; struct chain { volatile int *vp; struct chain *volatile next; int k; };
typedef volatile int bell;   // a plain object, rung and heard as a bell for this one access
static int by_bell(int *p) { *p = 1; ((bell *) &plain)[0] = 1; int rung = 0; do rung += ((bell *) &plain)[0]; while (rung < 3); return *p; }
static int by_builtin(int *p) { *p = 1; __atomic_store_n(&plain, 1, __ATOMIC_SEQ_CST); return *p; }
static int by_sync(int *p) { *p = 1; __sync_synchronize(); return *p; }
static int by_generic(int *p) { *p = 1; atomic_fetch_add(&at, 1); return *p; }
static int by_member(int *p) { *p = 1; s.f = 1; return *p; }
static int by_struct(int *p) { *p = 1; vs.f = 1; return *p; }
static int by_row(int *p, int i) { *p = 1; row[i]++; return *p; }
static int by_copy(int *p) { *p = 1; __typeof__(s) c; c = s; return *p + c.n; }
static int by_chain(int *p, struct chain *c) { *p = 1; int k = c->next->k; return *p + k; }
static int by_local(int *p) { *p = 1; volatile int k = 0; return *p + k; }
static int by_asm(int *p) { *p = 1; __asm__ volatile ("" ::: "memory"); return *p; }
static int called(void) { return v; }
static int by_call(int *p) { *p = 1; return called() + *p; }
static int by_size(int *p) { *p = 1; int k = sizeof(int[v + 1]) == 4; return *p + k; }
static int quiet(int *p) { *p = 1; s.n = 2; return *p; }
static int reads(const int *p) { int a = *p; v = 1; return a + *p; }
static int past(const int *p) { v = 0; return *p; }
static void *other(void *a) { g1 = g2 = g3 = 9; return 0; }
int main(void) { int a, b, c, d, e, f, g, h, i, j, k, l; pthread_t t; struct chain n = { .k = 0 }; n.next = &n; int z[2] = {1, 2}, y[2] = {3, 4};
  if (plain) pthread_create(&t, 0, other, 0);
  if (plain) past(y + 2);
  int r = by_bell(&g1) + by_builtin(&g2) + by_sync(&a) + by_generic(&b) + by_member(&c) + by_struct(&d) + by_row(&e, 1) + by_chain(&f, &n) + by_local(&g) + by_asm(&h)
    + by_call(&i) + by_size(&j) + quiet(&k) + by_copy(&l) == 14 + 1 + 2; return !(r && reads(&g3) == 0 && past(y + 1) == 4); }
