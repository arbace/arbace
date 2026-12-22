/* Signals in a static executable (cr12-exe2-1222, doc/core/BACKEND-PILOT.md §29.1), through musl's sigaction, sigaltstack,
   sigsetjmp: the kernel enters a handler at its function's own address, on C's own stack. A line a part, sig.out gcc 15.2.0's
   output; ci runs one process with no asynchronous signal, so the evaluator is no judge here. */
#define _GNU_SOURCE
#include <errno.h>
#include <fenv.h>
#include <setjmp.h>
#include <signal.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <unistd.h>
typedef unsigned long u64;
static void say(const char *tag, u64 v) {
  char b[64]; int k = 0;
  while (*tag) b[k++] = *tag++;
  b[k++] = ' ';
  for (int i = 60; i >= 0; i -= 4) b[k++] = "0123456789abcdef"[(v >> i) & 15];
  b[k++] = '\n';
  write(1, b, k);
}
static volatile u64 h;
static void mix(u64 v) { h = (h ^ v) * 1099511628211ul; h ^= h >> 29; }
static void on(int s, void (*f)(int, siginfo_t *, void *), int flags, int blocked) {
  struct sigaction a; memset(&a, 0, sizeof a);
  a.sa_sigaction = f; a.sa_flags = SA_SIGINFO | flags;
  if (blocked) sigaddset(&a.sa_mask, blocked);
  sigaction(s, &a, 0);
}
/* the arguments, a handler in a handler, a signal held by the mask until the handler returns */
static volatile int depth;
static void show(int s, siginfo_t *i, void *u) {
  int d = ++depth; mix(s * 100 + d); mix(i->si_signo); mix(i->si_code); mix(i->si_pid == getpid()); mix(u != 0);
  if (s == SIGUSR1) { raise(SIGUSR2); mix(depth); raise(SIGHUP); mix(depth); }
  mix(d); depth = d;
}
static void plain(int s) { mix(s + 1000); }
/* interrupted anywhere: float, wide and aggregate work with calls, beside a handler that does the same */
struct S { double d[5]; long l[9]; };
static struct S step(struct S a, unsigned _BitInt(200) w, long double x, int k) {
  char v[(k & 63) + 1]; memset(v, k, sizeof v);
  for (int i = 0; i < 5; i++) a.d[i] = a.d[i] * 1.0000001 + v[k & 31 & (sizeof v - 1)];
  for (int i = 0; i < 9; i++) a.l[i] = a.l[i] * 31 + (long)(w >> (i * 20)) + (long)x;
  return a;
}
static u64 work(int n) {
  struct S s = { { 1, 2, 3, 4, 5 }, { 1, 2, 3 } }; unsigned _BitInt(200) w = 12345; long double x = 1.5L;
  for (int i = 0; i < n; i++) { w = w * 1000003 + i; x = x * 1.25L; if (x > 1e9L) x -= 1e9L; s = step(s, w, x, i); }
  u64 r = 0, t; for (int i = 0; i < 5; i++) { memcpy(&t, &s.d[i], 8); r = r * 31 + t; }
  for (int i = 0; i < 9; i++) r = r * 31 + s.l[i];
  return r;
}
static volatile int ticks; static volatile u64 small, bad;
static void tick(int s) { ticks++; if (work(3) != small) bad++; }
static void busy(int us) { /* us: the timer's period, longer where the machine is emulated */
  small = work(3); u64 want = work(2000);
  signal(SIGALRM, tick);
  struct itimerval t = { { 0, us }, { 0, us } }, off = { 0 };
  setitimer(ITIMER_REAL, &t, 0);
  while (ticks < 300000 / us) if (work(2000) != want) bad++;
  setitimer(ITIMER_REAL, &off, 0);
  mix(bad); mix(ticks >= 300000 / us); mix(work(2000) == want);
}
/* faults recovered on another stack, the signal mask set back each time */
static char alt[65536] __attribute__((aligned(16)));
static sigjmp_buf env;
static volatile int inside, count;
static void fault(int s, siginfo_t *i, void *u) {
  char here; inside = &here >= alt && &here < alt + sizeof alt; count++;
  siglongjmp(env, s);
}
static int deep(volatile char *p, int n) { volatile char b[4000]; b[0] = p ? p[0] + n : n; return deep(b, n + 1) + b[0]; }
static void faults(void) {
  stack_t st = { .ss_sp = alt, .ss_size = sizeof alt }; sigaltstack(&st, 0);
  on(SIGSEGV, fault, SA_ONSTACK, 0); on(SIGFPE, fault, 0, 0); on(SIGILL, fault, 0, 0);
  for (volatile int k = 0; k < 9; k++) {
    int r = sigsetjmp(env, 1);
    if (r == 0) {
      volatile int zero = 0;
      if (k % 3 == 0) *(volatile int *)0 = 1; else if (k % 3 == 1) mix(7 / zero); else if (k == 2) __builtin_trap(); else mix(deep(0, 0));
      mix(99);
    } else { mix(r); mix(inside); mix(count); sigset_t m; sigprocmask(0, 0, &m); mix(sigismember(&m, r)); mix(work(20)); }
  }
}
/* the floating environment: the handler's own, the interrupted code's kept */
static volatile int inround, inflags;
static void envs(int s) { inround = fegetround(); inflags = fetestexcept(FE_ALL_EXCEPT); fesetround(FE_UPWARD); feraiseexcept(FE_OVERFLOW); }
static void floats(void) {
  volatile double a = 1, b = 3;
  signal(SIGUSR1, envs); fesetround(FE_DOWNWARD); feclearexcept(FE_ALL_EXCEPT); a = a / b;
  raise(SIGUSR1);
  mix(inround); mix(inflags); mix(fegetround()); mix(fetestexcept(FE_ALL_EXCEPT)); fesetround(FE_TONEAREST);
}
static void pending(void) {
  sigset_t s, p; sigemptyset(&s); sigaddset(&s, SIGUSR2); signal(SIGUSR2, plain);
  sigprocmask(SIG_BLOCK, &s, 0); raise(SIGUSR2); mix(1); sigpending(&p); mix(sigismember(&p, SIGUSR2)); sigprocmask(SIG_UNBLOCK, &s, 0); mix(2);
  signal(SIGUSR2, SIG_IGN); raise(SIGUSR2); mix(3);
  int fd[2]; pipe(fd); struct sigaction a = { 0 }; a.sa_handler = plain; sigaction(SIGALRM, &a, 0); ualarm(2000, 0);
  char c; mix(read(fd[0], &c, 1) == -1 && errno == EINTR);
}
int main(int argc, char **argv) {
  h = 1; on(SIGUSR1, show, 0, SIGHUP); on(SIGUSR2, show, 0, 0); on(SIGHUP, show, 0, 0); raise(SIGUSR1); mix(depth); say("args", h);
  h = 1; busy(argc > 1 ? atoi(argv[1]) : 100); say("busy", h);
  h = 1; faults(); say("faults", h);
  h = 1; floats(); say("floats", h);
  h = 1; pending(); say("pending", h);
  signal(SIGTERM, SIG_DFL); raise(SIGTERM);
  return 1;
}
