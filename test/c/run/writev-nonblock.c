/* ci-run verdict: exit 0. writev(2) on an O_NONBLOCK pipe is one write of all its iovecs, as Linux's pipe_write takes the whole
   iterator: their sum decides PIPE_BUF's all or nothing and the count. crt wrote each iovec by a write of its own: 2 bytes
   where Linux answers EAGAIN, 64096 where it answers 65536 (the review of b0cac56b92, F2; gcc 15.2 on x86-64 gives each line).
   Checks itself. */
#define _GNU_SOURCE
#include <stdio.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/uio.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static char big[70000];
static long res(long r) { return r < 0 ? -errno : r; }
int main(void) {
  int p[2];
  struct iovec v[2];
  pipe2(p, O_NONBLOCK);
  want("write 65534", write(p[1], big, 65534), 65534);
  v[0].iov_base = "ab"; v[0].iov_len = 2; v[1].iov_base = "cd"; v[1].iov_len = 2;
  errno = 0;
  want("writev 2+2 with 2 bytes of the last page free: -EAGAIN", res(writev(p[1], v, 2)), -EAGAIN);
  errno = 0;
  want("write 2 then", res(write(p[1], "ab", 2)), 2);
  pipe2(p, O_NONBLOCK);
  v[0].iov_base = big; v[0].iov_len = 60000; v[1].iov_base = big; v[1].iov_len = 10000;
  errno = 0;
  want("writev 60000+10000 into an empty pipe", res(writev(p[1], v, 2)), 65536);
  pipe2(p, O_NONBLOCK);
  want("write 61440", write(p[1], big, 61440), 61440);
  v[0].iov_len = 3000; v[1].iov_len = 3000;
  errno = 0;
  want("61440 held, writev 3000+3000 (over PIPE_BUF)", res(writev(p[1], v, 2)), 4096);
  pipe2(p, O_NONBLOCK);
  want("write 61441", write(p[1], big, 61441), 61441);
  v[0].iov_len = 2000; v[1].iov_len = 2096;
  errno = 0;
  want("61441 held, writev 2000+2096 (PIPE_BUF whole): -EAGAIN", res(writev(p[1], v, 2)), -EAGAIN);
  return bad;
}
