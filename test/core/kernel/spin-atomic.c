/* Spins with no call in their loops while other threads work (doc/c/SPEC.md, crt's signals and ci's preemption budget;
   atomic-spin-1223): such a spin ended on no route whose baton passed at calls alone; it ends since a loop's back edges count against
   the budget (ci's BackEdge; natively a poll's yield). One argument, a case:
   l  a spin on an atomic load another thread sets after a million calls (prints 42)
   k  an atomic_flag spin lock held across a call, two threads 100000 times each (prints 200000)
   v  a volatile flag through a leaf: the call is the switch point (prints 7)
   c  a weak compare and exchange in a loop with no call, two threads 50000 increments each (prints 100000)
   t  a ticket lock: a load loop after a fetch_add, three threads 20000 times each (prints 60000)
   3  three threads, two spinning on one flag the third sets after a million calls: the baton goes round (prints 2 9)
   f  a spin while the main thread waits on a futex (pthread_join): the budget's count across the wait (prints 5)
   s  a volatile flag a SIGALRM handler sets, the spin with no call and no other thread (prints 1)
   n  the same spin inside a called function, a native frame called natively (a862's path: its first yield the look-ahead's,
      a signal delivered while a nested native frame waits) (prints 1)
   e  a spin whose every turn leaves the native code for a function of ci's own, another thread waiting to set its flag; the
      turns are bounded, so that a spin which never gives way ends by its own line (prints left 1; native-poll-1224)
   g  the same spin until a SIGALRM handler sets the flag (prints left 1)
   The __atomic builtins: Arbace's C road has no stdatomic.h. */
#include <fenv.h>
#include <pthread.h>
#include <signal.h>
#include <stdio.h>
#include <unistd.h>
static int flag, value;
static char lock;
static long counter;
static volatile int vflag;
static volatile sig_atomic_t sflag;
static unsigned next_ticket, serving;
static int spinners;
static int tick(int i) { return i + 1; }
static void work_calls(void) { for (int i = 0; i < 1000000; i = tick(i)) ; }
static void *setter(void *p) { (void)p; work_calls(); value = 42; __atomic_store_n(&flag, 1, __ATOMIC_SEQ_CST); return 0; }
static void bump(void) { long c = counter; counter = c + 1; }
static void *work(void *p) {
  (void)p;
  for (int i = 0; i < 100000; i++) {
    while (__atomic_test_and_set(&lock, __ATOMIC_ACQUIRE)) ;
    bump();
    __atomic_clear(&lock, __ATOMIC_RELEASE);
  }
  return 0;
}
static int ready(volatile int *f) { return *f; }
static void *vsetter(void *p) { (void)p; work_calls(); vflag = 1; return 0; }
static void *cas_work(void *p) {
  (void)p;
  for (int i = 0; i < 50000; i++) {
    long old = __atomic_load_n(&counter, __ATOMIC_RELAXED);
    while (!__atomic_compare_exchange_n(&counter, &old, old + 1, 1, __ATOMIC_SEQ_CST, __ATOMIC_RELAXED)) ;
  }
  return 0;
}
static void *ticket_work(void *p) {
  (void)p;
  for (int i = 0; i < 20000; i++) {
    unsigned my = __atomic_fetch_add(&next_ticket, 1, __ATOMIC_RELAXED);
    while (__atomic_load_n(&serving, __ATOMIC_ACQUIRE) != my) ;
    bump();
    __atomic_store_n(&serving, my + 1, __ATOMIC_RELEASE);
  }
  return 0;
}
static void *spinner(void *p) {
  (void)p;
  while (!__atomic_load_n(&flag, __ATOMIC_ACQUIRE)) ;
  __atomic_fetch_add(&spinners, 1, __ATOMIC_SEQ_CST);
  return 0;
}
static void *late_setter(void *p) { (void)p; work_calls(); value = 9; __atomic_store_n(&flag, 1, __ATOMIC_RELEASE); return 0; }
static void *spin_then_set(void *p) {
  pthread_t s;
  if (pthread_create(&s, 0, setter, 0)) return p;
  while (!__atomic_load_n(&flag, __ATOMIC_ACQUIRE)) ;
  pthread_join(s, 0);
  value = 5;
  return 0;
}
static void on_alarm(int sig) { (void)sig; sflag = 1; }
static int wait_alarm(void) { while (!sflag) ; return (int)sflag; }
enum { LEAVES = 5000000 };
static int leaves(volatile int *f) { int n = 0; for (; !*f && n < LEAVES; n++) feclearexcept(FE_ALL_EXCEPT); return n < LEAVES; }
static void *leaver(void *p) { (void)p; spinners = leaves(&vflag); return 0; }
int main(int argc, char **argv) {
  char k = argc > 1 ? argv[1][0] : 'l';
  pthread_t a, b, c;
  switch (k) {
  case 'l':
    if (pthread_create(&a, 0, setter, 0)) return 2;
    while (!__atomic_load_n(&flag, __ATOMIC_SEQ_CST)) ;
    printf("%d\n", value);
    pthread_join(a, 0);
    break;
  case 'k':
    if (pthread_create(&a, 0, work, 0) || pthread_create(&b, 0, work, 0)) return 2;
    pthread_join(a, 0); pthread_join(b, 0);
    printf("%ld\n", counter);
    break;
  case 'v':
    if (pthread_create(&a, 0, vsetter, 0)) return 2;
    while (!ready(&vflag)) ;
    printf("7\n");
    pthread_join(a, 0);
    break;
  case 'c':
    if (pthread_create(&a, 0, cas_work, 0) || pthread_create(&b, 0, cas_work, 0)) return 2;
    pthread_join(a, 0); pthread_join(b, 0);
    printf("%ld\n", counter);
    break;
  case 't':
    if (pthread_create(&a, 0, ticket_work, 0) || pthread_create(&b, 0, ticket_work, 0) || pthread_create(&c, 0, ticket_work, 0)) return 2;
    pthread_join(a, 0); pthread_join(b, 0); pthread_join(c, 0);
    printf("%ld\n", counter);
    break;
  case '3':
    if (pthread_create(&a, 0, spinner, 0) || pthread_create(&b, 0, spinner, 0) || pthread_create(&c, 0, late_setter, 0)) return 2;
    pthread_join(a, 0); pthread_join(b, 0); pthread_join(c, 0);
    printf("%d %d\n", spinners, value);
    break;
  case 'f':
    if (pthread_create(&a, 0, spin_then_set, 0)) return 2;
    pthread_join(a, 0);
    printf("%d\n", value);
    break;
  case 'e':
    if (pthread_create(&a, 0, leaver, 0)) return 2;
    usleep(1000);
    vflag = 1;
    pthread_join(a, 0);
    printf("left %d\n", spinners);
    break;
  case 'g':
    signal(SIGALRM, on_alarm);
    ualarm(20000, 0);
    printf("left %d\n", leaves(&sflag));
    break;
  case 'n':
    signal(SIGALRM, on_alarm);
    alarm(1);
    printf("%d\n", wait_alarm());
    break;
  case 's':
    signal(SIGALRM, on_alarm);
    alarm(1);
    while (!sflag) ;
    printf("%d\n", (int)sflag);
    break;
  }
  return 0;
}
