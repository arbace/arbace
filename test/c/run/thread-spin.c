/* ci-run verdict: exit 0. One thread spins on an atomic flag without a call while another sleeps, then sets it: ci's threads take
   turns at calls and system calls only, so the spinner held the turn and the sleeper never woke (crt-signals-1223, the
   coordinator's row: a loop without a call counts against the preemption budget once a program has threads or a timer).
   Checks itself (gcc's run on x86-64 to confirm). */
#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
static int flag;
static long spins;
static void *spin(void *a) {
  (void)a;
  while (!__atomic_load_n(&flag, __ATOMIC_ACQUIRE))
    spins++;
  return 0;
}
int main(void) {
  pthread_t t;
  pthread_create(&t, 0, spin, 0);
  usleep(50000);
  __atomic_store_n(&flag, 1, __ATOMIC_RELEASE);
  pthread_join(t, 0);
  printf("the spinner ended: %d, it spun: %d\n", 1, spins > 0);
  return spins > 0 ? 0 : 1;
}
