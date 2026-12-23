/* ci-run verdict: exit 0. A pipe's write across a fault when the pipe holds bytes: Linux's pipe_write first merges the head's
   total_len & 4095 bytes into the pipe's last page when the pipe is not empty and they fit, then copies whole pages, a page it
   cannot copy whole counting nothing; the buffer 4500 readable bytes, then an unmapped page (the review of 52a10acebd's
   pfault.c; Linux, 4 KiB pages): an empty pipe's write of 5000 4096; 10 bytes held, a write of 5000 904, a writev of 100+4900
   904; a write of 300 all readable 300. crt answers whole pages from the buffer's start (pipeFault: 4096 for both 904s), a
   known difference (test/c/check-known.edn, the class pipe-fault; SPEC §12.1) until crt lets the host's pipe_write answer.
   Checks itself (gcc's run on x86-64 to confirm). */
#include <stdio.h>
#include <errno.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/uio.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static long res(long r) { return r < 0 ? -errno : r; }
int main(void) {
  char *m = mmap(0, 3 * 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  munmap(m + 2 * 4096, 4096);
  char *src = m + 2 * 4096 - 4500; /* 4500 readable bytes, then the unmapped page */
  int p[2];
  pipe(p);
  want("empty pipe, write 5000", res(write(p[1], src, 5000)), 4096);
  close(p[0]);
  close(p[1]);
  pipe(p);
  write(p[1], "0123456789", 10);
  want("10 bytes held, write 5000", res(write(p[1], src, 5000)), 904);
  close(p[0]);
  close(p[1]);
  pipe(p);
  write(p[1], "0123456789", 10);
  struct iovec v[2] = {{m, 100}, {src + 100, 4900}};
  want("10 bytes held, writev 100+4900", res(writev(p[1], v, 2)), 904);
  close(p[0]);
  close(p[1]);
  pipe(p);
  write(p[1], "0123456789", 10);
  want("10 bytes held, write 300", res(write(p[1], src, 300)), 300);
  close(p[0]);
  close(p[1]);
  return bad;
}
