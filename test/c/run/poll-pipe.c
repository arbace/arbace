/* ci-run verdict: exit 0. poll(2), ppoll(2), select(2) and pselect(2) on pipes as Linux answers them: a timeout that passes
   answers 0 and takes at least its time (poll(NULL, 0, ms) too), POLLIN once a byte is there, POLLHUP when the writer is gone
   (POLLIN with it while bytes remain), POLLERR on a write end with no reader, no POLLOUT on a full pipe until a page is read,
   ppoll's NULL timeout and its timespec's EINVAL, ppoll's and pselect's mask installed for the wait (a pending signal it
   unblocks: its handler run, -1 EINTR, the mask given back), select's sets (an O_PATH descriptor ready, as Linux's
   DEFAULT_POLLMASK), and a thread's wait with no timeout while the main thread runs and writes, and main's while a thread
   sleeps 300 ms before it writes (its processor time small: the wait no spin). crt answered every descriptor ready at once and
   never read the timeout (the review of b0cac56b92: with O_NONBLOCK kept, a loop of poll and read turned until its bytes came).
   Checks itself (gcc's run on x86-64 to confirm). */
#define _GNU_SOURCE
#include <stdio.h>
#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <pthread.h>
#include <signal.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/resource.h>
#include <sys/select.h>
#include <sys/syscall.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static long long ms(void) {
  struct timespec t;
  clock_gettime(CLOCK_MONOTONIC, &t);
  return t.tv_sec * 1000LL + t.tv_nsec / 1000000;
}
static int one(int fd, short ev, int timeout, short *rev) {
  struct pollfd f = {fd, ev, 0};
  int r = poll(&f, 1, timeout);
  *rev = f.revents;
  return r;
}
static volatile int calls;
static void on_usr1(int sig) { (void)sig; calls++; }
static int t[2];
static void *poller(void *x) {
  (void)x;
  short rev;
  int r = one(t[0], POLLIN, -1, &rev);
  return (void *)(long)(r * 100 + rev);
}
static int s[2];
static void *sleeper(void *x) {
  (void)x;
  usleep(300000);
  write(s[1], "s", 1);
  return NULL;
}
int main(void) {
  int p[2];
  short rev;
  long long t0;
  char b[8];

  t0 = ms();
  want("poll of nothing, 50 ms", poll(NULL, 0, 50), 0);
  want("it slept its time", ms() - t0 >= 50, 1);

  pipe(p);
  t0 = ms();
  want("an empty pipe, 50 ms", one(p[0], POLLIN, 50, &rev), 0);
  want("its revents", rev, 0);
  want("the timeout's time taken", ms() - t0 >= 50, 1);
  want("an empty pipe, no wait", one(p[0], POLLIN, 0, &rev), 0);
  write(p[1], "x", 1);
  want("a byte written: POLLIN", one(p[0], POLLIN, -1, &rev), 1);
  want("its revents", rev, POLLIN);
  want("the write end: POLLOUT", one(p[1], POLLOUT, 0, &rev), 1);
  want("its revents", rev, POLLOUT);
  close(p[1]);
  want("the writer gone, a byte left", one(p[0], POLLIN, 0, &rev), 1);
  want("its revents POLLIN|POLLHUP", rev, POLLIN | POLLHUP);
  read(p[0], b, 1);
  want("the writer gone, empty", one(p[0], POLLIN, 0, &rev), 1);
  want("its revents POLLHUP", rev, POLLHUP);
  close(p[0]);

  pipe(p);
  close(p[0]);
  want("no reader: the write end", one(p[1], POLLOUT, 0, &rev), 1);
  want("its revents POLLOUT|POLLERR", rev, POLLOUT | POLLERR);
  close(p[1]);

  pipe2(p, O_NONBLOCK);
  static char big[4096];
  long tot = 0, r;
  while ((r = write(p[1], big, sizeof big)) > 0) tot += r;
  want("a full pipe", tot, 65536);
  want("a full pipe: no POLLOUT", one(p[1], POLLOUT, 0, &rev), 0);
  want("its revents", rev, 0);
  t0 = ms();
  want("a full pipe, 50 ms", one(p[1], POLLOUT, 50, &rev), 0);
  want("the timeout's time taken", ms() - t0 >= 50, 1);
  read(p[0], big, sizeof big);
  want("a page read: POLLOUT", one(p[1], POLLOUT, 0, &rev), 1);
  close(p[0]);
  close(p[1]);

  pipe(p);
  struct pollfd f = {p[0], POLLIN, 0};
  struct timespec ts = {0, 1000000000};
  errno = 0;
  want("ppoll's tv_nsec of 1e9: EINVAL", syscall(SYS_ppoll, &f, 1, &ts, NULL, 8) == -1 && errno == EINVAL, 1);
  ts.tv_nsec = 50000000;
  t0 = ms();
  want("ppoll, 50 ms", ppoll(&f, 1, &ts, NULL), 0);
  want("the timeout's time taken", ms() - t0 >= 50, 1);
  write(p[1], "y", 1);
  want("ppoll with no timeout, a byte there", ppoll(&f, 1, NULL, NULL), 1);
  want("its revents", f.revents, POLLIN);

  struct sigaction sa;
  memset(&sa, 0, sizeof sa);
  sa.sa_handler = on_usr1;
  sigaction(SIGUSR1, &sa, NULL);
  sigset_t blk, none, now;
  sigemptyset(&blk);
  sigaddset(&blk, SIGUSR1);
  sigemptyset(&none);
  sigprocmask(SIG_BLOCK, &blk, NULL);
  raise(SIGUSR1);
  want("SIGUSR1 blocked: pending, its handler not run", calls, 0);
  read(p[0], b, 1);
  ts.tv_sec = 5;
  ts.tv_nsec = 0;
  errno = 0;
  want("ppoll with a mask that unblocks it: EINTR", ppoll(&f, 1, &ts, &none) == -1 && errno == EINTR, 1);
  want("its handler run once", calls, 1);
  sigprocmask(SIG_BLOCK, NULL, &now);
  want("the mask given back", sigismember(&now, SIGUSR1), 1);
  raise(SIGUSR1);
  fd_set rd;
  FD_ZERO(&rd);
  FD_SET(p[0], &rd);
  errno = 0;
  want("pselect with that mask: EINTR", pselect(p[0] + 1, &rd, NULL, NULL, &ts, &none) == -1 && errno == EINTR, 1);
  want("its handler run again", calls, 2);
  sigprocmask(SIG_BLOCK, NULL, &now);
  want("the mask given back", sigismember(&now, SIGUSR1), 1);
  sigprocmask(SIG_UNBLOCK, &blk, NULL);

  int q[2];
  pipe(q);
  write(q[1], "z", 1);
  fd_set wr;
  FD_ZERO(&rd);
  FD_ZERO(&wr);
  FD_SET(p[0], &rd);
  FD_SET(q[0], &rd);
  FD_SET(p[1], &wr);
  struct timeval tv = {0, 0};
  int n = (q[1] > p[1] ? q[1] : p[1]) + 1;
  want("select: one readable, one writable", select(n, &rd, &wr, NULL, &tv), 2);
  want("the empty pipe not readable", FD_ISSET(p[0], &rd), 0);
  want("the pipe holding a byte readable", FD_ISSET(q[0], &rd) != 0, 1);
  want("the write end writable", FD_ISSET(p[1], &wr) != 0, 1);
  FD_ZERO(&rd);
  FD_SET(p[0], &rd);
  tv.tv_usec = 50000;
  t0 = ms();
  want("select on an empty pipe, 50 ms", select(p[0] + 1, &rd, NULL, NULL, &tv), 0);
  want("the timeout's time taken", ms() - t0 >= 50, 1);
  want("its set emptied", FD_ISSET(p[0], &rd), 0);
  close(q[1]);
  FD_ZERO(&rd);
  FD_SET(q[0], &rd);
  read(q[0], b, 1);
  tv.tv_usec = 0;
  want("select: the writer gone, readable", select(q[0] + 1, &rd, NULL, NULL, &tv), 1);
  int op = open(".", O_PATH);
  fd_set ex;
  FD_ZERO(&rd);
  FD_ZERO(&wr);
  FD_ZERO(&ex);
  FD_SET(op, &rd);
  FD_SET(op, &wr);
  FD_SET(op, &ex);
  want("select on an O_PATH descriptor in all three sets", select(op + 1, &rd, &wr, &ex, &tv), 3);
  want("its bits set: read, write, exceptional", (FD_ISSET(op, &rd) != 0) * 100 + (FD_ISSET(op, &wr) != 0) * 10
      + (FD_ISSET(op, &ex) != 0), 111);
  close(op);

  pipe(t);
  pipe(s);
  pthread_t th;
  void *res;
  pthread_create(&th, NULL, poller, NULL);
  usleep(30000);
  write(t[1], "w", 1);
  pthread_join(th, &res);
  want("a thread's poll with no timeout, a byte written by main", (long)res, 100 + POLLIN);

  pthread_create(&th, NULL, sleeper, NULL);
  struct rusage u0, u1;
  getrusage(RUSAGE_SELF, &u0);
  t0 = ms();
  want("main's poll while a thread sleeps 300 ms, then writes", one(s[0], POLLIN, -1, &rev), 1);
  want("the sleep's time taken", ms() - t0 >= 250, 1);
  getrusage(RUSAGE_SELF, &u1);
  long cpu = (u1.ru_utime.tv_sec - u0.ru_utime.tv_sec + u1.ru_stime.tv_sec - u0.ru_stime.tv_sec) * 1000
      + (u1.ru_utime.tv_usec - u0.ru_utime.tv_usec + u1.ru_stime.tv_usec - u0.ru_stime.tv_usec) / 1000;
  want("the wait's processor time under 150 ms (no spin)", cpu < 150, 1);
  pthread_join(th, NULL);
  return bad;
}
