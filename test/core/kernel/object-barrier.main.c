#include <signal.h>
#include <stdio.h>
#include <sys/time.h>
extern int go;
void post(int *); void post_plain(int *); int again(int *); int again_plain(int *); int held(int *); int wait_go(void); int hidden(int);
static void on(int s) { go = 1; }
int main(void) {
  struct itimerval t = { { 0, 0 }, { 0, 20000 } };
  int a = 5, b = 6;
  signal(SIGALRM, on); setitimer(ITIMER_REAL, &t, 0);
  printf("%d", wait_go()); printf(" %d\n", go);
  post(&a); post_plain(&b); printf("%d %d %d %d %d %d\n", a, b, again(&a), again_plain(&b), held(&a), hidden(41));
  return 0;
}
