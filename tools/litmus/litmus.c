/* The litmus tests SB, MP, LB, IRIW and 2+2W (atomics-order-1224, doc/core/BACKEND-PILOT.md §31.6; built and run by
   tools/litmus/run.sh, which holds the counts seen), each with plain volatile accesses (the control: the outcome
   the processor shows when nothing orders them), and with the C orders and fences that do or do not forbid the weak outcome.
   Usage: litmus TEST [ROUNDS]. The threads meet before and after each round (seq_cst stores and loads of their own lines);
   thread 0 counts the outcome and clears the places between. Prints the test, each outcome seen and its count, the weak
   outcome's count, and whether C11 forbids it ("forbidden") or allows it ("allowed"); exit 3 when a forbidden one is seen.
   A test named ...-pre is MP whose reader reads the data before the round, so that its stale line can answer a load done
   ahead of the flag's. */
#include <pthread.h>
#include <sched.h>
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { MAXT = 4, LINE = 16 };
static long R = 1000000;
static int nt, tid, pre; static char base[16];
static _Alignas(64) atomic_int meetc[MAXT * LINE];
static _Alignas(64) volatile int vx, pad1[LINE], vy, pad2[LINE], vd, pad3[LINE];
static _Alignas(64) atomic_int ax, pad4[LINE], ay, pad5[LINE], af, pad6[LINE];
static _Alignas(64) volatile int crowd[8 * LINE];
static int r[MAXT][2];
static long count[16];

static void meet(int me, int k) {
  atomic_store(&meetc[me * LINE], k);
  for (int o = 0; o < nt; o++)
    if (o != me) for (int n = 0; atomic_load(&meetc[o * LINE]) < k; n++) if (n > 4000) sched_yield();
}

static const struct test { const char *name; int threads; int forbidden; } tests[] = {
  {"sb-vol", 2, 0}, {"sb-rlx", 2, 0}, {"sb-ra", 2, 0}, {"sb-sc", 2, 1}, {"sb-fence", 2, 1}, {"sb-sync", 2, 1}, {"sb-rmw", 2, 1}, {"sb-cas", 2, 1},
  {"mp-vol", 2, 0}, {"mp-rlx", 2, 0}, {"mp-ra", 2, 1}, {"mp-fence", 2, 1}, {"mp-con", 2, 1},
  {"mp-vol-pre", 2, 0}, {"mp-ra-pre", 2, 1}, {"mp-fence-pre", 2, 1}, {"mp-con-pre", 2, 1},
  {"lb-vol", 2, 0}, {"lb-rlx", 2, 0}, {"lb-ra", 2, 1},
  {"iriw-vol", 4, 0}, {"iriw-acq", 4, 0}, {"iriw-sc", 4, 1},
  {"w22-vol", 2, 0}, {"w22-rlx", 2, 0}, {"w22-rel", 2, 0}, {"w22-sc", 2, 1},
};
enum { NT = sizeof tests / sizeof tests[0] };
#define RLX memory_order_relaxed
#define ACQ memory_order_acquire
#define REL memory_order_release
#define CON memory_order_consume
#define SC memory_order_seq_cst

