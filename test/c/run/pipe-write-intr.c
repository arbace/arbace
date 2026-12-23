/* ci-run verdict: exit 0. A blocking write into a full pipe no one drains, interrupted by another thread's pthread_kill: with
   nothing written it answers EINTR (a handler without SA_RESTART), as Linux's pipe_write waits interruptibly, and the pipe then
   holds only the bytes before it; under SA_RESTART it is made again and ends once the pipe is drained. Its buffer all readable,
   or running into an unmapped page (crt's write with the fault in place, hostWriteGuard). crt's waiting write was not
   interrupted: it waited on past the handler (rv-crt-four-2's ctl-intr2 and fw-intr2, gcc 15.2 on Linux 7.3.9: "write 5000:
   -4, handler ran 1 / drained 65536, then -11"). Checks itself (gcc's run on x86-64 to confirm). */
#define _GNU_SOURCE
#include <stdio.h>
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/mman.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static int p[2];
static pthread_t mainth;
static volatile int ran;
static long t, more;
static void h(int s) { (void)s; ran++; }
static void *other(void *x) {
  static char b[65536];
  (void)x;
  usleep(200000);
  pthread_kill(mainth, SIGUSR1);
  usleep(300000);
  t = 0;
  while (t < 65536) { long r = read(p[0], b, 65536 - t); if (r <= 0) break; t += r; }
  usleep(200000);
  fcntl(p[0], F_SETFL, O_NONBLOCK);
  more = read(p[0], b, sizeof b);
  if (more < 0) more = -errno;
  return 0;
}
static void round_(const char *name, int fault, int flags) {
  static char z[65536];
  char *m = mmap(0, 3 * 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  struct sigaction sa = {0};
  pthread_t th;
  long r;
  munmap(m + 2 * 4096, 4096);
  pipe(p);
  printf("%s\n", name);
  want("  filled", write(p[1], z, sizeof z), 65536);
  sa.sa_handler = h;
  sa.sa_flags = flags;
  sigaction(SIGUSR1, &sa, 0);
  ran = 0;
  mainth = pthread_self();
  pthread_create(&th, 0, other, 0);
  r = write(p[1], fault ? m + 2 * 4096 - 4500 : m, 5000);
  want("  write 5000", r < 0 ? -errno : r, (flags & SA_RESTART) ? 5000 : -EINTR);
  want("  the handler ran", ran, 1);
  pthread_join(th, 0);
  want("  drained", t, 65536);
  want("  then", more, (flags & SA_RESTART) ? 5000 : -EAGAIN);
  close(p[0]);
  close(p[1]);
  munmap(m, 2 * 4096);
}
int main(void) {
  round_("all readable", 0, 0);
  round_("into an unmapped page", 1, 0);
  round_("all readable, SA_RESTART", 0, SA_RESTART);
  return bad;
}
