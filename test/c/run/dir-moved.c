/* ci-run verdict: exit 0. A directory is a descriptor's and the process's own by itself, not by the name it was opened by: renamed, with
   another in its place, openat, fstatat, faccessat, mkdirat, unlinkat, renameat, linkat, symlinkat, readlinkat, fchmodat and utimensat
   beneath a descriptor of it, O_RDONLY's and O_PATH's, reach the directory opened; so do fchdir, a relative name after chdir or fchdir,
   a child's directory, getdents' "." and ".." and its entries' inodes, and getcwd tells the new name, ENOENT once the directory is
   removed. The calls of an open file itself (futimens, fchmod, AT_EMPTY_PATH) keep to that file, whatever has its name now. crt kept
   names: each of these was ENOENT, or the other directory's (crt-dirfd-1225; the entries' inodes crt-sigchld-1225). Prints the steps
   that fail; its status is their number. */
#define _GNU_SOURCE
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <spawn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/vfs.h>
#include <sys/wait.h>
#include <unistd.h>
extern char **environ;
static int bad;
static void ck(int n, int ok) { if (!ok) printf("step %d: errno %d\n", n, errno), fflush(stdout), bad++; errno = 0; }
static void put(const char *p, const char *t) { int f = open(p, O_CREAT | O_WRONLY | O_TRUNC, 0640); if (write(f, t, strlen(t)) < 0) ck(0, 0); close(f); }
static int is(int d, const char *p, const char *t) { char b[32]; int f = openat(d, p, O_RDONLY), n = f < 0 ? -1 : read(f, b, 31); if (f >= 0) close(f); return n == (int)strlen(t) && !memcmp(b, t, n); }
static int same(struct stat *a, struct stat *b) { return a->st_ino == b->st_ino && a->st_dev == b->st_dev; }
int main(void) {
  char d[] = "dir-moved.XXXXXX", top[4096], b[4096];
  struct stat a, c;
  if (!mkdtemp(d) || chdir(d) || !getcwd(top, sizeof top)) return 99;
  mkdir("k", 0700), put("k/in", "right"), put("k/old", "o"), symlink("right", "k/l"), put("f", "mine"), symlink("target", "s");
  stat("k", &a);
  for (int i = 0; i < 2; i++) {
    int n = 20 * i, k = open(i ? "k3" : "k", i ? O_PATH | O_DIRECTORY : O_RDONLY | O_DIRECTORY);
    ck(n + 1, k >= 0);
    ck(n + 2, !rename(i ? "k3" : "k", i ? "k2" : "k3") && !mkdir(i ? "k3" : "k", 0700));
    put(i ? "k3/in" : "k/in", "wrong one");
    ck(n + 3, is(k, "in", "right"));
    ck(n + 4, !fstatat(k, "in", &c, 0) && c.st_size == 5);
    if (!i) { /* getdents' entry of the directory opened, not of the one that took its name (crt-sigchld-1225) */
      struct stat w;
      DIR *E = fdopendir(dup(k));
      int ok = 0;
      stat("k3/in", &w);
      for (struct dirent *e; E && (e = readdir(E));) ok += !strcmp(e->d_name, "in") && e->d_ino == w.st_ino;
      ck(19, ok == 1), E && closedir(E);
    }
    ck(n + 5, !faccessat(k, "old", R_OK, 0));
    ck(n + 6, !mkdirat(k, "sub", 0700) && !access(i ? "k2/sub" : "k3/sub", F_OK));
    ck(n + 7, !unlinkat(k, "sub", AT_REMOVEDIR));
    ck(n + 8, !renameat(k, "old", k, "o2") && !renameat(k, "o2", k, "old"));
    ck(n + 9, !linkat(k, "in", k, "in2", 0) && is(k, "in2", "right") && !unlinkat(k, "in2", 0));
    ck(n + 10, !symlinkat("t", k, "l2") && readlinkat(k, "l2", b, 9) == 1 && !unlinkat(k, "l2", 0));
    ck(n + 11, readlinkat(k, "l", b, 9) == 5);
    ck(n + 12, !fchmodat(k, "in", 0600, 0) && !fstatat(k, "in", &c, 0) && (c.st_mode & 0777) == 0600);
    struct timespec t[2] = {{7, 0}, {8, 0}};
    ck(n + 13, !utimensat(k, "in", t, 0) && !fstatat(k, "in", &c, 0) && c.st_mtime == 8);
    int g = openat(k, "new", O_CREAT | O_EXCL | O_RDWR, 0600);
    ck(n + 14, g >= 0 && !close(g) && !access(i ? "k2/new" : "k3/new", F_OK) && !unlinkat(k, "new", 0));
    ck(n + 15, !fstatat(k, "", &c, AT_EMPTY_PATH) && same(&a, &c) && !fstatat(k, ".", &c, 0) && same(&a, &c));
    g = openat(k, "../f", O_RDONLY);
    ck(n + 16, g >= 0 && !close(g));
    ck(n + 17, !fchdir(k) && is(AT_FDCWD, "in", "right") && getcwd(b, sizeof b) && !strcmp(strrchr(b, '/'), i ? "/k2" : "/k3"));
    ck(n + 18, !chdir(".."));
    close(k);
    if (!i) unlink("k/in"), rmdir("k");
  }
  unlink("k3/in"), rmdir("k3");
  /* the working directory moved while the process is in it */
  ck(41, !chdir("k2") && !rename("../k2", "../k4") && !mkdir("../k2", 0700));
  ck(42, is(AT_FDCWD, "in", "right") && getcwd(b, sizeof b) && !strcmp(strrchr(b, '/'), "/k4"));
  char *av[] = {"sh", "-c", "read x < in; test \"$x\" = right", 0};
  pid_t p;
  int st = -1;
  put("in", "right\n");
  ck(43, !posix_spawn(&p, "/bin/sh", 0, 0, av, environ) && waitpid(p, &st, 0) == p && !st);
  DIR *D = opendir(".");
  ck(44, D != 0);
  rename("../k4", "../k5");
  stat("..", &c);
  int dots = 0;
  for (struct dirent *e; D && (e = readdir(D));) dots += !strcmp(e->d_name, ".") && e->d_ino == a.st_ino, dots += !strcmp(e->d_name, "..") && e->d_ino == c.st_ino;
  ck(45, dots == 2), D && closedir(D);
  unlink("in"), unlink("old"), unlink("l");
  ck(46, !rmdir("../k5") && !getcwd(b, sizeof b) && errno == ENOENT);
  ck(47, open("x", O_CREAT | O_WRONLY, 0600) == -1 && errno == ENOENT);
  ck(48, !stat(".", &c) && same(&a, &c));
  ck(49, !chdir(top) && !rmdir("k2"));
  ck(50, chdir("f") == -1 && errno == ENOTDIR && chdir("none") == -1 && errno == ENOENT);
  /* an open file's own calls */
  int f = open("f", O_RDWR), o = open("f", O_PATH), l = open("s", O_PATH | O_NOFOLLOW);
  fstat(f, &a);
  rename("f", "g"), put("f", "other"), rename("s", "s2"), symlink("no", "s");
  struct timespec t[2] = {{5, 0}, {6, 0}}, u[2] = {{3, 0}, {4, 0}};
  ck(51, !futimens(f, t) && !stat("g", &c) && c.st_mtime == 6 && !stat("f", &c) && c.st_mtime != 6);
  ck(52, !utimensat(o, "", u, AT_EMPTY_PATH) && !stat("g", &c) && c.st_mtime == 4 && !stat("f", &c) && c.st_mtime != 4);
  ck(53, !utimensat(l, "", u, AT_EMPTY_PATH) && !lstat("s2", &c) && c.st_mtime == 4 && !lstat("s", &c) && c.st_mtime != 4);
  ck(54, !fchmod(f, 0604) && !stat("g", &c) && (c.st_mode & 0777) == 0604 && !stat("f", &c) && (c.st_mode & 0777) != 0604);
  ck(55, !fchownat(o, "", -1, -1, AT_EMPTY_PATH) && !fchownat(l, "", -1, -1, AT_EMPTY_PATH));
  ck(56, !fstatat(f, "", &c, AT_EMPTY_PATH) && same(&a, &c) && !faccessat(o, "", R_OK, AT_EMPTY_PATH));
  struct statfs v;
  ck(57, !fstatfs(o, &v) && v.f_type);
  unlink("f"), unlink("g"), unlink("s"), unlink("s2");
  ck(58, !fstat(o, &c) && same(&a, &c) && !c.st_nlink);
  ck(59, !chdir("..") && !rmdir(d));
  return bad;
}
