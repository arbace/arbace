/* ci-run verdict: exit 0. mprotect(2)'s edges, the raw system call (musl's mprotect rounds the start down and the end up
   itself), as Linux 7.3.9 answers them (the review of ccdadab15a, L1 and M2): a length not a page's multiple rounded up, so
   that a length of 1 protects the whole page (a store at its last byte SIGSEGV, SEGV_ACCERR); a length of 0 answers 0; a
   length whose end wraps ENOMEM; a start not page-aligned EINVAL; PROT_SEM (8) accepted; any other bit past
   READ|WRITE|EXEC (0x10, 0x20, 0x100) EINVAL, and PROT_GROWSDOWN, PROT_GROWSUP or both on a mapping without them EINVAL,
   both before the length is looked at (a length of 0 too).
   crt ignored the unknown bits and took the length to the byte. Checks itself (gcc's run on x86-64 to confirm). */
#include <stdio.h>
#include <errno.h>
#include <signal.h>
#include <setjmp.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/syscall.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static sigjmp_buf jb;
static volatile int code;
static void h(int s, siginfo_t *i, void *u) { (void)s; (void)u; code = i->si_code; siglongjmp(jb, 1); }
static int store(volatile char *p) { code = 0; if (!sigsetjmp(jb, 1)) { *p = 1; return 0; } return code; }
static long mp(void *a, unsigned long n, unsigned long prot) {
  long r = syscall(SYS_mprotect, a, n, prot);
  return r < 0 ? -errno : r;
}
int main(void) {
  struct sigaction sa = {0};
  sa.sa_sigaction = h; sa.sa_flags = SA_SIGINFO;
  sigaction(SIGSEGV, &sa, 0);
  char *m = mmap(0, 4 * 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  want("length 1", mp(m, 1, PROT_READ), 0);
  want("a store at the page's last byte: SEGV code", store(m + 4095), 2);
  want("a store in the next page", store(m + 4096), 0);
  want("length 0", mp(m + 4096, 0, PROT_READ), 0);
  want("then a store", store(m + 4096), 0);
  want("length -1", mp(m + 4096, (unsigned long)-1, PROT_READ), -ENOMEM);
  want("an unaligned start", mp(m + 1, 4096, PROT_READ), -EINVAL);
  want("PROT_SEM", mp(m + 4096, 4096, PROT_READ | 0x8), 0);
  want("then a store: SEGV code", store(m + 4096), 2);
  want("0x10", mp(m + 2 * 4096, 4096, PROT_READ | 0x10), -EINVAL);
  want("0x20", mp(m + 2 * 4096, 4096, PROT_READ | 0x20), -EINVAL);
  want("0x100", mp(m + 2 * 4096, 4096, PROT_READ | 0x100), -EINVAL);
  want("PROT_GROWSDOWN", mp(m + 2 * 4096, 4096, PROT_READ | 0x1000000), -EINVAL);
  want("PROT_GROWSUP", mp(m + 2 * 4096, 4096, PROT_READ | 0x2000000), -EINVAL);
  want("both", mp(m + 2 * 4096, 4096, PROT_READ | 0x3000000), -EINVAL);
  want("both, length 0", mp(m + 2 * 4096, 0, PROT_READ | 0x3000000), -EINVAL);
  want("both from start+1", mp(m + 2 * 4096 + 1, 4096, PROT_READ | 0x3000000), -EINVAL);
  want("PROT_GROWSDOWN, length 0", mp(m + 2 * 4096, 0, PROT_READ | 0x1000000), 0);
  want("PROT_GROWSUP, length 0", mp(m + 2 * 4096, 0, PROT_READ | 0x2000000), 0);
  want("0x100, length 0", mp(m + 2 * 4096, 0, PROT_READ | 0x100), 0);
  want("from start+1, length 0", mp(m + 2 * 4096 + 1, 0, PROT_READ), -EINVAL);
  want("the refused left it writable", store(m + 2 * 4096), 0);
  return bad;
}
