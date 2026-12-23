/* ci-run verdict: exit 0. A signal for another thread (pthread_kill, and kill of the process while the main thread blocks it)
   runs its handler on that thread, on its own stack, and interrupts the read it waits in: EINTR, or the read made again under
   SA_RESTART, as Linux's signal_wake_up and handle_signal do. ci ran the handler on the sender, on the main thread's stack, and
   left the target's read waiting (leftovers-1223 row 3, pthsig.c: gcc "1 1", ci "2 0"). Checks itself (gcc's run on x86-64 to
   confirm). */
#define _GNU_SOURCE
#include <stdio.h>
#include <errno.h>
#include <pthread.h>
#include <signal.h>
#include <unistd.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static pthread_t w;
static volatile int who, ran;
static volatile char *wlocal, *hlocal;
static void h(int s) {
  volatile char here = 0;
  (void)s;
  hlocal = &here;
  who = pthread_equal(pthread_self(), w) ? 1 : 2;
  ran++;
}
static int p[2];
static long r, err;
static char c;
static void *run(void *a) {
  volatile char mine = 0;
  (void)a;
  wlocal = &mine;
  r = read(p[0], &c, 1);
  err = r < 0 ? errno : 0;
  return 0;
}
static void round_(const char *name, int flags, int bykill) {
  struct sigaction sa = {0};
  sigset_t set;
  sa.sa_handler = h;
  sa.sa_flags = flags;
  sigaction(SIGUSR1, &sa, 0);
  who = ran = 0; r = 0; err = 0; c = 0;
  pipe(p);
  sigemptyset(&set);
  sigaddset(&set, SIGUSR1);
  pthread_create(&w, 0, run, 0);
  if (bykill) pthread_sigmask(SIG_BLOCK, &set, 0); /* after the create: the thread does not inherit it */
  usleep(100000);
  if (bykill) kill(getpid(), SIGUSR1); else pthread_kill(w, SIGUSR1);
  usleep(100000);
  write(p[1], "x", 1);
  pthread_join(w, 0);
  if (bykill) pthread_sigmask(SIG_UNBLOCK, &set, 0);
  printf("%s\n", name);
  want("  the handler ran once", ran, 1);
  want("  on the target thread", who, 1);
  {
    long d = (long)(wlocal - hlocal);
    want("  on its stack", d > 0 && d < 65536, 1);
  }
  if (flags & SA_RESTART) {
    want("  the read made again", r, 1);
    want("  its byte", c, 'x');
  } else {
    want("  the read", r, -1);
    want("  errno EINTR", err, EINTR);
  }
  close(p[0]);
  close(p[1]);
}
int main(void) {
  round_("pthread_kill", 0, 0);
  round_("pthread_kill, SA_RESTART", SA_RESTART, 0);
  round_("kill, the main thread blocking it", 0, 1);
  round_("kill, the main thread blocking it, SA_RESTART", SA_RESTART, 1);
  return bad;
}
