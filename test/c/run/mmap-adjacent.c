/* ci-run verdict: exit 0. Accesses across two adjacent mappings, and across a mapping's end into an unmapped page (the
   c-left-rows review's row 21, rv-c-left-rows' rvclr-adj.c, gcc 15.2's run on x86-64 Linux 7.3.9 for each line): a 16-byte
   and a long double store and load across two writable mappings, read(2) and a path across them (ci faulted at the access's
   first byte: crt's W wanted one slab); a load, a store, a 16-byte store and musl's memcpy across into an unmapped page fault
   with si_addr at the first byte not mapped, the seam. Checks itself. */
#include <stdio.h>
#include <string.h>
#include <signal.h>
#include <setjmp.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static sigjmp_buf jb; static char *volatile fa; static volatile int hits;
static void h(int s, siginfo_t *i, void *u) { (void)s; (void)u; hits++; fa = i->si_addr; siglongjmp(jb, 1); }
static char *pair(int unmapped) {
  char *p = mmap(0, 8192, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  if (unmapped) munmap(p + 4096, 4096); else mmap(p + 4096, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0);
  return p;
}
/* the fault's distance from the seam into d, 1000 when none (sigsetjmp the whole controlling expression, 7.13.1.1) */
#define FAULT(d, stmt, p) do { hits = 0; fa = 0; if (!sigsetjmp(jb, 1)) { stmt; d = 1000; } else d = (long)(fa - ((p) + 4096)); } while (0)
static long d;
int main(void) {
  struct sigaction a = {0}; a.sa_sigaction = h; a.sa_flags = SA_SIGINFO; sigaction(SIGSEGV, &a, 0);
  char *rw = pair(0), *un = pair(1);
  __int128 v = ((__int128)0x0102030405060708 << 64) | 0x1112131415161718;
  FAULT(d, *(__int128 *)(rw + 4088) = v, rw); want("rw: 16-byte store, no fault", d, 1000);
  want("rw: 16-byte load", *(__int128 *)(rw + 4088) == v, 1);
  want("rw: its high half after the seam", *(long long *)(rw + 4096), 0x0102030405060708);
  long double ld = 1.25L;
  FAULT(d, *(long double *)(rw + 4090) = ld, rw); want("rw: long double store, no fault", d, 1000);
  want("rw: long double load", *(long double *)(rw + 4090) == ld, 1);
  int fd[2]; pipe(fd); write(fd[1], "0123456789abcdef", 16);
  long r = 0;
  FAULT(d, r = read(fd[0], rw + 4088, 16), rw); want("rw: read(2) across, no fault", d, 1000);
  want("rw: read returned", r, 16);
  want("rw: read bytes", memcmp(rw + 4088, "0123456789abcdef", 16), 0);
  strcpy(rw + 4092, "/dev/null");
  int nfd = open(rw + 4092, O_RDONLY);
  want("rw: open of a path across the seam", nfd >= 0, 1);
  FAULT(d, (void)*(volatile long *)(un + 4092), un); want("unmapped: 8-byte load, si_addr", d, 0);
  FAULT(d, *(volatile long *)(un + 4092) = 1, un); want("unmapped: 8-byte store, si_addr", d, 0);
  FAULT(d, *(volatile __int128 *)(un + 4088) = v, un); want("unmapped: 16-byte store, si_addr", d, 0);
  FAULT(d, memcpy(un + 4090, "0123456789", 10), un); want("unmapped: memcpy across, si_addr", d, 0);
  want("handler calls, the last fault's", hits, 1);
  return bad;
}
