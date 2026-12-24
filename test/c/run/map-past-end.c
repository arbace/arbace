/* ci-run verdict: exit 0. A page of a file's mapping past the file's end is a SIGBUS with BUS_ADRERR and the byte's address, to the
   handler or the process's end; a system call's EFAULT; the program's again when the file has grown; mremap grows a file's mapping and msync
   writes it. crt ended the run by Go's own fault, refused the mremap and had no msync (crt-diff-1224's seeds 4, 112 and 139). Checks itself. */
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <setjmp.h>
#include <signal.h>
#include <spawn.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <unistd.h>
#define P 4096L
#define CK(x) do { if (!(x)) return printf("line %d: %s (errno %d)\n", __LINE__, #x, errno), 1; } while (0)
#define NO(e, x) do { errno = 0; CK((x) == -1 && errno == (e)); } while (0)
static sigjmp_buf jb;
static volatile int sig, code, cure = -1;
static char *volatile at;
static void on(int s, siginfo_t *i, void *u) {
  sig = s, code = i->si_code, at = i->si_addr;
  if (cure >= 0) ftruncate(cure, 4 * P), cure = -1;
  else siglongjmp(jb, 1);
}
static int get(volatile char *p) {
  sig = 0;
  return sigsetjmp(jb, 1) ? -1 : *p;
}
static int put(volatile char *p, int v) {
  sig = 0;
  if (sigsetjmp(jb, 1)) return -1;
  return *p = v, 0;
}
#define BUS(x, a) CK((x) == -1 && sig == SIGBUS && code == BUS_ADRERR && at == (a))
extern char **environ;
int main(int argc, char **argv) {
  struct sigaction sa = {.sa_sigaction = on, .sa_flags = SA_SIGINFO};
  int fd = open("ci-map-past-end.tmp", O_RDWR | O_CREAT | O_TRUNC, 0600), s, two;
  CK(fd >= 0);
  CK(ftruncate(fd, P + 10) == 0 && pwrite(fd, "a", 1, 0) == 1 && pwrite(fd, "b", 1, P) == 1);
  char *p = mmap(0, 4 * P, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0), *q = mmap(0, 4 * P, PROT_READ, MAP_PRIVATE, fd, 0), *z;
  CK(p != MAP_FAILED && q != MAP_FAILED);
  if (argc > 1) { /* the child: its end */
    p[2 * P] = 1;
    return 3;
  }
  sigaction(SIGBUS, &sa, 0), sigaction(SIGSEGV, &sa, 0);
  CK(get(p) == 'a' && get(p + P) == 'b' && get(p + 2 * P - 1) == 0);
  BUS(get(p + 2 * P), p + 2 * P);
  BUS(get(p + 3 * P + 5), p + 3 * P + 5);
  BUS(put(p + 2 * P + 7, 1), p + 2 * P + 7);
  BUS(get(q + 2 * P), q + 2 * P);
  CK(put(q + 2 * P, 1) == -1 && sig == SIGSEGV && code == SEGV_ACCERR); /* the protection first */
  CK(mprotect(p + 3 * P, P, PROT_NONE) == 0 && get(p + 3 * P) == -1 && sig == SIGSEGV && code == SEGV_ACCERR);
  CK(mprotect(p + 3 * P, P, PROT_READ) == 0);
  BUS(get(p + 3 * P), p + 3 * P);
  NO(EFAULT, pread(fd, p + 2 * P, 1, 0));
  NO(EFAULT, write(fd, p + 2 * P, 1));
  CK(lseek(fd, 0, SEEK_SET) == 0 && pwrite(fd, p + 2 * P - 4, 8, 0) == 4); /* what is there */
  /* the file grows: by a write, an ftruncate, in the handler that returns */
  CK(pwrite(fd, "c", 1, 2 * P + 1) == 1 && get(p + 2 * P + 1) == 'c' && get(q + 2 * P + 1) == 'c');
  BUS(get(p + 3 * P), p + 3 * P);
  cure = fd;
  CK(get(p + 3 * P) == 0 && sig == SIGBUS && cure == -1);
  CK(put(p + 3 * P, 1) == -1 && sig == SIGSEGV); /* PROT_READ, as mprotect left it */
  /* and shrinks: ftruncate, truncate, O_TRUNC, a mapping from a place on */
  z = mmap(0, 2 * P, PROT_READ | PROT_WRITE, MAP_SHARED, fd, P);
  CK(z != MAP_FAILED && ftruncate(fd, 3 * P) == 0 && get(z + P) == 0 && get(p + 2 * P) == 0);
  BUS(get(p + 3 * P), p + 3 * P);
  CK(truncate("ci-map-past-end.tmp", 2 * P) == 0);
  BUS(get(z + P), z + P);
  CK(get(z) == 'b' && (two = open("ci-map-past-end.tmp", O_RDWR | O_TRUNC)) >= 0);
  BUS(get(p), p);
  BUS(get(z), z);
  /* grown to each length: the last page it has, the first it has not */
  for (int n = 1; n <= 11; n++) {
    CK(ftruncate(fd, 0) == 0 && (z = mmap(0, 11 * P, PROT_READ, MAP_SHARED, fd, 0)) != MAP_FAILED && ftruncate(fd, n * P) == 0);
    CK(get(z) == 0 && get(z + (n - 1) * P) == 0);
    if (n < 11) BUS(get(z + n * P), z + n * P);
    CK(munmap(z, 11 * P) == 0);
  }
  CK(ftruncate(fd, P) == 0 && (z = mmap(0, 2 * P, PROT_READ | PROT_WRITE, MAP_SHARED, fd, P)) != MAP_FAILED);
  /* mremap's growth: the file's next pages, a private page's own copy kept */
  CK(ftruncate(fd, 2 * P) == 0 && pwrite(fd, "de", 2, P) == 2 && munmap(z, 2 * P) == 0);
  z = mmap(0, P, PROT_READ | PROT_WRITE, MAP_PRIVATE, fd, 0);
  CK(z != MAP_FAILED && put(z, 'Z') == 0 && (z = mremap(z, P, 3 * P, MREMAP_MAYMOVE)) != MAP_FAILED);
  CK(get(z) == 'Z' && get(z + P) == 'd' && get(z + P + 1) == 'e' && get(p) == 0);
  BUS(get(z + 2 * P), z + 2 * P);
  CK(munmap(z, 3 * P) == 0);
  z = mmap(0, P, PROT_READ, MAP_SHARED, fd, P);
  CK(z != MAP_FAILED && (z = mremap(z, P, 2 * P, MREMAP_MAYMOVE)) != MAP_FAILED && get(z) == 'd');
  BUS(get(z + P), z + P);
  CK(ftruncate(fd, 3 * P) == 0 && get(z + P) == 0 && put(z, 1) == -1 && sig == SIGSEGV);
  /* a shared anonymous object is no longer than it was made */
  z = mmap(0, P, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
  CK(z != MAP_FAILED && put(z, 5) == 0 && (z = mremap(z, P, 3 * P, MREMAP_MAYMOVE)) != MAP_FAILED && get(z) == 5);
  BUS(get(z + P), z + P);
  CK((z = mremap(z, 3 * P, 4 * P, MREMAP_MAYMOVE)) != MAP_FAILED && get(z) == 5);
  BUS(put(z + P + 3, 1), z + P + 3);
  /* msync */
  CK(put(p, 'm') == 0 && msync(p, 3 * P, MS_SYNC) == 0 && msync(p, 0, MS_SYNC) == 0 && msync(p, 1, MS_ASYNC) == 0 && msync(p, P, MS_INVALIDATE) == 0);
  NO(EINVAL, msync(p + 1, P, MS_SYNC));
  NO(EINVAL, msync(p, P, MS_SYNC | MS_ASYNC));
  NO(EINVAL, msync(p, P, 64));
  CK(munmap(q + P, P) == 0);
  NO(ENOMEM, msync(q, 3 * P, MS_ASYNC));
  /* no handler: the process's end */
  char *a[] = {argv[0], "child", 0};
  pid_t c;
  CK(posix_spawn(&c, argv[0], 0, 0, a, environ) == 0 && waitpid(c, &s, 0) == c);
  CK(WIFSIGNALED(s) ? WTERMSIG(s) == SIGBUS : WEXITSTATUS(s) == 128 + SIGBUS); /* ci's child without --signals: its status */
  return unlink("ci-map-past-end.tmp");
}
