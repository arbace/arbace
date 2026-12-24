/* ci-run verdict: exit 0. renameat2's RENAME_NOREPLACE and RENAME_EXCHANGE, and the flags it has not; linkat looks at the old name first; flock
   at the operation before the descriptor. crt answered EINVAL, ENOTDIR and EBADF (crt-diff-1224's seeds 1, 190 and 119). Checks itself. */
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <sys/file.h>
#include <sys/stat.h>
#include <unistd.h>
#define CK(x) do { if (!(x)) return printf("line %d: %s (errno %d)\n", __LINE__, #x, errno), 1; } while (0)
#define NO(e, x) do { errno = 0; CK((x) == -1 && errno == (e)); } while (0)
#define A "ci-rename-flags.a"
#define B "ci-rename-flags.b"
#define D "ci-rename-flags.d"
static long size(const char *p) { struct stat s; return lstat(p, &s) ? -1 : S_ISDIR(s.st_mode) ? -2 : (long)s.st_size; }
static int make(const char *p, int n) { int f = open(p, O_WRONLY | O_CREAT | O_TRUNC, 0600); return f < 0 || write(f, "123456789", n) != n || close(f); }
int main(void) {
  unlink(A), unlink(B), rmdir(D);
  CK(!make(A, 1) && !make(B, 2) && !mkdir(D, 0700));
  NO(EEXIST, renameat2(AT_FDCWD, A, AT_FDCWD, B, RENAME_NOREPLACE));
  CK(size(A) == 1 && size(B) == 2);
  CK(renameat2(AT_FDCWD, A, AT_FDCWD, B, RENAME_EXCHANGE) == 0 && size(A) == 2 && size(B) == 1);
  CK(renameat2(AT_FDCWD, A, AT_FDCWD, D, RENAME_EXCHANGE) == 0 && size(A) == -2 && size(D) == 2);
  CK(renameat2(AT_FDCWD, D, AT_FDCWD, "ci-rename-flags.e", RENAME_NOREPLACE) == 0 && size(D) == -1);
  CK(renameat2(AT_FDCWD, "ci-rename-flags.e", AT_FDCWD, B, 0) == 0 && size(B) == 2);
  NO(ENOENT, renameat2(AT_FDCWD, D, AT_FDCWD, B, RENAME_EXCHANGE));
  NO(ENOENT, renameat2(AT_FDCWD, B, AT_FDCWD, D, RENAME_EXCHANGE));
  NO(ENOENT, renameat2(AT_FDCWD, D, AT_FDCWD, B, RENAME_NOREPLACE));
  NO(EINVAL, renameat2(AT_FDCWD, B, AT_FDCWD, D, RENAME_NOREPLACE | RENAME_EXCHANGE));
  NO(EINVAL, renameat2(AT_FDCWD, B, AT_FDCWD, D, 8));
  NO(EBADF, renameat2(AT_FDCWD, B, 99, D, RENAME_NOREPLACE));
  CK(symlink("ci-rename-flags.none", D) == 0); /* a slash after a symlink's name, whose file is not there: the name itself is no directory */
  NO(ENOTDIR, rename(D "/", "ci-rename-flags.e"));
  CK(unlink(D) == 0);
  int f = open(B, O_RDONLY);
  CK(f >= 0);
  NO(ENOENT, linkat(AT_FDCWD, D, f, "x", 0));
  NO(ENOTDIR, linkat(AT_FDCWD, B, f, "x", 0));
  NO(EINVAL, flock(99, 0));
  NO(EINVAL, flock(99, LOCK_NB));
  NO(EINVAL, flock(f, LOCK_SH | LOCK_EX));
  NO(EBADF, flock(99, LOCK_SH));
  CK(flock(f, LOCK_EX | LOCK_NB) == 0 && flock(f, LOCK_UN) == 0);
  return unlink(B) || rmdir(A);
}
