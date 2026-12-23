/* ci-run verdict: exit 0. PROT_EXEC changes nothing a C program sees of its memory (emu-protect-1223: crt keeps PROT_EXEC as a
   slab's X for the machine emulators' fetch, splitting a mapping where it changes, and reads its permissions as x86 does): each
   case runs once with PROT_EXEC and once without, and their answers must be equal and Linux's. A PROT_READ middle page of three
   refuses a store (SEGV_ACCERR at its byte), an 8-byte store across its seam faults there and writes nothing, a load across it
   and write(2) from the three pages are whole, read(2) into it answers EFAULT; a read-write middle page made so again by
   mprotect (a seam where only PROT_EXEC differs) takes an 8-byte store across each seam and read(2) and write(2) across them
   whole; a mapping made PROT_READ|PROT_WRITE|PROT_EXEC by mmap takes stores and loads; mprotect over a range with a hole answers
   ENOMEM and has protected the pages before it. Checks itself (gcc's run on x86-64 to confirm). */
#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <signal.h>
#include <setjmp.h>
#include <unistd.h>
#include <sys/mman.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static sigjmp_buf jb;
static char *volatile fa;
static volatile int code;
static void h(int s, siginfo_t *i, void *u) { (void)s; (void)u; fa = i->si_addr; code = i->si_code; siglongjmp(jb, 1); }
static long r; /* TRY's answer: the fault's address less at, or 99 when none */
#define TRY(stmt, at) do { fa = 0; code = 0; if (sigsetjmp(jb, 1)) r = (long)(fa - (at)); else { stmt; r = 99; } } while (0)
static long rw(long n) { return n < 0 ? -errno : n; }
/* one round, x either 0 or PROT_EXEC: each answer held to Linux's (want), and their weighted sum for the comparison */
static long long round_(int x) {
  long long sig = 0, k = 1;
#define NOTE(v, e) do { long long v_ = (v); want(#v, v_, e); sig += v_ * k; k *= 7; } while (0)
  int fd[2]; pipe(fd);
  char *p = mmap(0, 3 * 4096, PROT_READ | PROT_WRITE | x, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  NOTE(p == MAP_FAILED, 0);
  NOTE(rw(mprotect(p + 4096, 4096, PROT_READ | x)), 0);
  TRY(*(volatile char *)(p + 4096 + 5) = 1, p + 4096);
  NOTE(r, 5); NOTE(code, 2);
  TRY(*(volatile char *)(p + 4095) = 1, p);
  NOTE(r, 99);
  TRY(*(volatile char *)(p + 8192) = 1, p);
  NOTE(r, 99);
  memset(p + 4088, 0x22, 8);
  TRY(*(volatile long *)(p + 4092) = 0x7777777777777777, p + 4096);
  NOTE(r, 0); NOTE(code, 2); NOTE(*(unsigned *)(p + 4092) == 0x22222222u, 1);
  TRY((void)*(volatile long *)(p + 4092), p);
  NOTE(r, 99);
  NOTE(rw(write(fd[1], p, 3 * 4096)), 3 * 4096);
  NOTE(rw(read(fd[0], p + 4096, 16)), -EFAULT);
  { long got = 0, n; while (got < 3 * 4096 && (n = read(fd[0], p, 4096)) > 0) got += n; NOTE(got, 3 * 4096); } /* the pipe drained: crt hands back
     the 16 bytes the refused read took as a read of their own, 16 first, where Linux reads whole pages (a finding of
     emu-protect-1223, crt's and not PROT_EXEC's: the same in both rounds) */
  NOTE(rw(mprotect(p + 4096, 4096, PROT_READ | PROT_WRITE | x)), 0);
  TRY(*(volatile long *)(p + 4092) = 0x0102030405060708, p);
  NOTE(r, 99); NOTE(*(volatile long *)(p + 4092) == 0x0102030405060708, 1);
  TRY(*(volatile long *)(p + 8188) = 0x1112131415161718, p);
  NOTE(r, 99); NOTE(*(volatile long *)(p + 8188) == 0x1112131415161718, 1);
  for (int i = 0; i < 40; i++) p[4076 + i] = (char)i;
  NOTE(rw(write(fd[1], p + 4076, 40)), 40);
  memset(p + 8170, 0, 40);
  NOTE(rw(read(fd[0], p + 8170, 40)), 40);
  NOTE(memcmp(p + 4076, p + 8170, 40) == 0, 1);
  NOTE(rw(munmap(p + 8192, 4096)), 0);
  NOTE(rw(mprotect(p, 3 * 4096, PROT_READ | x)), -ENOMEM);
  TRY(*(volatile char *)(p + 10) = 1, p);
  NOTE(r, 10);
  TRY(*(volatile char *)(p + 4100) = 1, p + 4096);
  NOTE(r, 4);
  munmap(p, 8192);
  close(fd[0]); close(fd[1]);
  return sig;
}
int main(void) {
  struct sigaction a = {0}; a.sa_sigaction = h; a.sa_flags = SA_SIGINFO | SA_NODEFER; sigaction(SIGSEGV, &a, 0);
  printf("without PROT_EXEC:\n");
  long long plain = round_(0);
  printf("with PROT_EXEC:\n");
  long long exec = round_(PROT_EXEC);
  want("the two rounds' answers equal", exec == plain, 1);
  /* Linux's answers, the round without PROT_EXEC's */
  printf("plain's weighted sum: %lld\n", plain);
  return bad;
}
