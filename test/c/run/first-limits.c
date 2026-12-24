/* ci-run verdict: exit 0. A program has a limit of open files from the start, no descriptor is made at or past it, and a write or a read of 0
   bytes at an address no program has is EFAULT. crt began without a limit, so dup2(fd, 1 << 30) was 1 << 30, and looked at no address for 0
   bytes (crt-diff-1224's seeds 29 and 75). Checks itself. */
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <sys/random.h>
#include <sys/resource.h>
#include <sys/uio.h>
#include <unistd.h>
#define CK(x) do { if (!(x)) return printf("line %d: %s (errno %d)\n", __LINE__, #x, errno), 1; } while (0)
#define NO(e, x) do { errno = 0; CK((x) == -1 && errno == (e)); } while (0)
int main(void) {
  struct rlimit r;
  int p[2];
  struct iovec v = {(void *)-4096L, 0};
  CK(getrlimit(RLIMIT_NOFILE, &r) == 0 && r.rlim_cur <= r.rlim_max && r.rlim_max < 1 << 30 && sysconf(_SC_OPEN_MAX) == (long)r.rlim_cur);
  CK(pipe(p) == 0);
  NO(EBADF, dup2(p[0], 1 << 30));
  NO(EBADF, dup2(p[0], (int)r.rlim_cur));
  NO(EBADF, dup3(p[0], 1 << 30, O_CLOEXEC));
  NO(EINVAL, fcntl(p[0], F_DUPFD, 1 << 30));
  NO(EINVAL, fcntl(p[0], F_DUPFD_CLOEXEC, (int)r.rlim_cur));
  CK(dup2(p[0], (int)r.rlim_cur - 1) == (int)r.rlim_cur - 1);
  NO(EFAULT, write(p[1], (void *)-4096L, 0));
  NO(EFAULT, write(p[1], (void *)-4096L, 10));
  NO(EFAULT, read(p[0], (void *)-4096L, 0));
  NO(EFAULT, writev(p[1], &v, 1));
  NO(EFAULT, getrandom((void *)-1L, 0, 0));
  CK(getrandom(0, 0, 0) == 0);
  CK(write(p[1], 0, 0) == 0 && read(p[0], (void *)16, 0) == 0);
  return 0;
}
