#include <signal.h>
#include <stdio.h>
#include <sys/time.h>
struct S { int turns; volatile unsigned ready : 1, more : 7; volatile long seen; };
extern int stop; extern struct S state;
int wait_stop(void); long wait_seen(struct S *); int raise_ready(struct S *); long post(volatile long *);
static void on(int s) { stop = 1; state.seen += 5; }
static void arm(void) { struct itimerval t = { { 0, 0 }, { 0, 20000 } }; signal(SIGALRM, on); setitimer(ITIMER_REAL, &t, 0); }
int main(void) {
  int a; arm(); a = wait_stop(); printf("%d %d\n", a, stop);
  arm(); printf("%ld\n", wait_seen(&state));
  printf("%d\n", raise_ready(&state));
  long v = 7; long o = post(&v); printf("%ld %ld\n", o, v);
  return 0;
}
