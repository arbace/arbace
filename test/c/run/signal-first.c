/* ci-run verdict: exit 0. Which thread Linux asks first for a signal of the process, and whether that one ignores it (complete_signal and
   sig_ignored): the main thread for a kill, the thread that made the child for a child's end, a thread that waits for its vfork child as
   any other. Before crt-wait-1224 ci asked the thread that ran: a sigtimedwait of SIGCHLD, SIGURG or SIGWINCH beside a thread that does not
   block it waited on for ever, SIGTERM and SIGCONT ended the program, and SIGCHLD's handler ran on the main thread. Checks itself. */
#define _GNU_SOURCE
#include <errno.h>
#include <pthread.h>
#include <sched.h>
#include <signal.h>
#include <spawn.h>
#include <stdio.h>
#include <sys/syscall.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>
extern char **environ;
static volatile int who, n, stop, in;
static int bad, first;
static char stack[65536] __attribute__((aligned(16)));

static void is(const char *what, int got, int want) {
  if (got != want) printf("%s: %d, not %d\n", what, got, want), bad = 1;
}
static int id(void) { return syscall(SYS_gettid); }
static void note(int s) { who = id(), n++; }
static void ms(int k) {
  struct timespec t = {k / 1000, k % 1000 * 1000000L};
  while (nanosleep(&t, &t) && errno == EINTR) ;
}
static void mask(int how, int s) {
  sigset_t u;
  sigemptyset(&u), sigaddset(&u, s), pthread_sigmask(how, &u, 0);
}

static void *forks(void *a) {
  char *av[] = {"sleep", "0.2", 0}; /* posix_spawn blocks every signal: it is over by then */
  int st, r;
  if (posix_spawnp(&r, "sleep", 0, 0, av, environ)) return 0;
  for (int i = 0; i < 400 && !n; i++) ms(5);
  waitpid(r, &st, 0);
  in = id();
  return 0;
}
static void *sends(void *a) {
  mask(SIG_UNBLOCK, (long)a);
  ms(30), kill(getpid(), (long)a);
  return 0;
}
static void *works(void *a) {
  mask(SIG_UNBLOCK, (long)a);
  for (in = 1; !stop;) ;
  return 0;
}
static int child(void *a) {
  for (in = 1; !stop;) ms(5);
  _exit(4);
}
static void *kills(void *a) {
  while (!in) ms(1);
  kill(getpid(), SIGUSR1), ms(50);
  is("main waits for its vfork child: ran", n, 0);
  stop = 1;
  return 0;
}

int main(void) {
  static const int s[] = {SIGCHLD, SIGURG, SIGWINCH, SIGCONT, SIGTERM, SIGUSR2};
  pthread_t t, c;
  int st, r;
  first = id();
  signal(SIGUSR1, note), signal(SIGCHLD, note);

  pthread_create(&t, 0, forks, 0), pthread_join(t, 0);
  is("a thread's child, its handler ran", n, 1), is("on that thread", who, in);
  who = n = 0, kill(getpid(), SIGCHLD), is("SIGCHLD by kill, of main", who == first && n == 1, 1);
  signal(SIGCHLD, SIG_DFL);

  for (int i = 0; i < 6; i++) {
    struct timespec two = {2, 0};
    sigset_t u;
    char what[40];
    mask(SIG_BLOCK, s[i]), stop = in = 0;
    pthread_create(&c, 0, works, (void *)(long)s[i]);
    while (!in) ms(1);
    pthread_create(&t, 0, sends, (void *)(long)s[i]);
    sigemptyset(&u), sigaddset(&u, s[i]);
    sprintf(what, "sigtimedwait of %d", s[i]), is(what, sigtimedwait(&u, 0, &two), s[i]);
    stop = 1, pthread_join(t, 0), pthread_join(c, 0), mask(SIG_UNBLOCK, s[i]);
  }
  is("raise(SIGCONT)", raise(SIGCONT), 0);

  who = n = stop = in = 0;
  pthread_create(&t, 0, kills, 0);
  r = clone(child, stack + sizeof stack, CLONE_VM | CLONE_VFORK | SIGCHLD, 0);
  is("at the vfork child's end, ran on main", who == first && n == 1, 1);
  pthread_join(t, 0), waitpid(r, &st, 0), is("the child", WEXITSTATUS(st), 4);
  return bad;
}
