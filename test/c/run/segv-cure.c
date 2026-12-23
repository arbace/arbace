/* ci-run verdict: exit 0. A SIGSEGV handler that cures the fault by mapping the page and returns: the access is made again,
   as Linux reruns the faulting instruction (the 12-22 sweep's row 23, review-cr12-regs2-1222's w/sig.c): ci and the core's
   evaluator ended the run with the fault, the handler having run. A store and a load to an unmapped page, each cured once,
   and a 4-byte store across the end of a mapping into an unmapped next page (row 21's seam), its second page mapped by the
   handler. Checks itself (gcc's run on x86-64 to confirm). */
#include <stdio.h>
#include <signal.h>
#include <sys/mman.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static char *pg; static volatile int hits; static char *volatile last;
static void cure(int s, siginfo_t *i, void *u) {
  (void)s; (void)u; hits++; last = i->si_addr;
  mmap((void *)((unsigned long)i->si_addr & ~4095ul), 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0);
}
int main(void) {
  pg = mmap(0, 3 * 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  if (pg == MAP_FAILED) return 2;
  munmap(pg, 3 * 4096);
  struct sigaction a = {0}; a.sa_sigaction = cure; a.sa_flags = SA_SIGINFO; sigaction(SIGSEGV, &a, 0);
  *pg = 5; want("a store, cured", *pg, 5); want("its handler's calls", hits, 1); want("si_addr", last == pg, 1);
  want("a load, cured", *(volatile char *)(pg + 4096 + 7), 0); want("handler's calls", hits, 2);
  want("si_addr", last == pg + 4096 + 7, 1);
  mmap(pg + 4096, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0);
  *(volatile unsigned *)(pg + 2 * 4096 - 2) = 0x11223344u; want("a store across the seam, cured", *(volatile unsigned *)(pg + 2 * 4096 - 2), 0x11223344);
  want("handler's calls", hits, 3); want("si_addr: the next page's first byte", last == pg + 2 * 4096, 1);
  return bad;
}
