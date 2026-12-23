/* ci-run verdict: exit 0. `for (;;);` ended by SIGALRM's handler, which leaves by _exit: the loop has no call and no volatile
   access, and ci's interpreter and compiled code never looked for the timer there (crt-signals-1223, the coordinator's back-edge
   row; leftovers-1223 row 4). Checks itself (gcc's run on x86-64 to confirm). */
#include <signal.h>
#include <unistd.h>
#include <sys/time.h>
static void h(int s) { (void)s; write(1, "handler ran\n", 12); _exit(0); }
int main(void) {
  struct itimerval t = {{0, 0}, {0, 50000}};
  signal(SIGALRM, h);
  setitimer(ITIMER_REAL, &t, 0);
  for (;;)
    ;
}
