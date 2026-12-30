#include <signal.h>
#include <stdio.h>
#include <sys/time.h>
struct S { int turns; volatile unsigned ready : 1, more : 7; volatile long seen; };
extern int stop; extern struct S state;
struct A { volatile struct { int flag; unsigned bit : 2; }; struct A *volatile next; int z; }; extern struct A an, an2;
extern volatile struct R { unsigned a : 20, b : 12; } reg; extern volatile int sum;
int wait_flag(void); int wait_bit(struct A *); int wait_next(struct A *); void set_next(struct A *); void set_reg(int); int add_sum(int, int);
int wait_stop(void); long wait_seen(struct S *); int raise_ready(struct S *); long post(volatile long *);
static void on(int s) { stop = 1; state.seen += 5; }
static void anon(int s) { an.flag = 3; an.bit = 2; an2.z = 9; an.next = &an2; }
static volatile int samples, torn;
static void sample(int s) { unsigned v = reg.a; samples++; if (v != 0 && v != 0xfffff) torn++; }
static void again(void (*h)(int), int us) { struct itimerval t = { { 0, us }, { 0, us } }; signal(SIGALRM, h); setitimer(ITIMER_REAL, &t, 0); }
static void arm(void) { struct itimerval t = { { 0, 0 }, { 0, 20000 } }; signal(SIGALRM, on); setitimer(ITIMER_REAL, &t, 0); }
int main(void) {
  int a; arm(); a = wait_stop(); printf("%d %d\n", a, stop);
  arm(); printf("%ld\n", wait_seen(&state));
  printf("%d\n", raise_ready(&state));
  long v = 7; long o = post(&v); printf("%ld %ld\n", o, v);
  an.next = &an; again(anon, 20000); a = wait_flag(); an.bit = 0; a = a * 10 + wait_bit(&an); an.next = &an; a = a * 10 + wait_next(&an); printf("%d\n", a);
  again(SIG_IGN, 0); an.next = &an2; an2.bit = 0; set_next(&an); printf("next %d %d\n", an2.bit, an2.flag);
  again(sample, 200); while (samples < 3000) { set_reg(0xfffff); set_reg(0); } again(SIG_IGN, 0); reg.b = 7; set_reg(5); printf("torn %d, %u %u\n", torn, reg.a, reg.b);
  a = add_sum(3, 4); printf("%d %d", a, sum); a = add_sum(0x7fffffff, 1); printf(" %d %d\n", a, sum);
  return 0;
}
