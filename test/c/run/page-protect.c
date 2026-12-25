/* ci-run verdict: exit 0. Page protections (leftovers row 53; the c-left-rows review's medium, rvclr-adj.c's ro and none cases
   and rvclr-a13.c, gcc 15.2 on Linux): mmap's prot and mprotect(2) are kept, so a store into a PROT_READ page and any access
   to a PROT_NONE page raise SIGSEGV, si_addr the first byte the protection refuses and si_code SEGV_ACCERR (2), an unmapped
   byte's SEGV_MAPERR (1); a store across a writable and a read-only mapping writes nothing before its fault; mprotect of a
   mapping's middle page splits it; a handler that cures the fault by mprotect and returns has the access made again (a13's 5);
   a system call's buffer in a page it may not write or read answers EFAULT; mprotect answers EINVAL for an address not
   page-aligned (the system call's own: musl's mprotect rounds the address down, glibc's does not) and ENOMEM for a range with
   an unmapped page. Checks itself (gcc's run on x86-64 to confirm). */
#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <signal.h>
#include <setjmp.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/uio.h>
#include <sys/syscall.h>
static int bad;
static char big[5000];
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static sigjmp_buf jb;
static char *volatile fa, *volatile cure;
static volatile int hits, code;
static void h(int s, siginfo_t *i, void *u) {
  (void)s; (void)u; hits++; fa = i->si_addr; code = i->si_code;
  if (cure) { mprotect(cure, 4096, PROT_READ | PROT_WRITE); cure = 0; return; }
  siglongjmp(jb, 1);
}
static char *pair(int prot2) { /* two adjacent mappings, the second's protection prot2 */
  char *p = mmap(0, 8192, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  mmap(p + 4096, 4096, prot2, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0);
  return p;
}
static long r; /* TRY's answer: the fault's address less at, or 99 when none */
#define TRY(stmt, at) do { hits = 0; fa = 0; code = 0; if (sigsetjmp(jb, 1)) r = (long)(fa - (at)); else { stmt; r = 99; } } while (0)
int main(void) {
  struct sigaction a = {0}; a.sa_sigaction = h; a.sa_flags = SA_SIGINFO | SA_NODEFER; sigaction(SIGSEGV, &a, 0);
  char *ro = pair(PROT_READ), *no = pair(PROT_NONE);
  memset(ro + 4092, 0x11, 4);
  TRY(*(volatile long *)(ro + 4092) = 0x7777777777777777, ro + 4096);
  want("ro: 8-byte store across faults at the seam", r, 0);
  want("its si_code SEGV_ACCERR", code, 2);
  want("its first half not written", *(unsigned *)(ro + 4092), 0x11111111u);
  TRY((void)*(volatile long *)(ro + 4092), ro);
  want("ro: 8-byte load across", r, 99);
  TRY(*(volatile short *)(ro + 4095) = 1, ro + 4096);
  want("ro: 2-byte store at the seam faults there", r, 0);
  TRY((void)*(volatile long *)(no + 4092), no + 4096);
  want("none: 8-byte load across faults at the seam", r, 0);
  want("its si_code SEGV_ACCERR", code, 2);
  TRY(*(volatile int *)(no + 4094) = 1, no + 4096);
  want("none: 4-byte store across faults at the seam", r, 0);
  char *p = mmap(0, 3 * 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  want("mprotect of the middle page", mprotect(p + 4096, 4096, PROT_READ), 0);
  TRY(*(volatile char *)(p + 4095) = 1, p);
  want("a store before it", r, 99);
  TRY(*(volatile char *)(p + 4096 + 5) = 1, p + 4096);
  want("a store in it faults at its byte", r, 5);
  TRY(*(volatile char *)(p + 8192) = 1, p);
  want("a store after it", r, 99);
  TRY((void)*(volatile char *)(p + 4097), p);
  want("a load in it", r, 99);
  want("mprotect back to read-write", mprotect(p + 4096, 4096, PROT_READ | PROT_WRITE), 0);
  TRY(*(volatile char *)(p + 4096 + 5) = 3, p);
  want("the store now", r, 99);
  want("its byte", p[4096 + 5], 3);
  want("mprotect to none", mprotect(p, 3 * 4096, PROT_NONE), 0);
  TRY((void)*(volatile char *)(p + 8200), p);
  want("a load faults at its byte", r, 8200);
  munmap(p + 4096, 4096);
  TRY((void)*(volatile char *)(p + 4096), p + 4096);
  want("an unmapped byte's si_code SEGV_MAPERR", r == 0 && code == 1, 1);
  errno = 0;
  want("mprotect across an unmapped page: ENOMEM", mprotect(p, 3 * 4096, PROT_READ) == -1 && errno == ENOMEM, 1);
  errno = 0;
  want("mprotect(2) of an address not page-aligned: EINVAL",
       syscall(SYS_mprotect, p + 1, 4096, PROT_READ) == -1 && errno == EINVAL, 1);
  /* rvclr-a13.c: a PROT_NONE page, the handler cures it by mprotect and returns, the store made again */
  char *pg = mmap(0, 4096, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  cure = pg; hits = 0;
  *(volatile char *)pg = 5;
  want("a13: the store made again after the cure", *(volatile char *)pg, 5);
  want("a13: handler calls", hits, 1);
  hits = 0;
  int z = open("/dev/zero", O_RDONLY), fd[2]; pipe(fd);
  char *r1 = mmap(0, 4096, PROT_READ, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  errno = 0;
  want("read(2) into a read-only page", read(z, r1, 8), -1);
  want("its errno EFAULT", errno, EFAULT);
  errno = 0;
  want("write(2) from a PROT_NONE page", write(fd[1], no + 4096, 8), -1);
  want("its errno EFAULT", errno, EFAULT);
  want("read(2) across a writable and a read-only mapping: the writable prefix", read(z, ro + 4092, 8), 4);
  want("the same of /dev/urandom", read(open("/dev/urandom", O_RDONLY), ro + 4092, 8), 4);
  /* a pipe's chunk whole or not at all (Linux's pipe_read), its bytes left for the next read (crt-devread-1225) */
  struct iovec iv[2] = { { big, 4 }, { ro + 4092, 8 } };
  char *w2 = mmap(0, 12288, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0); mprotect(w2 + 8192, 4096, PROT_READ);
  write(fd[1], big, 8); errno = 0;
  want("8 bytes of a pipe into 4 writable: EFAULT", read(fd[0], ro + 4092, 8) == -1 && errno == EFAULT, 1);
  want("the 8 left", read(fd[0], big, 100), 8);
  write(fd[1], big, 12); errno = 0;
  want("12 by readv, 8 writable: EFAULT", readv(fd[0], iv, 2) == -1 && errno == EFAULT, 1);
  want("the 12 left", read(fd[0], big, 100), 12);
  write(fd[1], big, 5000);
  want("5000 into 4096: the first page", read(fd[0], w2 + 4096, 5000), 4096);
  want("the rest", read(fd[0], big, 5000), 904);
  want("no SIGSEGV from the calls", hits, 0);
  return bad;
}
