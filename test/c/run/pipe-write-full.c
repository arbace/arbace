/* ci-run verdict: exit 0. A write across a fault (the buffer's readable bytes end at an unmapped page) into a full pipe: with
   O_NONBLOCK (pipe2's: an fcntl would make crt's host descriptor blocking) it answers EAGAIN; without, it waits for room as
   Linux's pipe_write does, then moves one whole page (4096) and stops at the fault, while a thread drains the pipe. crt's host
   write of the whole count (faultWrite, hostWriteGuard) found the host's descriptor O_NONBLOCK and answered EAGAIN to the
   blocking write, its bytes lost (the review of ccdadab15a, H1). Checks itself (gcc's run on x86-64 to confirm). */
#define _GNU_SOURCE
#include <stdio.h>
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/mman.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static long res(long r) { return r < 0 ? -errno : r; }
static int p[2];
static long t, more;
static void *drain(void *x) {
  (void)x; static char b[65536];
  usleep(200000);
  while (t < 65536) { long r = read(p[0], b, 65536 - t); if (r <= 0) break; t += r; }
  usleep(300000);
  fcntl(p[0], F_SETFL, O_NONBLOCK);
  more = res(read(p[0], b, sizeof b));
  return 0;
}
int main(void) {
  char *m = mmap(0, 3 * 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  munmap(m + 2 * 4096, 4096);
  char *src = m + 2 * 4096 - 4500;
  static char z[65536];
  want("pipe", pipe(p), 0);
  want("filled", res(write(p[1], z, sizeof z)), 65536);
  int q[2];
  want("pipe2 O_NONBLOCK", pipe2(q, O_NONBLOCK), 0);
  want("filled", res(write(q[1], z, sizeof z)), 65536);
  want("full pipe, O_NONBLOCK, write 5000", res(write(q[1], src, 5000)), -EAGAIN);
  pthread_t th;
  want("create", pthread_create(&th, 0, drain, 0), 0);
  want("full pipe, write 5000", res(write(p[1], src, 5000)), 4096);
  want("join", pthread_join(th, 0), 0);
  want("drained", t, 65536);
  want("then", more, 4096);
  return bad;
}
