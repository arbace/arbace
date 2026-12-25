/* ci-run verdict: exit 0. Calls crt answered otherwise than Linux, with no refusal (crt-calls-1225): getdents64 into a buffer that faults
   took every entry and faulted, so the next read was the directory's end (Linux gives the entries before the fault, EFAULT when it is the
   first, and keeps the others), held no count from 2^31 on to filldir64's int (EINVAL) and read the upper half of the count; "." and ".."
   had the inodes 1 and 2; mremap of a place with no mapping answered that place for the same size or a shrink (Linux 7.3: EFAULT); rt_sigpending
   with a size below 8 was EINVAL (Linux writes that many bytes); ppoll and getrlimit read the upper halves of their unsigned ints; and after an
   F_SETFL that left O_NONBLOCK as it was, a write waiting on a full pipe was one ITIMER_REAL's SIGALRM never ended (Linux: EINTR). The answers
   are Linux 7.3.9's on arm64 (this VM, by native probes of the same calls through the arm64 table, 2026-12-25); gcc's run on x86-64 to
   confirm. Checks itself: the lines that differ, exit 1. */
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/resource.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <sys/time.h>
#include <unistd.h>
#define D "ci-calls-d.tmp"
static int bad;
static void is(int line, long r, long want, int we) {
  int e = errno;
  if (r != want || (r < 0 && e != we)) { printf("line %d: %ld (errno %d), not %ld (%d)\n", line, r, r < 0 ? e : 0, want, we); bad = 1; }
}
#define IS(x, w) (errno = 0, is(__LINE__, (long)(x), (w), 0))
#define ERR(x, e) (errno = 0, is(__LINE__, (long)(x), -1, (e)))
static long dents(int d, void *b, unsigned long n) { return syscall(SYS_getdents64, d, b, n); }

static void dirs(char *m) {
  static char buf[8192];
  struct stat sd, sp;
  mkdir(D, 0755), close(open(D "/a", O_CREAT | O_WRONLY, 0600));
  int d = open(D, O_RDONLY | O_DIRECTORY);
  ERR(dents(d, (void *)16, 4096), EFAULT); /* nothing taken */
  ERR(dents(d, buf, 1), EINVAL);
  IS(dents(d, m + 4096 - 30, 4096), 24); /* the first entry, the second faults */
  IS(dents(d, buf, 4096), 48);
  IS(dents(d, buf, 4096), 0);
  IS(lseek(d, 0, SEEK_SET), 0);
  ERR(dents(d, buf, 0x80000000UL), EINVAL);
  IS(dents(d, buf, 0x100001000UL), 72); /* count an unsigned int: 4096 */
  IS(dents(d, buf, 0x80000000UL), 0); /* at the end nothing to hold */
  IS(stat(D, &sd), 0), IS(stat(".", &sp), 0);
  unsigned long ino[2] = {0, 0};
  for (int off = 0; off < 72; off += *(unsigned short *)(buf + off + 16)) {
    if (!strcmp(buf + off + 19, ".")) ino[0] = *(unsigned long *)(buf + off);
    if (!strcmp(buf + off + 19, "..")) ino[1] = *(unsigned long *)(buf + off);
  }
  IS(ino[0] == sd.st_ino, 1), IS(ino[1] == sp.st_ino, 1);
  close(d), unlink(D "/a"), rmdir(D);
}

static void maps(char *m) {
  ERR(syscall(SYS_mremap, m + 4096, 4096, 4096, MREMAP_MAYMOVE, 0), EFAULT);
  ERR(syscall(SYS_mremap, m + 4096, 8192, 4096, 0, 0), EFAULT);
  char *p = mmap(0, 8192, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  munmap(p + 4096, 4096), *p = 'k';
  IS(syscall(SYS_mremap, p, 8192, 8192, 0, 0), (long)p); /* a mapping at the place: its tail is not looked at */
  IS(syscall(SYS_mremap, p, 8192, 4096, 0, 0), (long)p), IS(*p, 'k');
  ERR(syscall(SYS_mremap, p, 8192, 12288, MREMAP_MAYMOVE, 0), EFAULT);
  munmap(p, 4096);
}

static volatile int ran;
static void h(int s) { (void)s; ran++; }
static void sigs(void) {
  unsigned long set[2] = {0xffff, 0}, usr1 = 1UL << (SIGUSR1 - 1);
  sigprocmask(SIG_BLOCK, &(sigset_t){{usr1}}, 0), raise(SIGUSR1);
  IS(syscall(SYS_rt_sigpending, set, 4), 0), IS(set[0], usr1); /* its four low bytes */
  set[0] = 0xffff00000000UL;
  IS(syscall(SYS_rt_sigpending, set, 4), 0), IS(set[0], 0xffff00000000UL | usr1);
  IS(syscall(SYS_rt_sigpending, 0, 0), 0);
  ERR(syscall(SYS_rt_sigpending, set, 9), EINVAL);
  signal(SIGUSR1, SIG_IGN), sigprocmask(SIG_UNBLOCK, &(sigset_t){{usr1}}, 0);
  struct pollfd pf = {0, POLLIN, 0};
  IS(syscall(SYS_ppoll, &pf, 1UL << 32, &(struct timespec){0, 0}, 0, 8), 0);
  struct rlimit a, b;
  IS(getrlimit(RLIMIT_NOFILE, &a), 0), IS(syscall(SYS_getrlimit, (1UL << 32) | RLIMIT_NOFILE, &b), 0), IS(a.rlim_cur == b.rlim_cur, 1);
  /* a blocking write on a full pipe after F_SETFL of the flags it had: SIGALRM's handler without SA_RESTART ends it */
  static char z[65536];
  int p[2];
  IS(pipe(p), 0), IS(fcntl(p[1], F_SETFL, fcntl(p[1], F_GETFL)), 0), IS(write(p[1], z, sizeof z), 65536);
  struct sigaction sa = {0};
  sa.sa_handler = h, sigaction(SIGALRM, &sa, 0);
  setitimer(ITIMER_REAL, &(struct itimerval){{0, 0}, {0, 100000}}, 0);
  ERR(write(p[1], z, 5000), EINTR), IS(ran, 1);
  IS(ioctl(p[1], FIONBIO, &(int){0}), 0), ran = 0;
  setitimer(ITIMER_REAL, &(struct itimerval){{0, 0}, {0, 100000}}, 0);
  ERR(write(p[1], z, 5000), EINTR), IS(ran, 1);
  close(p[0]), close(p[1]);
}

int main(void) {
  setvbuf(stdout, 0, _IONBF, 0); /* the lines before a wait that never ends (crt before crt-calls-1225) */
  char *m = mmap(0, 8192, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  munmap(m + 4096, 4096);
  dirs(m), maps(m), sigs();
  return bad;
}
