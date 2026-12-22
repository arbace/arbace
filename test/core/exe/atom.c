/* c-atomics-1222 (doc/core/BACKEND-PILOT.md §31): C's atomic accesses where they matter, each part a line that holds whatever the
   schedule: counters eight threads share, the same in four forked children's MAP_SHARED page, a timer's handler beside the code it
   interrupts, a lock-free queue of several producers and consumers, a seqlock, and the two orders a store then a load of another
   place needs (sequentially consistent accesses, by name and by subscript; plain ones with a fence). An argument: only the parts of its letters. */
#include <pthread.h>
#include <signal.h>
#include <stdatomic.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <unistd.h>

enum { N = 100000, T = 8 };
static pthread_t th[T];
static void run(int n, void *(*f)(void *)) {
  for (long i = 0; i < n; i++) if (pthread_create(&th[i], 0, f, (void *) i)) { puts("no thread"); _exit(1); }
  for (int i = 0; i < n; i++) pthread_join(th[i], 0);
}

/* c: every form of a read-modify-write */
struct cnt { _Atomic int inc; _Atomic unsigned char byte; _Atomic short add; _Atomic long mul; _Atomic double fl; long fetch, sync, bits, nand; int cas, max; char pad[8]; _Atomic long *_Atomic ptr; };
static struct cnt c, *sh;
static void count(struct cnt *c, long me) {
  for (int i = 0; i < N; i++) {
    c->inc++; c->byte += 3; c->add -= 1; c->fl += 0.5; c->ptr++;
    if (i % 16 == 0) c->mul *= 3;
    __atomic_fetch_add(&c->fetch, me, __ATOMIC_RELAXED); __sync_sub_and_fetch(&c->sync, 2);
    __atomic_fetch_xor(&c->bits, 1L << (me * 7 + i % 7), __ATOMIC_ACQ_REL); __atomic_fetch_nand(&c->nand, -1L, __ATOMIC_SEQ_CST);
    int e = __atomic_load_n(&c->cas, __ATOMIC_RELAXED); while (!__atomic_compare_exchange_n(&c->cas, &e, e + 1, 1, __ATOMIC_ACQ_REL, __ATOMIC_RELAXED));
  }
}
static void *counter(void *a) { count(&c, (long) a); return 0; }
static void show(const char *what, struct cnt *c) {
  printf("%s: %d %d %d %ld %g %ld %ld %lx %ld %d %ld\n", what, c->inc, c->byte, c->add, c->mul, c->fl, c->fetch, c->sync, c->bits, c->nand, c->cas, (long) (c->ptr - (_Atomic long *) 0));
}

/* h: the handler's counter is the interrupted code's */
static _Atomic long shared, mine; static struct { long a, b; } hs;
static void tick(int s) { (void) s; shared += 1000003; atomic_fetch_sub(&mine, 1); __atomic_fetch_add(&hs.a, 1, __ATOMIC_RELAXED); }

/* q: a bounded queue of cells with a turn each (D. Vyukov's), its turns acquired and released */
enum { Q = 64 };
static struct { _Alignas(64) atomic_ulong turn; long v; } cell[Q];
static _Alignas(64) atomic_ulong head; static _Alignas(64) atomic_ulong tail; static _Alignas(64) atomic_long sum, taken;
static void put(long v) {
  for (unsigned long p = atomic_load_explicit(&tail, memory_order_relaxed);;) {
    long d = (long) (atomic_load_explicit(&cell[p % Q].turn, memory_order_acquire) - p);
    if (d == 0) { if (atomic_compare_exchange_weak_explicit(&tail, &p, p + 1, memory_order_relaxed, memory_order_relaxed)) { cell[p % Q].v = v; atomic_store_explicit(&cell[p % Q].turn, p + 1, memory_order_release); return; } }
    else { if (d < 0) sched_yield(); p = atomic_load_explicit(&tail, memory_order_relaxed); }
  }
}
static long get(void) {
  for (unsigned long p = atomic_load_explicit(&head, memory_order_relaxed);;) {
    long d = (long) (atomic_load_explicit(&cell[p % Q].turn, memory_order_acquire) - (p + 1));
    if (d == 0) { if (atomic_compare_exchange_weak_explicit(&head, &p, p + 1, memory_order_relaxed, memory_order_relaxed)) { long v = cell[p % Q].v; atomic_store_explicit(&cell[p % Q].turn, p + Q, memory_order_release); return v; } }
    else { if (d < 0) { if (atomic_load(&taken) >= 4L * N) return 0; sched_yield(); } p = atomic_load_explicit(&head, memory_order_relaxed); }
  }
}
static void *queue(void *a) {
  long me = (long) a;
  if (me < 4) for (long i = 1; i <= N; i++) put(me * N + i);
  else for (long v; (v = get());) { sum += v; taken++; }
  return 0;
}

