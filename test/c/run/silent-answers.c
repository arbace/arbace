/* ci-run verdict: exit 0. Calls crt answered as if it had done what it had not (crt-silent-1224): unlinkat with a flag Linux has not removed
   the file; a count below 0 wrote all that was mapped after the buffer; pthread_sigmask with one set for both blocked nothing, and
   rt_sigaction with one struct for both installed nothing; poll for POLLRDNORM or POLLWRNORM alone never ended; seekdir went to the
   directory's start, and rewinddir showed the entries of its first read; wait4 left struct rusage as it was, forgot a child at an option
   Linux has not, and knew no process group; getpgrp was -38. gcc 15.2 passes it on x86-64 Linux 7.3.9 (2026-12-24). Checks itself. */
#define _GNU_SOURCE
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <signal.h>
#include <spawn.h>
#include <stdio.h>
#include <string.h>
#include <sys/resource.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <sys/uio.h>
#include <sys/wait.h>
#include <unistd.h>
#define F "ci-silent.tmp"
#define D "ci-silent-d.tmp"
extern char **environ;
static int bad;
#define CK(x) ((x) ? (void)0 : (void)(printf("line %d: %s (errno %d)\n", __LINE__, #x, errno), bad++))
#define NO(e, x) (errno = 0, CK((x) == -1 && errno == (e)))
static char b[64] = "0123456789";
static struct stat st;
static void on(int s) { (void)s; }
static long size(int fd) { return fstat(fd, &st) ? -1 : (long)st.st_size; }

static void flags(void) {
  int fd = open(F, O_RDWR | O_CREAT | O_TRUNC, 0600);
  CK(write(fd, b, 10) == 10);
  NO(EINVAL, unlinkat(AT_FDCWD, F, 1)), NO(EINVAL, unlinkat(AT_FDCWD, F, AT_REMOVEDIR | 0x100)), CK(!access(F, F_OK));
  /* counts: a range no program has, a length below 0, before any byte moves */
  NO(EFAULT, syscall(SYS_write, fd, b, -1L)), NO(EFAULT, syscall(SYS_read, fd, b, -1L)), NO(EFAULT, syscall(SYS_pwrite64, fd, b, -1L, 0L));
  NO(EFAULT, syscall(SYS_pread64, fd, b, -1L, 0L));
  struct iovec v[2] = {{b, 3}, {b, -1UL}};
  NO(EINVAL, writev(fd, v, 2)), NO(EINVAL, readv(fd, v, 2)), v[1].iov_base = (void *)-4096L, v[1].iov_len = 8192, NO(EFAULT, writev(fd, v, 2));
  int rd = open(F, O_RDONLY), wr = open(F, O_WRONLY);
  NO(EBADF, syscall(SYS_write, rd, b, -1L)), NO(EBADF, syscall(SYS_read, wr, b, -1L)), v[1].iov_len = -1UL, NO(EBADF, writev(rd, v, 2)), NO(EBADF, readv(wr, v, 2));
  NO(EBADF, syscall(SYS_pwrite64, rd, b, -1L, 0L)), NO(EBADF, syscall(SYS_pread64, wr, b, -1L, 0L)), close(rd), close(wr);
  int q[2], d = open(".", O_RDONLY);
  NO(EBADF, writev(rd = open(F, O_RDONLY), v, 0)), NO(EBADF, readv(wr = open(F, O_WRONLY), v, 0)), NO(EBADF, writev(rd, v, 1025)), NO(EBADF, readv(wr, (void *)8, 2));
  NO(EBADF, syscall(SYS_read, wr, b, 0L)), NO(EINVAL, syscall(SYS_pread64, wr, b, 1L, -1L)), NO(EINVAL, syscall(SYS_pwrite64, rd, b, -1L, -1L)), close(rd), close(wr);
  pipe(q), NO(ESPIPE, syscall(SYS_pread64, q[1], b, -1L, 0L)), NO(ESPIPE, syscall(SYS_pwrite64, q[0], b, -1L, 0L)), close(q[0]), close(q[1]);
  q[0] = open("/dev/zero", O_RDWR), CK(pread(q[0], b + 40, 4, 0) == 4 && pwrite(q[0], b, 4, 9) == 4), close(q[0]);
  v[0].iov_len = 0, NO(EFAULT, syscall(SYS_pread64, d, b, -1L, 0L)), NO(EISDIR, syscall(SYS_pread64, d, b, 1L, 0L)), CK(!readv(d, v, 1)), close(d);
  CK(size(fd) == 10 && lseek(fd, 0, SEEK_CUR) == 10);
  struct pollfd p = {fd, POLLRDNORM, 0}, w = {fd, POLLWRNORM | POLLPRI, 0};
  CK(poll(&p, 1, -1) == 1 && p.revents == POLLRDNORM), CK(poll(&w, 1, -1) == 1 && w.revents == POLLWRNORM);
  close(fd), CK(!unlinkat(AT_FDCWD, F, 0)), mkdir(D, 0700), CK(!unlinkat(AT_FDCWD, D, AT_REMOVEDIR));
}

