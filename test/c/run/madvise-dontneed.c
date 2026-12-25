/* ci-run verdict: exit 0. madvise(MADV_DONTNEED) of private anonymous pages: they read as zeros afterwards, the pages beside them
   keep their bytes, a length counts whole pages; its errors are Linux's (EINVAL for an address inside a page and for an advice
   it does not know, ENOMEM for a range with a hole, the pages before and after the hole zeroed all the same). A shared mapping
   keeps its bytes and a file's private one reads the file again. MADV_REMOVE makes a hole in a shared mapping's file; MADV_FREE is refused
   (EINVAL) for all but private anonymous pages. crt answered 0 to every call and kept the bytes. Checks itself. */
#define _GNU_SOURCE
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/syscall.h>
#include <unistd.h>
#define P 4096
static int bad;
static void want(const char *what, int got, int exp) {
  if (got != exp) { printf("BAD %s: %d, want %d\n", what, got, exp); bad = 1; } else printf("%s: %d\n", what, got);
}
static int adv(void *p, size_t n, int a) { errno = 0; return madvise(p, n, a) ? errno : 0; }
int main(void) {
  unsigned char *p = mmap(0, 6 * P, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  memset(p, 7, 6 * P);
  want("dontneed", adv(p + P, 2 * P, MADV_DONTNEED), 0);
  want("its first byte", p[P], 0);
  want("its last byte", p[3 * P - 1], 0);
  want("the byte before", p[P - 1], 7);
  want("the byte after", p[3 * P], 7);
  p[P] = 9;
  want("written again", p[P], 9);
  want("one byte's length", adv(p + 3 * P, 1, MADV_DONTNEED), 0);
  want("is the whole page", p[4 * P - 1], 0);
  want("and no more", p[4 * P], 7);
  want("length 0", adv(p, 0, MADV_DONTNEED), 0);
  want("keeps the bytes", p[0], 7);
  want("an address inside a page", adv(p + 1, P, MADV_DONTNEED) == EINVAL, 1);
  want("an unknown advice", adv(p, P, 77) == EINVAL, 1);
  want("willneed", adv(p, P, MADV_WILLNEED), 0);
  want("keeps the bytes too", p[0], 7);
  mprotect(p, P, PROT_READ);
  want("a read-only page", adv(p, P, MADV_DONTNEED), 0);
  want("reads zero", p[0], 0);
  mprotect(p, P, PROT_READ | PROT_WRITE);
  memset(p, 7, 6 * P);
  munmap(p + 2 * P, P);
  want("a hole", adv(p + P, 3 * P, MADV_DONTNEED) == ENOMEM, 1);
  want("before the hole", p[P], 0);
  want("after the hole", p[3 * P], 0);
  want("past the range", p[4 * P], 7);
  unsigned char *big = mmap(0, 1 << 24, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  memset(big, 5, 1 << 24);
  want("16 MiB", adv(big, 1 << 24, MADV_DONTNEED), 0);
  int sum = 0;
  for (int i = 0; i < 1 << 24; i += 511) sum |= big[i];
  want("all zero", sum, 0);
  p = mmap(0, P, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
  p[0] = 7;
  want("a shared mapping", adv(p, P, MADV_DONTNEED), 0);
  want("keeps its bytes", p[0], 7);
  char name[] = "madvise-dontneed-XXXXXX";
  int f = mkstemp(name);
  unlink(name);
  write(f, "abc", 3);
  p = mmap(0, P, PROT_READ | PROT_WRITE, MAP_PRIVATE, f, 0);
  p[1] = 'x';
  want("a file's private mapping", adv(p, P, MADV_DONTNEED), 0);
  want("reads the file again", p[1], 'b');
  unsigned long top = syscall(SYS_brk, 0); /* musl's sbrk grows nothing */
  p = (unsigned char *)((top + P - 1) & -P);
  syscall(SYS_brk, p + P);
  p[0] = 7;
  want("the heap", adv(p, P, MADV_DONTNEED), 0);
  want("reads zero", p[0], 0);
  /* MADV_REMOVE, a hole in a shared file's; MADV_FREE, for private anonymous pages alone (emu-shared-atomics-1225) */
  unsigned char *q = mmap(0, P, PROT_READ | PROT_WRITE, MAP_PRIVATE, f, 0);
  p = mmap(0, P, PROT_READ | PROT_WRITE, MAP_SHARED, f, 0);
  want("free, a file's", adv(p, P, MADV_FREE) == EINVAL && adv(q, P, MADV_FREE) == EINVAL, 1);
  want("remove, a private file's", adv(q, P, MADV_REMOVE) == EACCES, 1);
  want("keeps the bytes", p[1], 'b');
  char c = 1;
  want("remove, a shared file's", adv(p, P, MADV_REMOVE), 0);
  want("reads zero", p[1], 0);
  want("in the file too", pread(f, &c, 1, 1) == 1 && c == 0, 1);
  p = mmap(0, P, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
  p[0] = 7;
  want("free, a shared one", adv(p, P, MADV_FREE) == EINVAL, 1);
  want("remove", adv(p, P, MADV_REMOVE), 0);
  want("reads zero", p[0], 0);
  p = mmap(0, P, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  want("remove, a private one", adv(p, P, MADV_REMOVE) == EINVAL, 1);
  want("free", adv(p, P, MADV_FREE), 0);
  return bad;
}
