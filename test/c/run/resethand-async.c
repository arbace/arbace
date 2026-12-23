/* ci-run verdict: exit 138. SA_RESETHAND for an asynchronous signal: the action is SIG_DFL once the handler is entered, so the
   second raise ends the program by SIGUSR1's default action, "first 1" printed once. crt reset it only for a fault's signal
   (SyncSignal; the reading of crt-signals-1223, O1: resethand.c, gcc 138). */
#include <stdio.h>
#include <signal.h>
static int n;
static void h(int s) { (void)s; n++; }
int main(void) {
  struct sigaction sa = {0};
  sa.sa_handler = h;
  sa.sa_flags = SA_RESETHAND;
  sigaction(SIGUSR1, &sa, 0);
  raise(SIGUSR1);
  printf("first %d\n", n);
  fflush(stdout);
  raise(SIGUSR1);
  printf("second %d\n", n);
  return 0;
}