static void body(int me) {
  const char *t = base;
  int *o = r[me];
  if (!strncmp(t, "sb-", 3)) {
    for (int k = 0; k < 8; k++) crowd[LINE * k] = 1;   /* the store buffer kept busy, as atom.c's */
    volatile int *vm = me ? &vy : &vx, *vo = me ? &vx : &vy;
    atomic_int *am = me ? &ay : &ax, *ao = me ? &ax : &ay;
    if (!strcmp(t, "sb-vol")) { *vm = 1; o[0] = *vo; }
    else if (!strcmp(t, "sb-rlx")) { atomic_store_explicit(am, 1, RLX); o[0] = atomic_load_explicit(ao, RLX); }
    else if (!strcmp(t, "sb-ra")) { atomic_store_explicit(am, 1, REL); o[0] = atomic_load_explicit(ao, ACQ); }
    else if (!strcmp(t, "sb-sc")) { atomic_store(am, 1); o[0] = atomic_load(ao); }
    else if (!strcmp(t, "sb-fence")) { *vm = 1; atomic_thread_fence(SC); o[0] = *vo; }
    else if (!strcmp(t, "sb-sync")) { *vm = 1; __sync_synchronize(); o[0] = *vo; }
    else if (!strcmp(t, "sb-rmw")) { atomic_store(am, 1); o[0] = atomic_fetch_add(ao, 0); }
    else { int e = -1; atomic_store(am, 1); atomic_compare_exchange_strong(ao, &e, 5); o[0] = e; }
  } else if (!strncmp(t, "mp-", 3)) {
    if (pre && me == 1) (void) vd;   /* the data line in the reader's cache, stale once the writer stores: a later load of it may go first */
    if (me == 0) {
      if (!strcmp(t, "mp-vol")) { vd = 1; vx = 1; }
      else if (!strcmp(t, "mp-rlx")) { atomic_store_explicit(&ay, 1, RLX); atomic_store_explicit(&af, 1, RLX); }
      else if (!strcmp(t, "mp-fence")) { vd = 1; atomic_thread_fence(REL); atomic_store_explicit(&af, 1, RLX); }
      else { vd = 1; atomic_store_explicit(&af, 1, REL); }
    } else {
      if (!strcmp(t, "mp-vol")) { o[0] = vx; o[1] = vd; }
      else if (!strcmp(t, "mp-rlx")) { o[0] = atomic_load_explicit(&af, RLX); o[1] = atomic_load_explicit(&ay, RLX); }
      else if (!strcmp(t, "mp-fence")) { o[0] = atomic_load_explicit(&af, RLX); atomic_thread_fence(ACQ); o[1] = vd; }
      else if (!strcmp(t, "mp-con")) { o[0] = atomic_load_explicit(&af, CON); o[1] = vd; }
      else { o[0] = atomic_load_explicit(&af, ACQ); o[1] = vd; }
    }
  } else if (!strncmp(t, "lb-", 3)) {
    volatile int *vm = me ? &vy : &vx, *vo = me ? &vx : &vy;
    atomic_int *am = me ? &ay : &ax, *ao = me ? &ax : &ay;
    if (!strcmp(t, "lb-vol")) { o[0] = *vo; *vm = 1; }
    else if (!strcmp(t, "lb-rlx")) { o[0] = atomic_load_explicit(ao, RLX); atomic_store_explicit(am, 1, RLX); }
    else { o[0] = atomic_load_explicit(ao, ACQ); atomic_store_explicit(am, 1, REL); }
  } else if (!strncmp(t, "iriw-", 5)) {
    int vol = !strcmp(t, "iriw-vol"), sc = !strcmp(t, "iriw-sc");
    if (me < 2) {
      if (vol) *(me ? &vy : &vx) = 1;
      else atomic_store_explicit(me ? &ay : &ax, 1, sc ? SC : RLX);
    } else {
      memory_order m = sc ? SC : ACQ;
      if (vol) { if (me == 2) { o[0] = vx; o[1] = vy; } else { o[0] = vy; o[1] = vx; } }
      else if (me == 2) { o[0] = atomic_load_explicit(&ax, m); o[1] = atomic_load_explicit(&ay, m); }
      else { o[0] = atomic_load_explicit(&ay, m); o[1] = atomic_load_explicit(&ax, m); }
    }
  } else {   /* w22 */
    if (!strcmp(t, "w22-vol")) { if (me) { vy = 1; vx = 2; } else { vx = 1; vy = 2; } }
    else {
      memory_order m = !strcmp(t, "w22-sc") ? SC : !strcmp(t, "w22-rel") ? REL : RLX;
      if (me) { atomic_store_explicit(&ay, 1, m); atomic_store_explicit(&ax, 2, m); }
      else { atomic_store_explicit(&ax, 1, m); atomic_store_explicit(&ay, 2, m); }
    }
  }
}

/* the outcome as a small number, and whether it is the weak one */
static int outcome(int *weak) {
  const char *t = base;
  int v;
  if (!strncmp(t, "sb-", 3)) { v = r[0][0] * 2 + r[1][0]; *weak = v == 0; }
  else if (!strncmp(t, "lb-", 3)) { v = r[0][0] * 2 + r[1][0]; *weak = v == 3; }
  else if (!strncmp(t, "mp-", 3)) { v = r[1][0] * 2 + r[1][1]; *weak = v == 2; }
  else if (!strncmp(t, "iriw-", 5)) { v = r[2][0] * 8 + r[2][1] * 4 + r[3][0] * 2 + r[3][1]; *weak = v == 10; }
  else {
    int vol = !strcmp(t, "w22-vol"), x = vol ? vx : atomic_load(&ax), y = vol ? vy : atomic_load(&ay);
    v = (x - 1) * 2 + (y - 1); *weak = x == 1 && y == 1;
  }
  return v & 15;
}

static long weak_n;
static void *run(void *a) {
  int me = (int) (long) a, k = 0;
  for (long i = 0; i < R; i++) {
    meet(me, ++k);
    body(me);
    meet(me, ++k);
    if (me == 0) {
      int w = 0, v = outcome(&w);
      count[v]++; weak_n += w;
      vx = vy = vd = 0; atomic_store(&ax, 0); atomic_store(&ay, 0); atomic_store(&af, 0);
      memset(r, 0, sizeof r);
    }
  }
  meet(me, ++k);
  return 0;
}

int main(int ac, char **av) {
  if (ac < 2) { fprintf(stderr, "litmus TEST [ROUNDS]\n"); return 2; }
  if (ac > 2) R = atol(av[2]);
  for (tid = 0; tid < NT && strcmp(tests[tid].name, av[1]); tid++) ;
  if (tid == NT) { fprintf(stderr, "litmus: no test %s\n", av[1]); return 2; }
  nt = tests[tid].threads;
  { const char *e = strstr(av[1], "-pre"); size_t n = e ? (size_t) (e - av[1]) : strlen(av[1]); memcpy(base, av[1], n); base[n] = 0; pre = e != 0; }
  pthread_t th[MAXT];
  for (long i = 1; i < nt; i++) if (pthread_create(&th[i], 0, run, (void *) i)) { puts("no thread"); return 1; }
  run(0);
  for (int i = 1; i < nt; i++) pthread_join(th[i], 0);
  printf("%s %ld rounds:", tests[tid].name, R);
  for (int v = 0; v < 16; v++) if (count[v]) printf(" %d=%ld", v, count[v]);
  printf("; weak %ld, %s%s\n", weak_n, tests[tid].forbidden ? "forbidden" : "allowed",
         tests[tid].forbidden && weak_n ? " FORBIDDEN-SEEN" : "");
  return tests[tid].forbidden && weak_n ? 3 : 0;
}
