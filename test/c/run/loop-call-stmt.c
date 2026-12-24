/* ci-run verdict: exit 0. Four spins on a flag an interval timer's handler sets, whose loops' only calls of the program's own
   functions stand inside a statement expression where a turn need not make them: in a branch never taken, in a loop that makes no
   turn, and after a goto that goes round it, in the condition and in the step (the reading of c-flat-watch-1223). Each ends at the
   timer's expiry, as on Linux. cf2g took such a call for one every turn makes and spared the loop the count (loop-call-count.c's
   class by another door), and the condition's label stood in the Go twice, which Go refuses. Each spin bounded (1e9 turns) so that
   a failure ends. Checks itself. */
#include <signal.h>
#include <stdio.h>
#include <sys/time.h>
static volatile int flag, verbose;
static volatile long ticks;
static void h(int s) { (void)s; flag = 1; }
__attribute__((noinline)) static void tick(void) { ticks++; }
static void arm(void) { struct itimerval t = {{0, 0}, {0, 50000}}; flag = 0; setitimer(ITIMER_REAL, &t, 0); }
int main(void) {
  long n;
  int bad = 0;
  signal(SIGALRM, h);
  arm();
  for (n = 0; ({ if (verbose) tick(); !flag; }) && n < 1000000000; n++) ;
  printf("a call in a branch of a statement expression: %s\n", flag ? "ended by the handler" : "BAD");
  bad |= !flag;
  arm();
  for (n = 0; ({ while (verbose) tick(); !flag; }) && n < 1000000000; n++) ;
  printf("a call in a loop of a statement expression: %s\n", flag ? "ended by the handler" : "BAD");
  bad |= !flag;
  arm();
  for (n = 0; ({ if (!verbose) goto skip; tick(); skip: !flag; }) && n < 1000000000; n++) ;
  printf("a call a goto goes round in the condition: %s\n", flag ? "ended by the handler" : "BAD");
  bad |= !flag;
  arm();
  for (n = 0; !flag && n < 1000000000; ({ n++; if (!verbose) goto over; tick(); over: 0; })) ;
  printf("a call a goto goes round in the step: %s\n", flag ? "ended by the handler" : "BAD");
  bad |= !flag;
  return bad;
}
