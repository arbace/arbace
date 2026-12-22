/* pthread_cancel, which an executable of core.kernel refuses by name (cr12-exe2-1222, doc/core/BACKEND-PILOT.md §29.2):
   gcc 15.2.0's program ends by 7. */
#include <pthread.h>
#include <unistd.h>
static void *wait(void *p) { for (;;) pause(); return p; }
int main(void) {
  pthread_t t; void *r;
  pthread_create(&t, 0, wait, 0); int c = pthread_cancel(t); pthread_join(t, &r);
  _exit(c == 0 && r == PTHREAD_CANCELED ? 7 : 1);
}
