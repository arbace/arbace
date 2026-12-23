/* ci-run verdict: exit 0. What open, fchmod and F_SETFL are given, the file has: the set-id and sticky bits of a new file's mode, less
   the program's umask and no other; O_SYNC and O_DSYNC on the process's descriptor (/proc/self/fdinfo); O_DIRECT, which refuses a
   write of 7 bytes and takes an aligned one, from open and from F_SETFL (a file system without it refuses the flag, EINVAL);
   O_APPEND from F_SETFL, and pwrite64's bytes at the end under O_APPEND. Linux 7.3.9's answers. Before c-silent-2-1223 ci
   showed the flags in F_GETFL and dropped them, and the bits. Checks itself. */
#define _GNU_SOURCE
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <unistd.h>

#define NAME "ci-open-given.tmp"
static int bad;
static void want(const char *w, long got, long exp) {
  if (got != exp) printf("%s: %#lo, not %#lo\n", w, got, exp), bad = 1;
}
static int make(int flags, int mode) {
  unlink(NAME);
  int fd = open(NAME, O_RDWR | O_CREAT | O_EXCL | flags, mode);
  return fd;
}
static long mode(int fd) { struct stat s; return fstat(fd, &s) ? -1 : s.st_mode & 07777; }
static long size(int fd) { struct stat s; return fstat(fd, &s) ? -1 : s.st_size; }

/* the process's descriptors whose flags have exactly bits among mask */
static int having(long mask, long bits) {
  int n = 0;
  DIR *d = opendir("/proc/self/fdinfo");
  if (!d) return -1;
  for (struct dirent *e; (e = readdir(d));) {
    char p[300], l[100];
    long f;
    snprintf(p, sizeof p, "/proc/self/fdinfo/%s", e->d_name);
    FILE *i = e->d_name[0] == '.' ? 0 : fopen(p, "r");
    if (!i) continue;
    while (fgets(l, sizeof l, i))
      if (sscanf(l, "flags: %lo", &f) == 1 && (f & mask) == bits) n++;
    fclose(i);
  }
  closedir(d);
  return n;
}

static char still[8192];
static void direct(const char *how, int fd) {
  char stack[8192], *s = stack + (-(unsigned long)stack & 4095), *t = still + (-(unsigned long)still & 4095), *h = 0;
  memset(stack, 's', sizeof stack);
  memset(still, 't', sizeof still);
  printf("%s\n", how);
  errno = 0;
  want("a write of 7 bytes", write(fd, "odd one", 7), -1);
  want("its errno", errno, EINVAL);
  want("an aligned one, the stack's", write(fd, s, 4096), 4096);
  want("an aligned one, static", write(fd, t, 4096), 4096);
  if (posix_memalign((void **)&h, 4096, 4096)) exit(9);
  want("an aligned read", pread(fd, h, 4096, 4096), 4096);
  want("its byte", h[4095], 't');
  want("an aligned pwrite", pwrite(fd, h, 4096, 0), 4096);
  want("size", size(fd), 8192);
  free(h);
}

int main(void) {
  int fd;
  umask(0);
  fd = make(0, 07777), want("umask 0, 07777", mode(fd), 07777), close(fd);
  fd = make(0, 0666), want("umask 0, 0666", mode(fd), 0666), close(fd);
  umask(022);
  fd = make(0, 04755), want("04755", mode(fd), 04755);
  want("fchmod", fchmod(fd, 03711), 0), want("fchmod 03711", mode(fd), 03711), close(fd);
  umask(077);
  fd = make(0, 01666), want("umask 077, 01666", mode(fd), 01600), close(fd);
  umask(022);

  int sync = having(O_SYNC, O_SYNC), dsync = having(O_SYNC, O_DSYNC);
  int a = make(O_SYNC, 0600), b = open(NAME, O_WRONLY | O_DSYNC);
  want("the descriptors with O_SYNC", having(O_SYNC, O_SYNC), sync + 1);
  want("the descriptors with O_DSYNC alone", having(O_SYNC, O_DSYNC), dsync + 1);
  want("F_GETFL's O_SYNC", fcntl(a, F_GETFL) & O_SYNC, O_SYNC);
  want("F_GETFL's O_DSYNC", fcntl(b, F_GETFL) & O_SYNC, O_DSYNC);
  close(a), close(b);

  fd = make(O_DIRECT, 0600);
  if (fd < 0) want("open's errno for O_DIRECT", errno, EINVAL);
  else direct("open", fd), close(fd);
  fd = make(0, 0600);
  if (fcntl(fd, F_SETFL, O_DIRECT)) want("F_SETFL's errno for O_DIRECT", errno, EINVAL), want("flags", fcntl(fd, F_GETFL) & O_DIRECT, 0);
  else direct("F_SETFL", fd);
  close(fd);

  char c[9] = "";
  fd = make(0, 0600);
  write(fd, "abcd", 4);
  lseek(fd, 0, SEEK_SET);
  want("F_SETFL O_APPEND", fcntl(fd, F_SETFL, O_APPEND), 0);
  want("write", write(fd, "ef", 2), 2);
  want("pwrite64", syscall(SYS_pwrite64, fd, "gh", 2, 0L), 2);
  want("the bytes", pread(fd, c, 8, 0) == 8 && !memcmp(c, "abcdefgh", 8), 1);
  want("F_SETFL 0", fcntl(fd, F_SETFL, 0), 0);
  want("pwrite", pwrite(fd, "A", 1, 0), 1);
  want("size", size(fd), 8);
  close(fd);
  fd = open(NAME, O_WRONLY | O_APPEND);
  want("pwrite, opened to append", syscall(SYS_pwrite64, fd, "ij", 2, 0L), 2);
  want("size", size(fd), 10);
  close(fd);
  unlink(NAME);
  return bad;
}
