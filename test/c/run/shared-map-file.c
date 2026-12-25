/* ci-run verdict: exit 0. What a program stores through a MAP_SHARED mapping of a file is the file's, whatever becomes of its descriptors: after
   msync, after munmap, at the process's end with neither (an exit, SIGKILL), through two mappings of one file, after close(2) of the only
   descriptor, under RLIMIT_NOFILE 3 and 1024, through 2,000 mappings at once, which no limit of descriptors counts and dup's numbers do not
   show. x86i, a64i and rv64i lost all of it (emu-shared-map-1224, test/asm/x86i/linux-shared-map.s); crt has the host's mapping. Checks itself. */
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <spawn.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/resource.h>
#include <sys/wait.h>
#include <unistd.h>
#define P 4096L
#define N 2000
#define NAME "ci-shared-map.tmp"
#define CK(x) do { if (!(x)) return printf("line %d: %s (errno %d)\n", __LINE__, #x, errno), 1; } while (0)
static char *map(int fd) { return mmap(0, P, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0); }
static int at(long off) {
  char c;
  int fd = open(NAME, O_RDONLY), r = pread(fd, &c, 1, off) == 1 ? c : -1;
  close(fd);
  return r;
}
static int soft(rlim_t n) {
  struct rlimit l;
  return getrlimit(RLIMIT_NOFILE, &l) || (l.rlim_cur = n, setrlimit(RLIMIT_NOFILE, &l));
}
static int child(char *how) {
  char *av[] = {"child", how, 0}, *ev[] = {0};
  pid_t p;
  int s;
  return posix_spawn(&p, "/proc/self/exe", 0, 0, av, ev) || waitpid(p, &s, 0) != p ? -1 : s;
}
int main(int ac, char **av) {
  static char *m[N];
  char *a, *b;
  int fd = open(NAME, ac > 1 ? O_RDWR : O_RDWR | O_CREAT | O_TRUNC, 0600), n = 0, s;
  CK(fd >= 0);
  if (ac > 1) {
    CK((a = map(fd)) != MAP_FAILED && !close(fd));
    a[*av[1] == 'k'] = *av[1];
    if (*av[1] == 'k') kill(getpid(), SIGKILL);
    _exit(0);
  }
  CK(!ftruncate(fd, P) && (a = map(fd)) != MAP_FAILED);
  a[2] = 'm';
  CK(!msync(a, P, MS_SYNC) && at(2) == 'm');
  a[3] = 'u';
  CK(!munmap(a, P) && at(3) == 'u');
  CK((s = child("e")) == 0 && at(0) == 'e');
  s = child("k"); /* ci's child without --signals: its status */
  CK((WIFSIGNALED(s) ? WTERMSIG(s) == SIGKILL : WEXITSTATUS(s) == 128 + SIGKILL) && at(1) == 'k');
  CK((a = map(fd)) != MAP_FAILED && (b = map(fd)) != MAP_FAILED && a != b);
  a[4] = 'a', b[5] = 'b';
  CK(a[5] == 'b' && b[4] == 'a' && !munmap(a, P) && !munmap(b, P) && at(4) == 'a' && at(5) == 'b');
  CK((a = map(fd)) != MAP_FAILED && !close(fd));
  a[6] = 'c';
  CK(!munmap(a, P) && at(6) == 'c' && (fd = open(NAME, O_RDWR)) == 3);
  CK(!soft(3) && (a = map(fd)) != MAP_FAILED && dup(fd) == -1 && errno == EMFILE);
  a[7] = 'l';
  CK(!munmap(a, P) && !soft(1024) && at(7) == 'l');
  for (int i = 0; i < N; i++)
    if ((m[i] = map(fd)) != MAP_FAILED) n++, m[i][16 + i] = i | 1;
  CK(n == N && (s = dup(fd)) == 4 && !close(s));
  for (int i = 0; i < N; i++) CK(!munmap(m[i], P));
  for (int i = 0; i < N; i++) CK(at(16 + i) == (char)(i | 1));
  return unlink(NAME);
}
