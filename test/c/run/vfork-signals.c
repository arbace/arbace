/* ci-run verdict: exit 0. A vfork child signals the thread that waits for it, by kill, tgkill and sigqueue: the action, the mask and the
   queue are the parent's, whatever the child has set, the sender is the child, and the signal is taken at the child's end; one the child
   sends itself is its own, and one another thread of the parent sends it while it runs. Before crt-wait-1224 the child had its parent's process id, and such a signal was the child's own: its SIG_IGN
   dropped it, its SIG_DFL ended the program. Checks itself, alone and beside a second thread. */
#define _GNU_SOURCE
#include <errno.h>
#include <pthread.h>
#include <sched.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <sys/syscall.h>
#include <sys/wait.h>
#include <unistd.h>
#define S SIGUSR1
static char stack[65536] __attribute__((aligned(16)));
static volatile int ran, own, from, code, stop;
static int me, tid, bad;
static void (*set)(int);
static int how;

static void is(const char *what, int i, int got, int want) {
  if (got != want) printf("%s, case %d: %d, not %d\n", what, i, got, want), bad = 1;
}
static void note(int s, siginfo_t *i, void *u) { ran++, from = i->si_pid, code = i->si_code; }
static void other(int s) { own++; }
static void action(void (*f)(int)) {
  struct sigaction a;
  memset(&a, 0, sizeof a);
  if (f) a.sa_handler = f;
  else a.sa_sigaction = note, a.sa_flags = SA_SIGINFO;
  sigaction(S, &a, 0);
}
static int child(void *a) {
  siginfo_t i;
  memset(&i, 0, sizeof i), i.si_code = SI_QUEUE;
  if (set) signal(S, set);
  if (how == 0) kill(me, S);
  if (how == 1) syscall(SYS_tgkill, me, tid, S);
  if (how == 2) i.si_pid = getpid(), syscall(SYS_rt_sigqueueinfo, me, S, &i);
  if (how == 3) signal(S, other), kill(getpid(), S), syscall(SYS_tkill, syscall(SYS_gettid), S), _exit(own + 10 * (getppid() == me));
  _exit(getpid() == me || ran ? 1 : 0);
}
static int run(int i, void (*f)(int), int h) {
  int st, r;
  set = f, how = h, ran = own = from = 0;
  r = clone(child, stack + sizeof stack, CLONE_VM | CLONE_VFORK | SIGCHLD, 0);
  if (waitpid(r, &st, 0) != r || !WIFEXITED(st)) printf("case %d: the child\n", i), bad = 1;
  if (ran) is("si_pid is the child's", i, from == r, 1), is("si_code", i, code, h == 0 ? SI_USER : h == 1 ? SI_TKILL : SI_QUEUE);
  return WEXITSTATUS(st);
}
static void all(void) {
  static void (*const f[])(int) = {0, SIG_IGN, SIG_DFL, other};
  sigset_t u, o, p;
  sigemptyset(&u), sigaddset(&u, S);
  for (int i = 0; i < 12; i++) {
    action(0);
    is("the child", i, run(i, f[i % 4], i / 4), 0), is("the parent's handler", i, ran, 1), is("the child's", i, own, 0);
    action(SIG_IGN), run(i, f[i % 4], i / 4), action(0), is("ignored, dropped", i, ran, 0);
    action(SIG_IGN), sigprocmask(SIG_BLOCK, &u, &o), run(i, f[i % 4], i / 4), sigpending(&p);
    is("ignored and blocked, kept", i, sigismember(&p, S), 1);
    action(0), sigprocmask(SIG_SETMASK, &o, 0), is("then taken", i, ran, 1);
  }
  is("the child's own", 12, run(12, 0, 3), 12), is("not its parent's", 12, ran, 0);
}
static void *waits(void *a) {
  sigset_t u;
  sigfillset(&u), pthread_sigmask(SIG_BLOCK, &u, 0);
  while (!stop) usleep(1000);
  return 0;
}
static volatile int kid, last;
static int sleeps(void *a) {
  action(0);
  kid = getpid();
  for (int i = 0; i < 40 && !ran; i++) usleep(5000);
  _exit(ran == 1 && from == me && code == last ? 5 : 1);
}
static void *sends(void *a) {
  int s = (long)a;
  while (!kid) usleep(1000);
  usleep(20000);
  is("a signal to the running child", s, s < 0 ? syscall(SYS_tgkill, kid, kid, S) : kill(kid, s), 0);
  return 0;
}
static void sent(int s) {
  int st = 0, r;
  pthread_t t;
  kid = ran = 0, last = s < 0 ? SI_TKILL : SI_USER;
  signal(S, SIG_IGN), pthread_create(&t, 0, sends, (void *)(long)s);
  r = clone(sleeps, stack + sizeof stack, CLONE_VM | CLONE_VFORK | SIGCHLD, 0);
  pthread_join(t, 0), is("its id", s, kid, r), is("waited for", s, waitpid(r, &st, 0), r);
  if (s == S || s < 0) is("the child's handler", s, WIFEXITED(st) ? WEXITSTATUS(st) : -1, 5);
  else is("ended by it", s, WIFSIGNALED(st) ? WTERMSIG(st) : -1, s);
}
static void leaves(int s) { _exit(6); }
static int faults(void *a) { signal(SIGSEGV, leaves); return *(volatile int *)0; }
static int fault(void *a) {
  static volatile int zero;
  if (a == (void *)SIGSEGV) *(volatile int *)8 = 1;
  if (a == (void *)SIGFPE) return 1 / zero;
  if (a == (void *)SIGILL) __builtin_trap();
  if (!a) ((void (*)(void))16)();
  return 0;
}
static int ends(void *a) { signal(SIGTERM, SIG_DFL), kill(getpid(), SIGTERM), _exit(1); }

int main(void) {
  int st = 0;
  pthread_t t;
  me = getpid(), tid = syscall(SYS_gettid);
  all();
  pthread_create(&t, 0, waits, 0), all(), stop = 1, pthread_join(t, 0);
  sent(S), sent(-1), sent(SIGTERM), sent(SIGKILL);
  st = 0, waitpid(clone(ends, stack + sizeof stack, CLONE_VM | CLONE_VFORK | SIGCHLD, 0), &st, 0);
  is("the child ends itself", 0, WIFSIGNALED(st) ? WTERMSIG(st) : -1, SIGTERM);
  st = 0, waitpid(clone(faults, stack + sizeof stack, CLONE_VM | CLONE_VFORK | SIGCHLD, 0), &st, 0);
  is("the child's fault, its handler", 0, WIFEXITED(st) ? WEXITSTATUS(st) : -1, 6);
  static const long f[] = {SIGSEGV, SIGFPE, SIGILL, 0};
  for (int i = 0; i < 4; i++) {
    st = 0, waitpid(clone(fault, stack + sizeof stack, CLONE_VM | CLONE_VFORK | SIGCHLD, (void *)f[i]), &st, 0);
    is("the child's fault ends it", f[i], WIFSIGNALED(st) ? WTERMSIG(st) : -1, f[i] ? f[i] : SIGSEGV);
  }
  return bad;
}
