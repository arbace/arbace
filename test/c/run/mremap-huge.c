/* ci-run verdict: exit 0. mremap(2), the raw system call (musl's wrapper answers ENOMEM itself for a new length past
   PTRDIFF_MAX), at the lengths' edges (the review of 2dc6514e3e: crt's old + oldsz wrapped, its checks skipped and Unmap given
   a wrapped size; main's mremap-raw.c on Linux 7.3.9): an old length of -4096 (with a new one of 4096 or 8192, either flag),
   -8192 grown to -4096, a new length of -1, 0 (either flag) or -8192, an old length of -1, or of 0 on a private mapping:
   EINVAL, both pages of the mapping left as they were. Checks itself (gcc's run on x86-64 to confirm). */
#define _GNU_SOURCE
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
static void h(int s) { (void)s; siglongjmp(jb, 1); }
static int faults(volatile char *p) { if (!sigsetjmp(jb, 1)) { *p = *p + 0; return 0; } return 1; }
int main(void) {
  signal(SIGSEGV, h);
  unsigned long c[][3] = {{-4096ul, 4096, 0}, {-4096ul, 4096, 1}, {-4096ul, 8192, 1}, {-8192ul, -4096ul, 1}, {8192, -1ul, 1},
                          {8192, 0, 1}, {8192, 0, 0}, {8192, -8192ul, 1}, {-1ul, 4096, 0}, {-1ul, 4096, 1}, {0, 4096, 1}};
  for (int i = 0; i < 11; i++) {
    char *p = mmap(0, 8192, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    p[0] = 5; p[4096] = 6;
    char what[96];
    snprintf(what, sizeof what, "old %#lx new %#lx flags %lu", c[i][0], c[i][1], c[i][2]);
    long r = syscall(SYS_mremap, p, c[i][0], c[i][1], c[i][2]);
    want(what, r < 0 ? -errno : 0, -EINVAL);
    want("  both pages still mapped (no fault)", faults(p) + faults(p + 4096), 0);
    want("  their bytes", p[0] * 10 + p[4096], 56);
    munmap(p, 8192);
  }
  return bad;
}
