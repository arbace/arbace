/* ci-run verdict: exit 139. SA_RESETHAND: the handler runs once and returns, the action is SIG_DFL again, and the rerun of
   the faulting load takes the default: status 139, nothing printed (the c-left-rows review's row 23, 3b and 3c: crt kept
   no SA_RESETHAND, and a mutant that drops "a second fault ends the run" printed "no fault" and "2 calls", status 0).
   rv-c-left-rows' rvclr-retry-reset.c, gcc 15.2's run on x86-64 Linux 7.3.9: status 139, no output. */
#include <stdio.h>
#include <signal.h>
#include <setjmp.h>
#include <sys/mman.h>
static char *pg; static volatile int calls; static sigjmp_buf jb;
static void nocure(int s, siginfo_t *i, void *u) { (void)s; (void)i; (void)u; calls++; if (calls == 3) siglongjmp(jb, 1); }
int main(void) {
  pg = mmap(0, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0); munmap(pg, 4096);
  struct sigaction a = {0}; a.sa_sigaction = nocure; a.sa_flags = SA_SIGINFO | SA_RESETHAND;
  sigaction(SIGSEGV, &a, 0);
  if (!sigsetjmp(jb, 1)) { volatile char c = *(volatile char *)pg; (void)c; printf("no fault\n"); }
  printf("%d calls\n", calls);
  return 0;
}
