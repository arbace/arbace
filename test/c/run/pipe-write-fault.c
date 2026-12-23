/* ci-run verdict: exit 0. write(2) and writev(2) to a pipe from a buffer that runs into an unmapped page: Linux's pipe_write
   copies page by page and a page it cannot copy whole counts nothing, so only the whole pages before the fault are written
   (none: -1 EFAULT), the iovecs one stream: 10 bytes before the fault, -1 EFAULT (the review of e85f48d4bc's wv.c, gcc 15.2 on
   Linux 7.3.9); 5000 bytes before it (3000 of one iovec, 2000 of the next), 4096. crt answered the readable prefix's count (10,
   5000). A regular file takes the readable prefix (generic_perform_write): 10. Checks itself (gcc's run on x86-64 to
   confirm). */
#define _GNU_SOURCE
#include <stdio.h>
#include <errno.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/uio.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static long res(long r) { return r < 0 ? -errno : r; }
static char big[8192];
static char heap[3000];
int main(void) {
  char *q = mmap(0, 8192, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  memset(q, 'a', 4096);
  munmap(q + 4096, 4096);
  char *r = mmap(0, 12288, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  memset(r, 'b', 8192);
  munmap(r + 8192, 4096);
  int p[2];

  pipe(p);
  struct iovec v[2] = {{q + 4086, 20}, {"XY", 2}};
  errno = 0;
  want("writev, 10 bytes before the fault: -EFAULT", res(writev(p[1], v, 2)), -EFAULT);
  errno = 0;
  want("write, 10 bytes before the fault: -EFAULT", res(write(p[1], q + 4086, 20)), -EFAULT);
  close(p[0]);
  close(p[1]);

  pipe(p);
  struct iovec w[2] = {{heap, 3000}, {r + 8192 - 2000, 4000}};
  want("writev, 5000 bytes before the fault: a page", res(writev(p[1], w, 2)), 4096);
  want("the pipe holds it", read(p[0], big, sizeof big), 4096);
  want("write, 7192 bytes before the fault: a page", res(write(p[1], r + 1000, 8000)), 4096);
  want("the pipe holds it", read(p[0], big, sizeof big), 4096);
  close(p[0]);
  close(p[1]);

  char name[] = "pipe-write-fault-XXXXXX";
  int f = mkstemp(name);
  unlink(name);
  want("a regular file takes the readable prefix", res(write(f, q + 4086, 20)), 10);
  close(f);
  return bad;
}
