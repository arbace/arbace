/* ci-run verdict: exit 0. sigwait, sigwaitinfo and sigtimedwait (rt_sigtimedwait) and sigsuspend as Linux answers them: a
   pending signal of the set taken (its siginfo's si_code SI_TKILL for raise, SI_USER for kill, SI_KERNEL for ITIMER_REAL's),
   EAGAIN at the timeout, EINVAL for a bad timespec, EINTR for a handler's signal outside the set (by the raw call: musl's
   sigtimedwait makes it again), a signal of the set from another thread while it waits; sigsuspend ends at a signal it
   unblocks (-1 EINTR, the handler run) and gives the mask back. crt answered ENOSYS to all four (leftovers-1223 row 4,
   sigs.c). Checks itself (gcc's run on x86-64 to confirm). */
#define _GNU_SOURCE
#include <stdio.h>
#include <errno.h>
#include <pthread.h>
#include <signal.h>
#include <time.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <sys/time.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static long res(long r) { return r < 0 ? -errno : r; }
static volatile int n, alrm;
static void h(int s) { (void)s; n++; }
static void ha(int s) { (void)s; alrm++; }
static pthread_t mainth;
static void *sender(void *a) { (void)a; usleep(50000); pthread_kill(mainth, SIGUSR2); return 0; }
static int blocked(int sig) { sigset_t cur; sigprocmask(SIG_BLOCK, 0, &cur); return sigismember(&cur, sig); }
int main(void) {
  sigset_t s1, s2, sa_, o, empty;
  siginfo_t si;
  int sig = 0;
  struct timespec t = {0, 1000000};
  struct sigaction sa = {0};
  pthread_t th;
  sigemptyset(&empty);
  sigemptyset(&s1); sigaddset(&s1, SIGUSR1);
  sigemptyset(&s2); sigaddset(&s2, SIGUSR2);
  sigemptyset(&sa_); sigaddset(&sa_, SIGALRM);
  sigprocmask(SIG_BLOCK, &s1, &o);
  raise(SIGUSR1);
  want("sigwait after raise", sigwait(&s1, &sig), 0);
  want("  the signal", sig, SIGUSR1);
  want("sigtimedwait, nothing pending: EAGAIN", res(sigtimedwait(&s1, 0, &t)), -EAGAIN);
  t.tv_nsec = 1000000000;
  want("  tv_nsec 1e9: EINVAL", res(sigtimedwait(&s1, 0, &t)), -EINVAL);
  t.tv_nsec = 1000000;
  raise(SIGUSR1);
  want("sigwaitinfo after raise", sigwaitinfo(&s1, &si), SIGUSR1);
  want("  si_signo", si.si_signo, SIGUSR1);
  want("  si_code SI_TKILL", si.si_code, SI_TKILL);
  want("  si_pid", si.si_pid == getpid(), 1);
  kill(getpid(), SIGUSR1);
  want("sigwaitinfo after kill", sigwaitinfo(&s1, &si), SIGUSR1);
  want("  si_code SI_USER", si.si_code, SI_USER);
  sigprocmask(SIG_BLOCK, &sa_, 0);
  {
    struct itimerval it = {{0, 0}, {0, 50000}};
    setitimer(ITIMER_REAL, &it, 0);
  }
  want("sigwaitinfo, ITIMER_REAL's SIGALRM", sigwaitinfo(&sa_, &si), SIGALRM);
  want("  si_code SI_KERNEL", si.si_code, SI_KERNEL);
  sigprocmask(SIG_UNBLOCK, &sa_, 0);
  sa.sa_handler = ha;
  sigaction(SIGALRM, &sa, 0);
  {
    struct itimerval it = {{0, 0}, {0, 50000}};
    struct timespec two = {2, 0};
    setitimer(ITIMER_REAL, &it, 0);
    /* the raw call: musl's sigtimedwait makes it again on EINTR, glibc's answers it */
    want("rt_sigtimedwait, a handler's signal outside the set: EINTR", res(syscall(SYS_rt_sigtimedwait, &s1, 0, &two, 8)), -EINTR);
    want("  the handler ran", alrm, 1);
  }
  sigprocmask(SIG_BLOCK, &s2, 0);
  mainth = pthread_self();
  pthread_create(&th, 0, sender, 0);
  want("sigwait, the signal from another thread", sigwait(&s2, &sig), 0);
  want("  the signal", sig, SIGUSR2);
  pthread_join(th, 0);
  signal(SIGUSR1, h);
  raise(SIGUSR1);
  want("sigsuspend, a pending signal it unblocks", res(sigsuspend(&empty)), -EINTR);
  want("  the handler ran", n, 1);
  want("  the mask back: SIGUSR1 blocked", blocked(SIGUSR1), 1);
  sigprocmask(SIG_BLOCK, &sa_, 0);
  alrm = 0;
  {
    struct itimerval it = {{0, 0}, {0, 50000}};
    setitimer(ITIMER_REAL, &it, 0);
  }
  want("sigsuspend, ITIMER_REAL's SIGALRM", res(sigsuspend(&empty)), -EINTR);
  want("  the handler ran", alrm, 1);
  want("  the mask back: SIGALRM blocked", blocked(SIGALRM), 1);
  return bad;
}
