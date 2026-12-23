/* ci-run verdict: exit 0. read(2) at end of file into a buffer that is not mapped: Linux finds nothing to copy and answers 0
   before it touches the buffer (pipe_read with no writer, read_null; readv too: main's sel.c), with a second thread alive too;
   crt answered EFAULT on seeing the buffer (the c-left-rows round 5 review's rvclr4-eof-unmapped.c, gcc 15.2: 0, errno 0). And
   a pipe holding bytes: EFAULT, the bytes left in the pipe (Linux's pipe_read does not consume a chunk it cannot copy), poll(2)
   readable, a dup of the descriptor reading them. Checks itself (gcc's run on x86-64 to confirm). */
#include <stdio.h>
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <unistd.h>
#include <poll.h>
#include <sys/mman.h>
#include <sys/uio.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static int w[2]; static volatile int started;
static void *waiter(void *x) { (void)x; char c; started = 1; return (void *)(long)read(w[0], &c, 1); }
int main(void) {
  char *p = mmap(0, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  munmap(p, 4096);
  int fd[2]; pipe(fd); close(fd[1]);
  errno = 0;
  want("read of a pipe at its end into an unmapped buffer", read(fd[0], p, 4), 0);
  want("its errno", errno, 0);
  struct iovec v = {p, 4};
  errno = 0;
  want("readv of a pipe at its end into an unmapped buffer", readv(fd[0], &v, 1), 0);
  want("its errno", errno, 0);
  int n = open("/dev/null", O_RDONLY);
  errno = 0;
  want("read of /dev/null into an unmapped buffer", read(n, p, 4), 0);
  want("its errno", errno, 0);
  int d[2]; pipe(d); write(d[1], "abcd", 4);
  errno = 0;
  want("read of a pipe holding bytes into an unmapped buffer", read(d[0], p, 4), -1);
  want("its errno EFAULT", errno, EFAULT);
  struct pollfd pf = {d[0], POLLIN, 0};
  want("poll: readable", poll(&pf, 1, 0) == 1 && (pf.revents & POLLIN) != 0, 1);
  int d2 = dup(d[0]);
  char got[8] = {0};
  want("a dup's read: the bytes left", read(d2, got, 8), 4);
  want("they are the pipe's", got[0] == 'a' && got[3] == 'd', 1);
  pipe(w);
  pthread_t t; pthread_create(&t, 0, waiter, 0);
  while (!started) sched_yield();
  int f2[2]; pipe(f2); close(f2[1]);
  errno = 0;
  want("with a second thread: read of a pipe at its end into an unmapped buffer", read(f2[0], p, 4), 0);
  want("its errno", errno, 0);
  write(w[1], "y", 1);
  void *r; pthread_join(t, &r);
  return bad;
}
