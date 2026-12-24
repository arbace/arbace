/* ci-run verdict: exit 0. pwrite, pwritev and pwritev2 write at their place in an O_APPEND file too, or at its end as asked; pread's and
   preadv's; a closed descriptor, a pipe, a place below 0; O_TMPFILE. crt had no pwritev2, which musl's pwrite is, and so EOPNOTSUPP for
   a closed descriptor and an O_APPEND file (crt-diff-1224's seeds 3 and 193). Checks itself. */
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/uio.h>
#include <unistd.h>
#ifndef RWF_NOAPPEND
#define RWF_NOAPPEND 0x20
#endif
#define CK(x) do { if (!(x)) return printf("line %d: %s (errno %d)\n", __LINE__, #x, errno), 1; } while (0)
#define NO(e, x) do { errno = 0; CK((x) == -1 && errno == (e)); } while (0)
static char b[64], c[64];
static int is(int fd, const char *s) {
  memset(b, 0, sizeof b);
  return pread(fd, b, sizeof b, 0) == (long)strlen(s) && !strcmp(b, s);
}
int main(void) {
  struct iovec v[2] = {{"12", 2}, {"345", 3}}, r[2] = {{b, 3}, {c, 9}};
  struct stat st;
  int fd = open("ci-placed-io.tmp", O_RDWR | O_CREAT | O_TRUNC | O_APPEND, 0600), p[2], ro = open("ci-placed-io.tmp", O_RDONLY);
  CK(fd >= 0 && ro >= 0 && !unlink("ci-placed-io.tmp") && !pipe(p));
  CK(write(fd, "abcdefgh", 8) == 8);
  CK(pwrite(fd, "XY", 2, 1) == 2 && is(fd, "aXYdefgh"));
  CK(pwritev2(fd, v, 2, 2, RWF_NOAPPEND) == 5 && is(fd, "aX12345h"));
  CK(pwritev2(fd, v, 1, 0, 0) == 2 && is(fd, "aX12345h12")); /* without the flag Linux appends, whatever the place */
  CK(lseek(fd, 0, SEEK_CUR) == 8);
  CK(pwritev2(fd, v, 1, -1, 0) == 2 && lseek(fd, 0, SEEK_CUR) == 12 && is(fd, "aX12345h1212"));
  memset(b, 0, sizeof b), memset(c, 0, sizeof c);
  CK(preadv(fd, r, 2, 5) == 7 && !strcmp(b, "45h") && !strcmp(c, "1212"));
  CK(lseek(fd, 1, SEEK_SET) == 1 && preadv2(fd, r, 1, -1, 0) == 3 && !memcmp(b, "X12", 3) && lseek(fd, 0, SEEK_CUR) == 4);
  CK(preadv(fd, r, 2, 100) == 0 && pwrite(fd, 0, 0, 0) == 0 && pwritev(fd, v, 0, 0) == 0);
  NO(EBADF, pwrite(99, "x", 1, 0));
  NO(EBADF, pwrite(ro, "x", 1, 0));
  NO(EBADF, pwrite(ro, "x", 0, 0));
  NO(EBADF, preadv(-1, r, 1, 0));
  NO(EINVAL, pwrite(99, "x", 1, -1));
  NO(EINVAL, pwrite(fd, "x", 1, -5));
  NO(EINVAL, preadv(fd, r, 1, -1));
  NO(EINVAL, pwritev(fd, v, -1, 0));
  NO(ESPIPE, pwrite(p[1], "x", 1, 0));
  NO(ESPIPE, preadv(p[1], r, 1, 0));
  NO(EFAULT, pwrite(fd, (void *)8, 4, 0));
  NO(EOPNOTSUPP, preadv2(fd, r, 1, 0, 1 << 20));
  /* a pipe takes no notice of these flags; no bytes are asked for before a flag is looked at */
  struct iovec w = {"xyz", 3}, e = {"", 0}, g = {b, 3};
  CK(pwritev2(p[1], &w, 1, -1, RWF_NOAPPEND) == 3 && preadv2(p[0], &g, 1, -1, RWF_HIPRI) == 3 && !memcmp(b, "xyz", 3));
  CK(pwritev2(p[1], &w, 1, -1, RWF_APPEND | RWF_DSYNC) == 3 && pwritev2(p[1], &e, 1, -1, 1 << 20) == 0);
  NO(EINVAL, pwritev2(p[1], &w, 1, -1, RWF_APPEND | RWF_NOAPPEND));
  NO(EOPNOTSUPP, pwritev2(p[1], &w, 1, -1, 1 << 20));
  NO(EBADF, pwritev2(p[0], &w, 1, -1, RWF_NOAPPEND));
  NO(ESPIPE, pwritev2(p[1], &w, 1, 0, RWF_NOAPPEND));
  /* a file without a name */
  fd = open(".", O_TMPFILE | O_RDWR, 0600);
  if (fd == -1 && errno == EOPNOTSUPP) return 0; /* the file system's word */
  CK(fd >= 0 && !fstat(fd, &st) && S_ISREG(st.st_mode) && st.st_nlink == 0 && (st.st_mode & 0777) == 0600);
  CK(write(fd, "tmp", 3) == 3 && is(fd, "tmp"));
  NO(EINVAL, open(".", O_TMPFILE & ~O_DIRECTORY | O_RDWR, 0600));
  NO(ENOENT, open("ci-no-such-directory", O_TMPFILE | O_RDWR, 0600));
  return 0;
}
