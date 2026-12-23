/* ci-run verdict: exit 0. One thread, ITIMER_REAL's SIGALRM during a blocking write into a full pipe (its buffer all readable, and
   running into an unmapped page) and during a read of an empty pipe: EINTR with nothing moved under a handler without
   SA_RESTART; under SA_RESTART the read is made again and takes the byte the handler wrote. crt's single thread wrote and read
   the host directly, and alarm never fired (rv-crt-four-2's ctl-intr1 and fw-intr1, gcc 15.2 on Linux 7.3.9: "alarm ran 1,
   write 5000: -4"). Checks itself (gcc's run on x86-64 to confirm). */
#define _GNU_SOURCE
#include <stdio.h>
#include <errno.h>
#include <signal.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/time.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static long res(long r) { return r < 0 ? -errno : r; }
static volatile int ran;
static int q[2];
static void h(int s) { (void)s; ran++; }
static void hw(int s) { (void)s; ran++; write(q[1], "x", 1); }
static void arm(void (*f)(int), int flags) {
  struct sigaction sa = {0};
  struct itimerval t = {{0, 0}, {0, 100000}};
  sa.sa_handler = f;
  sa.sa_flags = flags;
  sigaction(SIGALRM, &sa, 0);
  ran = 0;
  setitimer(ITIMER_REAL, &t, 0);
}
int main(void) {
  static char z[65536];
  char c = 0;
  char *m = mmap(0, 3 * 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  int p[2];
  munmap(m + 2 * 4096, 4096);
  pipe(p);
  want("filled", write(p[1], z, sizeof z), 65536);
  arm(h, 0);
  want("write 5000, all readable", res(write(p[1], m, 5000)), -EINTR);
  want("  the handler ran", ran, 1);
  arm(h, 0);
  want("write 5000, into an unmapped page", res(write(p[1], m + 2 * 4096 - 4500, 5000)), -EINTR);
  want("  the handler ran", ran, 1);
  pipe(q);
  arm(h, 0);
  want("read of an empty pipe", res(read(q[0], &c, 1)), -EINTR);
  want("  the handler ran", ran, 1);
  arm(hw, SA_RESTART);
  want("read, SA_RESTART", res(read(q[0], &c, 1)), 1);
  want("  the handler's byte", c, 'x');
  want("  the handler ran", ran, 1);
  return bad;
}
