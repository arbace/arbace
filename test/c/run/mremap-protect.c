/* ci-run verdict: exit 0. mremap(2) moves a mapping's protection with its pages (the review of ccdadab15a, M1; prot-edges.c,
   gcc 15.2 on Linux 7.3.9): a PROT_READ page grown to three pages by MREMAP_MAYMOVE keeps its bytes and its protection, a
   store into it SIGSEGV with SEGV_ACCERR (2); a PROT_NONE page grown so moves, a load from it SEGV_ACCERR; a shrinking mremap
   keeps it in place; a range of two protections (two mappings to Linux) fails with EFAULT. crt grew a mapping by a fresh
   read-write one (the store went through) and failed a PROT_NONE one with EFAULT. Checks itself (gcc's run on x86-64 to
   confirm). */
#define _GNU_SOURCE
#include <stdio.h>
#include <errno.h>
#include <signal.h>
#include <setjmp.h>
#include <sys/mman.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static sigjmp_buf jb;
static volatile int code;
static void h(int s, siginfo_t *i, void *u) { (void)s; (void)u; code = i->si_code; siglongjmp(jb, 1); }
static int store(volatile char *p) { code = 0; if (!sigsetjmp(jb, 1)) { *p = 1; return 0; } return code; }
static int load(volatile char *p) { code = 0; if (!sigsetjmp(jb, 1)) { char c = *p; (void)c; return 0; } return code; }
int main(void) {
  struct sigaction sa = {0};
  sa.sa_sigaction = h; sa.sa_flags = SA_SIGINFO;
  sigaction(SIGSEGV, &sa, 0);
  char *r = mmap(0, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  r[0] = 42; r[4095] = 7;
  want("mprotect PROT_READ", mprotect(r, 4096, PROT_READ), 0);
  char *r2 = mremap(r, 4096, 3 * 4096, MREMAP_MAYMOVE);
  want("mremap grow PROT_READ", r2 != MAP_FAILED, 1);
  want("its first byte", r2[0], 42);
  want("its last old byte", r2[4095], 7);
  want("its new bytes zero", r2[2 * 4096 + 5], 0);
  want("a store into its old page: SEGV code", store(r2), 2);
  want("a store into its new pages: SEGV code", store(r2 + 2 * 4096), 2);
  want("a load from it", load(r2 + 4096), 0);
  char *q = mmap(0, 4096, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  char *q2 = mremap(q, 4096, 3 * 4096, MREMAP_MAYMOVE);
  want("mremap grow PROT_NONE", q2 != MAP_FAILED, 1);
  want("a load from it: SEGV code", load(q2 + 4096), 2);
  want("mprotect it read-write", mprotect(q2, 3 * 4096, PROT_READ | PROT_WRITE), 0);
  want("then a store", store(q2 + 2 * 4096), 0);
  char *x = mmap(0, 2 * 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  want("mprotect its second page PROT_READ", mprotect(x + 4096, 4096, PROT_READ), 0);
  errno = 0;
  want("mremap across two protections fails", mremap(x, 2 * 4096, 3 * 4096, MREMAP_MAYMOVE) == MAP_FAILED, 1);
  want("its errno EFAULT", errno, EFAULT);
  want("its first page still writable", store(x), 0);
  char *w = mremap(r2, 3 * 4096, 4096, 0);
  want("mremap shrink in place", w == r2, 1);
  want("still read-only: SEGV code", store(w), 2);
  return bad;
}
