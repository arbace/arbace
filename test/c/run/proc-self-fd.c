/* ci-run verdict: exit 0. /proc/self/fd is the program's own descriptors: a number there opens, tells and lists the file the program has at that
   number (its own content after a rename, a removal, an O_PATH descriptor's too), by /dev/fd, /proc/PID/fd and names relative to the directory
   as well; a number not open is ENOENT. crt handed the name to the host, whose process has other files at those numbers: another file's bytes
   (crt-dirfd-1225). A file made by O_TMPFILE is given a name by it. Prints the steps that fail; its status is their number. */
#define _GNU_SOURCE
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
static int bad;
static void ck(int n, int ok) { if (!ok) printf("step %d: errno %d\n", n, errno), fflush(stdout), bad++; errno = 0; }
static void put(const char *p, const char *t) { int f = open(p, O_CREAT | O_WRONLY | O_TRUNC, 0640); if (write(f, t, strlen(t)) < 0) ck(0, 0); close(f); }
static int is(int d, const char *p, const char *t) { char b[32]; int f = openat(d, p, O_RDONLY), n = f < 0 ? -1 : read(f, b, 31); if (f >= 0) close(f); return n == (int)strlen(t) && !memcmp(b, t, n); }
static char *nm(const char *f, int n) { static char b[4][64]; static int i; i = (i + 1) & 3; snprintf(b[i], 64, f, n); return b[i]; }
#define P(n) nm("/proc/self/fd/%d", n)
int main(void) {
  char d[] = "proc-self-fd.XXXXXX", b[4096];
  struct stat a, c;
  if (!mkdtemp(d) || chdir(d)) return 99;
  put("f", "right"), put("g", "0123456789"), mkdir("k", 0700), put("k/in", "within");
  int o = open("f", O_PATH), r = open("f", O_RDONLY), g = open("g", O_RDWR), k = open("k", O_PATH);
  fstat(r, &a);
  ck(1, is(-1, P(o), "right") && is(-1, P(r), "right") && is(-1, P(g), "0123456789"));
  rename("f", "f2"), put("f", "the wrong one");
  ck(2, is(-1, P(o), "right"));
  ck(3, is(-1, P(r), "right"));
  ck(4, !stat(P(o), &c) && c.st_ino == a.st_ino && c.st_size == 5);
  int n = readlink(P(o), b, sizeof b - 1);
  ck(5, n > 3 && !memcmp(b + n - 3, "/f2", 3));
  ck(6, !lstat(P(o), &c) && S_ISLNK(c.st_mode));
  ck(7, is(-1, nm("/dev/fd/%d", o), "right") && is(-1, nm("/proc/thread-self/fd/%d", o), "right"));
  snprintf(b, sizeof b, "/proc/%d/fd/%d", (int)getpid(), o);
  ck(8, is(-1, b, "right"));
  ck(9, is(-1, nm("/proc/self/fd/%d/in", k), "within") && is(-1, nm("//proc/./self/../self/fd//%d//in", k), "within"));
  int m = open("/proc/self/fd", O_RDONLY | O_DIRECTORY);
  ck(10, m >= 0 && is(m, nm("%d", o), "right"));
  ck(11, !chdir("/proc/self") && is(AT_FDCWD, nm("fd/%d", r), "right") && !chdir("fd") && is(AT_FDCWD, nm("%d", g), "0123456789") && !fchdir(k) && !chdir(".."));
  unsigned seen = 0, more = 0;
  DIR *D = opendir("/proc/self/fd");
  for (struct dirent *e; D && (e = readdir(D));) if (*e->d_name != '.') { int i = atoi(e->d_name); if (i < 32) seen |= 1u << i; else more++; }
  ck(12, D && !more && seen == (15u | 1u << r | 1u << g | 1u << k | 1u << m | 1u << dirfd(D)));
  D && closedir(D);
  ck(13, open(P(77), O_RDONLY) == -1 && errno == ENOENT && stat(P(77), &c) == -1 && errno == ENOENT);
  ck(14, open("/proc/self/fd/x", O_RDONLY) == -1 && errno == ENOENT && open("/proc/self/fd/03", O_RDONLY) == -1 && errno == ENOENT);
  ck(15, open(P(r), O_RDONLY | O_NOFOLLOW) == -1 && errno == ELOOP);
  lseek(g, 4, SEEK_SET);
  int w = open(P(g), O_WRONLY | O_APPEND);
  ck(16, w >= 0 && write(w, "ab", 2) == 2 && lseek(g, 0, SEEK_CUR) == 4 && !fstat(g, &c) && c.st_size == 12);
  ck(17, !truncate(P(g), 3) && !fstat(g, &c) && c.st_size == 3);
  ck(18, !chmod(P(o), 0600) && !fstat(r, &c) && (c.st_mode & 0777) == 0600);
  unlink("f2");
  ck(19, is(-1, P(o), "right") && !stat(P(o), &c) && c.st_ino == a.st_ino && !c.st_nlink);
  int pp[2], q;
  ck(20, !pipe(pp) && (q = open(P(pp[1]), O_WRONLY)) >= 0 && write(q, "via", 3) == 3 && read(pp[0], b, 9) == 3);
  int t = open(".", O_TMPFILE | O_RDWR, 0600);
  if (t >= 0) {
    ck(21, write(t, "named", 5) == 5 && !linkat(AT_FDCWD, P(t), AT_FDCWD, "t", AT_SYMLINK_FOLLOW) && is(AT_FDCWD, "t", "named"));
    unlink("t");
  }
  snprintf(b, sizeof b, "/proc/self/fdinfo/%d", g);
  FILE *F = fopen(b, "r");
  long pos = -1;
  ck(22, F && fscanf(F, "pos: %ld", &pos) == 1 && pos == 4);
  int s = open("/dev/stdout", O_WRONLY | O_APPEND); /* no O_TRUNC: it may be a file */
  ck(23, s >= 0);
  unlink("k/in"), rmdir("k"), unlink("f"), unlink("g");
  ck(24, !chdir("..") && !rmdir(d));
  return bad;
}