static void signals(void) {
  unsigned long usr1 = 1UL << (SIGUSR1 - 1), usr2 = 1UL << (SIGUSR2 - 1), m = usr1, o = 77;
  CK(!syscall(SYS_rt_sigprocmask, SIG_BLOCK, &m, 0, 8)), m = usr2;
  CK(!syscall(SYS_rt_sigprocmask, SIG_BLOCK, &m, &m, 8)), CK(m == usr1);
  CK(!syscall(SYS_rt_sigprocmask, SIG_BLOCK, 0, &m, 8)), CK(m == (usr1 | usr2));
  NO(EINVAL, syscall(SYS_rt_sigprocmask, 9, &m, &o, 8)), CK(o == 77);
  CK(!syscall(SYS_rt_sigprocmask, SIG_UNBLOCK, &m, 0, 8));
  unsigned long a[4] = {(unsigned long)on, 0x04000000, 0, 0}, now[4] = {0}; /* struct kernel_sigaction, SA_RESTORER */
  CK(!syscall(SYS_rt_sigaction, SIGUSR1, a, a, 8)), CK(a[0] == 0), CK(!syscall(SYS_rt_sigaction, SIGUSR1, 0, now, 8)), CK(now[0] == (unsigned long)on);
}

static int names(DIR *d) {
  int n = 0;
  while (readdir(d)) n++;
  return n;
}
static void directory(void) {
  char n[300], f[64];
  struct dirent *e;
  long at;
  mkdir(D, 0700);
  for (int i = 0; i < 5; i++) sprintf(f, D "/%d", i), close(open(f, O_CREAT | O_WRONLY, 0600));
  DIR *d = opendir(D);
  for (int i = 0; i < 3; i++) readdir(d);
  at = telldir(d), strcpy(n, readdir(d)->d_name), CK(names(d) == 3);
  seekdir(d, at), e = readdir(d), CK(e && !strcmp(e->d_name, n)), CK(names(d) == 3);
  unlink(D "/0"), unlink(D "/1"), rewinddir(d), CK(names(d) == 5);
  close(open(D "/6", O_CREAT | O_WRONLY, 0600)), rewinddir(d), CK(names(d) == 6), closedir(d);
  int fd = open(D, O_RDONLY | O_DIRECTORY);
  NO(EINVAL, lseek(fd, -1, SEEK_SET)), NO(EINVAL, lseek(fd, 0, 9)), CK(syscall(SYS_getdents64, fd, n, 60) > 0), CK(lseek(fd, 0, SEEK_CUR) > 0), close(fd);
  for (int i = 0; i < 7; i++) sprintf(f, D "/%d", i), unlink(f);
  rmdir(D);
}

static int start(char *what) {
  char *a[] = {"sh", "-c", what, 0};
  int p;
  return posix_spawnp(&p, "sh", 0, 0, a, environ) ? -1 : p;
}
static void waits(void) {
  struct rusage u;
  int s, p = start("exit 3");
  NO(EINVAL, waitpid(p, &s, 0x10)), NO(ECHILD, waitpid(p, &s, __WCLONE));
  memset(&u, 0x55, sizeof u);
  CK(wait4(p, &s, __WALL, &u) == p && WEXITSTATUS(s) == 3), CK(u.ru_nswap == 0 && u.ru_utime.tv_sec < 60 && u.ru_maxrss > 0 && u.ru_maxrss < 1 << 24);
  CK(getpgrp() > 0 && getpgid(0) == getpgrp());
  p = start("exit 4"), CK(getpgid(p) == getpgrp()), CK(waitpid(0, &s, __WNOTHREAD) == p && WEXITSTATUS(s) == 4);
  p = start("exit 5"), CK(waitpid(-getpgrp(), &s, 0) == p && WEXITSTATUS(s) == 5), NO(ECHILD, waitpid(0, &s, WNOHANG));
}

int main(void) {
  flags(), signals(), directory(), waits();
  return bad != 0;
}
