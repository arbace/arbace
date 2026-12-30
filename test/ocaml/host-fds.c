/* bin/oi host-fds (lib-unix/common/cloexec's helper, small): which of the descriptors 0 to 7 the process was started with, as fstat
   says, with errno for a closed one. A C program oi runs asks the host, so its fstat must be the host's, not crt's own table's. */
#include <errno.h>
#include <stdio.h>
#include <sys/stat.h>

int main(void) {
  struct stat st;
  for (int fd = 0; fd < 8; fd++) {
    errno = 0;
    if (fstat(fd, &st) == 0) printf("%d open\n", fd);
    else printf("%d closed %s\n", fd, errno == EBADF ? "EBADF" : "?");
  }
  return fflush(stdout);
}
