/* ci-run verdict: exit 0. O_NONBLOCK on a pipe, set by pipe2, by fcntl's F_SETFL and by ioctl's FIONBIO, kept by read(2),
   readv(2) and write(2): an empty pipe's read answers -1 EAGAIN where it would wait, a full pipe's write the same after the
   bytes that fit (64 KiB, the pipe's default size), and a pipe whose writer is closed 0; with a second thread alive too, and
   with a thread waiting in read on the same pipe (main's read EAGAIN, a byte each after). crt set the flag and never looked at
   it: a read waited for data, so a program that relies on EAGAIN hung (the c-left-rows round 3 review). Checks itself (gcc's
   run on x86-64 to confirm). */
#include <stdio.h>
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/uio.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static int w[2]; static volatile int started;
static int same[2];
static void *sameReader(void *x) { (void)x; char c = 0; long k = read(same[0], &c, 1); return (void *)(k == 1 ? (long)c : -1L); }
static void *waiter(void *x) { (void)x; char c; started = 1; return (void *)(long)read(w[0], &c, 1); }
static void empty(const char *what, int fd) {
  char b[8];
  errno = 0;
  long r = read(fd, b, 8);
  want(what, r == -1 && errno == EAGAIN, 1);
}
static void trial(const char *tag) {
  char b[8], line[96];
  int p[2];
  want("pipe2 O_NONBLOCK", pipe2(p, O_NONBLOCK), 0);
  snprintf(line, sizeof line, "%s: pipe2's empty read EAGAIN", tag); empty(line, p[0]);
  write(p[1], "ab", 2);
  snprintf(line, sizeof line, "%s: its bytes then", tag); want(line, read(p[0], b, 8), 2);
  snprintf(line, sizeof line, "%s: empty again EAGAIN", tag); empty(line, p[0]);
  struct iovec v[2] = {{b, 4}, {b + 4, 4}};
  errno = 0;
  snprintf(line, sizeof line, "%s: readv EAGAIN", tag); want(line, readv(p[0], v, 2) == -1 && errno == EAGAIN, 1);
  static char big[4096];
  long tot = 0, r;
  while ((r = write(p[1], big, sizeof big)) > 0) tot += r;
  snprintf(line, sizeof line, "%s: a full pipe's write EAGAIN", tag); want(line, r == -1 && errno == EAGAIN, 1);
  snprintf(line, sizeof line, "%s: the bytes that fit", tag); want(line, tot, 65536);
  close(p[1]);
  long got = 0;
  while ((r = read(p[0], big, sizeof big)) > 0) got += r;
  snprintf(line, sizeof line, "%s: read back, then end of file 0", tag); want(line, got * 10 + (r == 0), 655361);
  close(p[0]);
  int q[2]; pipe(q);
  want("F_SETFL O_NONBLOCK", fcntl(q[0], F_SETFL, fcntl(q[0], F_GETFL) | O_NONBLOCK), 0);
  snprintf(line, sizeof line, "%s: F_SETFL's empty read EAGAIN", tag); empty(line, q[0]);
  int one = 1, zero = 0, r2[2]; pipe(r2);
  want("FIONBIO 1", ioctl(r2[0], FIONBIO, &one), 0);
  snprintf(line, sizeof line, "%s: FIONBIO's empty read EAGAIN", tag); empty(line, r2[0]);
  want("FIONBIO 0", ioctl(r2[0], FIONBIO, &zero), 0);
  want("F_GETFL without O_NONBLOCK", fcntl(r2[0], F_GETFL) & O_NONBLOCK, 0);
  close(q[0]); close(q[1]); close(r2[0]); close(r2[1]);
}
int main(void) {
  trial("one thread");
  pipe(w);
  pthread_t t; pthread_create(&t, 0, waiter, 0);
  while (!started) sched_yield();
  trial("two threads");
  write(w[1], "y", 1);
  void *r; pthread_join(t, &r);
  want("the waiter's read", (long)r, 1);

  /* a thread waits in read on the same pipe when its read end turns O_NONBLOCK: main's read answers EAGAIN, then each
     gets one of the two bytes main writes (the review of b0cac56b92, F3) */
  char got[2];
  pipe(same);
  pthread_t a; pthread_create(&a, 0, sameReader, 0);
  usleep(30000);
  want("F_SETFL O_NONBLOCK under a waiting reader", fcntl(same[0], F_SETFL, fcntl(same[0], F_GETFL) | O_NONBLOCK), 0);
  errno = 0;
  long k = read(same[0], got, 1);
  want("main's read meanwhile: EAGAIN", k == -1 && errno == EAGAIN, 1);
  write(same[1], "xy", 2);
  pthread_join(a, &r);
  want("the waiting thread's byte 'x'", (long)r, 'x');
  want("main's read then", read(same[0], got, 1), 1);
  want("its byte 'y'", got[0], 'y');
  return bad;
}