/* s: a seqlock: a reader that finds the count even and unchanged read one writer's three words */
static atomic_uint seq; static _Atomic long w[3]; static atomic_int torn, stop;
static void *seqlock(void *a) {
  if (a) { do {
      unsigned b = atomic_load_explicit(&seq, memory_order_acquire); long x[3];
      for (int i = 0; i < 3; i++) x[i] = atomic_load_explicit(&w[i], memory_order_relaxed);
      atomic_thread_fence(memory_order_acquire);
      if (!(b & 1) && b == atomic_load_explicit(&seq, memory_order_relaxed) && (x[1] != 2 * x[0] || x[2] != 3 * x[0])) torn++;
    } while (!stop); return 0; }
  for (long i = 1; i <= 4L * N; i++) {
    unsigned b = atomic_load_explicit(&seq, memory_order_relaxed);
    atomic_store_explicit(&seq, b + 1, memory_order_relaxed); atomic_thread_fence(memory_order_release);
    for (int k = 0; k < 3; k++) atomic_store_explicit(&w[k], (k + 1) * i, memory_order_relaxed);
    atomic_store_explicit(&seq, b + 2, memory_order_release);
  }
  stop = 1; return 0;
}

/* o, a, f: each thread stores its own place then loads the other's (o by name, a by subscript, f plain volatile ones with a fence
   between, since a relaxed atomic is stronger than plain on arm64); both reading 0 is what no order of the four accesses gives. The
   stores before, to lines both write, keep the processor's store buffer full */
static _Alignas(64) atomic_int X; static _Alignas(64) atomic_int Y; static _Alignas(64) atomic_int round_[2]; static _Alignas(64) atomic_int crowd[8 * 16]; static _Alignas(64) volatile int plain[2][16], spill[8 * 16]; static int got[2]; static char how; static long both; static _Alignas(64) atomic_int row[2 * 16];
static void meet(long me, int r) { atomic_store(&round_[me], r); for (int n = 0; atomic_load(&round_[!me]) < r; n++) if (n > 4000) sched_yield(); }
static void *dekker(void *a) {
  long me = (long) a; atomic_int *x = me ? &X : &Y, *y = me ? &Y : &X; int r = 0;
  for (int i = 0; i < 4 * N; i++) {
    meet(me, ++r);
    if (how == 'f') {
      for (int k = 0; k < 8; k++) spill[16 * k] = r;
      plain[me][0] = 1; atomic_thread_fence(memory_order_seq_cst); got[me] = plain[!me][0];
    } else {
      for (int k = 0; k < 8; k++) atomic_store_explicit(&crowd[16 * k], r, memory_order_relaxed);
      if (how == 'a') { row[16 * me] = 1; got[me] = row[16 * !me]; } else { *x = 1; got[me] = *y; }
    }
    meet(me, ++r);
    if (!me) { both += !got[0] && !got[1]; X = 0; Y = 0; row[0] = row[16] = 0; plain[0][0] = plain[1][0] = 0; }
  }
  meet(me, ++r);
  return 0;
}
static void order(const char *what, char h) { how = h; both = 0; round_[0] = round_[1] = 0; run(2, dekker); printf("%s: %ld\n", what, both); }

int main(int ac, char **av) {
  const char *p = ac > 1 ? av[1] : "cphqsoaf";
  if (strchr(p, 'c')) { c.mul = 1; run(T, counter); show("threads", &c); }
  if (strchr(p, 'p')) {
    fflush(stdout); sh = mmap(0, sizeof *sh, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0); sh->mul = 1;
    for (int i = 0; i < 4; i++) if (!fork()) { count(sh, i); _exit(0); }
    for (int i = 0; i < 4; i++) { int st = 1; wait(&st); if (st) puts("a child failed"); }
    show("processes", sh);
  }
  if (strchr(p, 'h')) {
    struct itimerval v = { { 0, 50 }, { 0, 50 } }, off = { { 0, 0 }, { 0, 0 } }; signal(SIGALRM, tick); setitimer(ITIMER_REAL, &v, 0);
    long i = 0; do { shared += 1; mine++; shared -= 1; i++; } while (i < 40L * N || __atomic_load_n(&hs.a, __ATOMIC_RELAXED) < 200);
    setitimer(ITIMER_REAL, &off, 0); signal(SIGALRM, SIG_IGN);
    printf("handler: %ld %ld\n", shared - 1000003 * hs.a, mine - i + hs.a);
  }
  if (strchr(p, 'q')) { for (int i = 0; i < Q; i++) cell[i].turn = i; run(T, queue); printf("queue: %ld %ld\n", sum, taken); }
  if (strchr(p, 's')) { run(4, seqlock); printf("seqlock: %d\n", torn); }
  if (strchr(p, 'o')) order("stores", 'o');
  if (strchr(p, 'a')) order("subscripts", 'a');
  if (strchr(p, 'f')) order("fences", 'f');
  return 0;
}
