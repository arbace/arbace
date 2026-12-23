/* ci-run verdict: exit 0. SA_RESETHAND resets the handler alone: once a signal is delivered the action is SIG_DFL, and its
   sa_flags keep SA_RESETHAND, inside the handler and after it, as Linux's get_signal sets sa_handler and nothing else. Both
   for a raised SIGUSR1 (deliver) and for a fault's SIGSEGV (SyncSignal). crt cleared the bit too (the reading of
   crs23-signals, S2; main's gcc 15.2 with musl). Checks itself. */
#include <stdio.h>
#include <signal.h>
#include <setjmp.h>
#include <sys/mman.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static volatile int dfl, keep, ran;
static void look(int s) {
  struct sigaction o;
  sigaction(s, 0, &o);
  dfl = o.sa_handler == SIG_DFL;
  keep = (o.sa_flags & SA_RESETHAND) != 0;
}
static void h(int s) { ran++; look(s); }
static sigjmp_buf jb;
static void hs(int s) { ran++; look(s); siglongjmp(jb, 1); }
int main(void) {
  struct sigaction sa = {0};
  sa.sa_handler = h;
  sa.sa_flags = SA_RESETHAND;
  sigaction(SIGUSR1, &sa, 0);
  raise(SIGUSR1);
  want("SIGUSR1: the handler ran", ran, 1);
  want("  inside, SIG_DFL", dfl, 1);
  want("  inside, SA_RESETHAND kept", keep, 1);
  look(SIGUSR1);
  want("  after, SIG_DFL", dfl, 1);
  want("  after, SA_RESETHAND kept", keep, 1);
  char *p = mmap(0, 4096, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  sa.sa_handler = hs;
  sigaction(SIGSEGV, &sa, 0);
  ran = dfl = keep = 0;
  if (sigsetjmp(jb, 1) == 0) *(volatile char *)p = 1;
  want("SIGSEGV: the handler ran", ran, 1);
  want("  inside, SIG_DFL", dfl, 1);
  want("  inside, SA_RESETHAND kept", keep, 1);
  look(SIGSEGV);
  want("  after, SIG_DFL", dfl, 1);
  want("  after, SA_RESETHAND kept", keep, 1);
  return bad;
}
