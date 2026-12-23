#include <signal.h>
#include <sys/time.h>
static _Atomic int g2; static int g; static volatile sig_atomic_t seen, done;
static void on(int s) { if (seen && !done) { g += 40; done = 1; } }
static int f(int *p) { *p = 1; seen = 1; while (!done) ; return *p; }
int main(void) { signal(SIGALRM, on); struct itimerval v = {{0, 1000}, {0, 1000}}; setitimer(ITIMER_REAL, &v, 0); return f(&g) != 41; }
