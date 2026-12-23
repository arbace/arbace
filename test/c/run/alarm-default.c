/* ci-run verdict: exit 142. ITIMER_REAL's SIGALRM with no handler ends the program (SIGALRM's default action, status 128 + 14)
   while it spins without a call: crt answered ENOSYS to setitimer and the spin never ended (leftovers-1223 row 4).
   gcc's run on x86-64 to confirm. */
#include <stdio.h>
#include <sys/time.h>
int main(void) {
  struct itimerval t = {{0, 0}, {0, 50000}};
  setitimer(ITIMER_REAL, &t, 0);
  printf("armed\n");
  fflush(stdout);
  for (;;)
    ;
}
