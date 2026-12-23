/* ci-run verdict: exit 0. ioctl FIONREAD is the bytes a pipe holds and the bytes a file has left after its offset (negative
   past its end); TIOCGWINSZ of what is no terminal is ENOTTY, and any ioctl of a closed descriptor EBADF. crt answered ENOTTY
   to every one. Checks itself. */
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <unistd.h>
static int bad;
static void want(const char *what, int got, int exp) {
  if (got != exp) { printf("BAD %s: %d, want %d\n", what, got, exp); bad = 1; } else printf("%s: %d\n", what, got);
}
static int left(int fd) { int n = -99; errno = 0; return ioctl(fd, FIONREAD, &n) ? -1000 - errno : n; }
int main(void) {
  int p[2];
  char b[8], name[] = "ioctl-fionread-XXXXXX";
  pipe(p);
  want("an empty pipe", left(p[0]), 0);
  write(p[1], "hello", 5);
  want("five bytes", left(p[0]), 5);
  want("seen from its other end", left(p[1]), 5);
  read(p[0], b, 2);
  want("three left", left(p[0]), 3);
  struct winsize w;
  errno = 0;
  want("a pipe is no terminal", ioctl(p[0], TIOCGWINSZ, &w) == -1 && errno == ENOTTY, 1);
  int f = mkstemp(name);
  unlink(name);
  write(f, "0123456789", 10);
  want("a file at its end", left(f), 0);
  lseek(f, 4, SEEK_SET);
  want("a file at 4", left(f), 6);
  lseek(f, 12, SEEK_SET);
  want("a file past its end", left(f), -2);
  errno = 0;
  want("a file is no terminal", ioctl(f, TIOCGWINSZ, &w) == -1 && errno == ENOTTY, 1);
  int d = open("/", O_RDONLY);
  want("a directory", left(d), -1000 - ENOTTY);
  close(d);
  want("a closed descriptor", left(d), -1000 - EBADF);
  errno = 0;
  want("its size", ioctl(d, TIOCGWINSZ, &w) == -1 && errno == EBADF, 1);
  return bad;
}
