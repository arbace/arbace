/* ci-run verdict: exit 141. A pipe with no reader: select(2) answers its write end writable, not exceptional, a full pipe's too
   (POLLERR alone, in Linux's POLLOUT_SET: the review of e85f48d4bc's q12); a write raises SIGPIPE and answers -1 EPIPE:
   ignored, EPIPE alone; with a handler, the handler once, then EPIPE (writev too); with the default action the program ends by
   SIGPIPE, status 141 (gcc 15.2 on Linux 7.3.9: main's sel.c). crt never raised SIGPIPE (the review of e85f48d4bc). Checks
   itself: a write that returns after the default action fails it. */
#define _GNU_SOURCE
#include <stdio.h>
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <string.h>
#include <unistd.h>
#include <sys/select.h>
#include <sys/uio.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static volatile int calls;
static void on_pipe(int sig) { (void)sig; calls++; }
int main(void) {
  int p[2];
  fd_set w, x;
  struct timeval t = {0, 0};
  signal(SIGPIPE, SIG_IGN);
  pipe2(p, O_CLOEXEC);
  close(p[0]);
  FD_ZERO(&w);
  FD_ZERO(&x);
  FD_SET(p[1], &w);
  FD_SET(p[1], &x);
  want("select, a write end with no reader", select(p[1] + 1, 0, &w, &x, &t), 1);
  want("writable", FD_ISSET(p[1], &w) != 0, 1);
  want("exceptional", FD_ISSET(p[1], &x) != 0, 0);
  errno = 0;
  long r = write(p[1], "a", 1);
  want("SIGPIPE ignored: its write -1 EPIPE", r == -1 && errno == EPIPE, 1);
  int f[2];
  pipe2(f, O_NONBLOCK);
  static char page[4096];
  while (write(f[1], page, sizeof page) > 0) {}
  while (write(f[1], page, 1) > 0) {}
  close(f[0]);
  FD_ZERO(&w);
  FD_ZERO(&x);
  FD_SET(f[1], &w);
  FD_SET(f[1], &x);
  want("select, a full pipe's write end with no reader (POLLERR alone)", select(f[1] + 1, 0, &w, &x, &t), 1);
  want("writable", FD_ISSET(f[1], &w) != 0, 1);
  close(f[1]);

  struct sigaction sa;
  memset(&sa, 0, sizeof sa);
  sa.sa_handler = on_pipe;
  sigaction(SIGPIPE, &sa, NULL);
  errno = 0;
  r = write(p[1], "a", 1);
  want("a handler: its write -1 EPIPE", r == -1 && errno == EPIPE, 1);
  want("the handler once", calls, 1);
  struct iovec v = {"b", 1};
  errno = 0;
  r = writev(p[1], &v, 1);
  want("writev -1 EPIPE", r == -1 && errno == EPIPE, 1);
  want("the handler again", calls, 2);
  if (bad) return 1;

  signal(SIGPIPE, SIG_DFL);
  printf("the default action: the next write ends the program by SIGPIPE\n");
  fflush(stdout);
  r = write(p[1], "c", 1);
  printf("BAD the write returned %ld\n", r);
  return 1;
}
