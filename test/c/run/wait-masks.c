/* ci-run verdict: exit 0. sigsuspend, ppoll and pselect wait under a mask of their own: the handler's return brings the old one back, so of three
   signals queued one is handled; a descriptor ready is told before any signal; an interrupted pselect leaves the sets; a signal that comes
   in the wait is handled though blocked outside. And the masks and ignored signals a program is started with are its child's, itself run
   again. crt handled all three, took the signal first, cleared the sets, and started the child with no signal blocked or ignored
   (crt-diff-1224's seeds 131 and 15). Checks itself. */
#define _GNU_SOURCE
#include <errno.h>
#include <poll.h>
#include <signal.h>
#include <spawn.h>
#include <stdio.h>
#include <sys/select.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <unistd.h>
#define CK(x) do { if (!(x)) return printf("line %d: %s (errno %d)\n", __LINE__, #x, errno), 1; } while (0)
extern char **environ;
static volatile int hits, other, order;
static void on(int s) { hits++; }
static void two(int s) { other = ++order; }
static int blocked(int s) { sigset_t m; sigprocmask(SIG_BLOCK, 0, &m); return sigismember(&m, s); }
static int left(int s) { sigset_t m; sigpending(&m); return sigismember(&m, s); }
int main(int argc, char **argv) {
  int rt = SIGRTMIN + 3, p[2], q[2], st;
  struct sigaction sa = {.sa_handler = on}, now;
  sigset_t b, none;
  struct timespec z = {0, 0}, sec = {5, 0};
  fd_set r;
  if (argc > 1) { /* the child: what it is started with */
    sigaction(SIGHUP, 0, &now);
    raise(SIGTERM);
    return 1 * blocked(SIGTERM) + 2 * blocked(rt) + 4 * (now.sa_handler == SIG_IGN) + 8 * blocked(SIGUSR1) + 16 * left(SIGTERM);
  }
  sigemptyset(&none), sigemptyset(&b), sigaddset(&b, rt), sigaddset(&b, SIGALRM), sigaddset(&b, SIGUSR1);
  CK(!pipe(p) && !pipe(q) && write(q[1], "x", 1) == 1);
  sigaction(rt, &sa, 0), sigaction(SIGALRM, &sa, 0), sa.sa_handler = two, sigaction(SIGUSR1, &sa, 0), sigprocmask(SIG_BLOCK, &b, 0);
  for (int i = 0; i < 3; i++) raise(rt);
  CK(sigsuspend(&none) == -1 && errno == EINTR && hits == 1 && left(rt) && blocked(rt));
  struct pollfd e = {p[0], POLLIN, 7}, f = {q[0], POLLIN, 7};
  CK(ppoll(&f, 1, &sec, &none) == 1 && f.revents == POLLIN && hits == 1);
  CK(ppoll(&e, 1, &z, &none) == -1 && errno == EINTR && hits == 2 && left(rt) && blocked(rt));
  FD_ZERO(&r); FD_SET(q[0], &r);
  CK(pselect(20, &r, 0, 0, &sec, &none) == 1 && FD_ISSET(q[0], &r) && hits == 2);
  FD_ZERO(&r); FD_SET(p[0], &r);
  CK(pselect(20, &r, 0, 0, &sec, &none) == -1 && errno == EINTR && FD_ISSET(p[0], &r) && hits == 3 && !left(rt));
  CK(pselect(20, &r, 0, 0, &z, &none) == 0 && !FD_ISSET(p[0], &r) && blocked(SIGALRM));
  /* two signals, one handler on top of the other: both run */
  raise(rt), raise(SIGUSR1);
  CK(sigsuspend(&none) == -1 && hits == 4 && other == 1 && !left(rt) && !left(SIGUSR1));
  /* it comes in the wait */
  for (int i = 0; i < 2; i++) {
    struct itimerval t = {{0, 0}, {0, 20000}};
    setitimer(ITIMER_REAL, &t, 0), hits = 0;
    FD_ZERO(&r); FD_SET(p[0], &r);
    CK((i ? pselect(20, &r, 0, 0, &sec, &none) : ppoll(&e, 1, &sec, &none)) == -1 && errno == EINTR && hits == 1 && blocked(SIGALRM));
  }
  /* a child: the mask and the ignored signals */
  char *a[] = {argv[0], "child", 0};
  pid_t c;
  sigdelset(&b, SIGUSR1), sigaddset(&b, SIGTERM), sigprocmask(SIG_SETMASK, &b, 0), signal(SIGHUP, SIG_IGN);
  CK(posix_spawn(&c, argv[0], 0, 0, a, environ) == 0 && waitpid(c, &st, 0) == c && WIFEXITED(st));
  CK(WEXITSTATUS(st) == 1 + 2 + 4 + 16);
  return 0;
}
