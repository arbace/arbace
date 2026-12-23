/* ci-run verdict: exit 0. Linux reruns a faulting access each time the SIGSEGV handler returns, as often as it returns
   (the c-left-rows review's row 23, main's ruling): a handler that maps the page only on its second call ("2 calls 5"), and
   one that cures nothing and siglongjmps on its third ("3 calls"); ci ended the run after one rerun (status 139) and ran an
   uncured handler twice by two routes. rv-c-left-rows' rvclr-twice.c and rvclr-retry.c, gcc 15.2's run on x86-64 Linux 7.3.9.
   Checks itself. */
#include <stdio.h>
#include <signal.h>
#include <setjmp.h>
#include <sys/mman.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static char *pg; static volatile int calls; static sigjmp_buf jb;
static void twice(int s, siginfo_t *i, void *u) { (void)s; (void)i; (void)u;
  if (++calls == 2) mmap(pg, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0); }
static void nocure(int s, siginfo_t *i, void *u) { (void)s; (void)i; (void)u; if (++calls == 3) siglongjmp(jb, 1); }
static char *hole(void) { char *p = mmap(0, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0); munmap(p, 4096); return p; }
int main(void) {
  struct sigaction a = {0}; a.sa_sigaction = twice; a.sa_flags = SA_SIGINFO; sigaction(SIGSEGV, &a, 0);
  pg = hole();
  *(volatile char *)pg = 5;
  want("cured on the second call: the calls", calls, 2);
  want("the store made", *pg, 5);
  a.sa_sigaction = nocure; sigaction(SIGSEGV, &a, 0);
  pg = hole(); calls = 0;
  int fault = 0;
  if (!sigsetjmp(jb, 1)) { volatile char c = *(volatile char *)pg; (void)c; } else fault = 1;
  want("never cured, left on the third call: the calls", calls, 3);
  want("left by siglongjmp", fault, 1);
  return bad;
}
