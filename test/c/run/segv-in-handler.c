/* ci-run verdict: exit 139. A fault inside the SIGSEGV handler itself, SIGSEGV blocked there: Linux kills the process, the
   handler entered once, "in handler 1" printed and nothing after (the c-left-rows review's row 23, 3b: crt reran the access
   once, then ran the handler again by a second route; under a mutant that drops "a second fault ends the run" the access
   was silently dropped, "in handler 2", "after", status 0). rv-c-left-rows' rvclr-infault.c, gcc 15.2's run on x86-64
   Linux 7.3.9: status 139. */
#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <sys/mman.h>
static char *pg; static volatile int calls;
static void bad(int s, siginfo_t *i, void *u) { (void)s; (void)i; (void)u; calls++; printf("in handler %d\n", calls); fflush(stdout);
  if (calls > 5) _exit(7); (void)*(volatile char *)(pg + 1); }
int main(void) {
  pg = mmap(0, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0); munmap(pg, 4096);
  struct sigaction a = {0}; a.sa_sigaction = bad; a.sa_flags = SA_SIGINFO; sigaction(SIGSEGV, &a, 0);
  (void)*(volatile char *)pg;
  printf("after\n");
  return 0;
}
