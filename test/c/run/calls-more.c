/* ci-run verdict: exit 0. Calls crt refused where Linux answers, and two answers it left half done (a64i-calls-1225): fcntl's F_SETOWN
   and F_GETOWN, F_SETPIPE_SZ and F_GETPIPE_SZ, F_GETLEASE and F_OFD_GETLK were EINVAL, ioctl's FIGETBSZ ENOTTY; rt_sigaction to SIG_IGN
   with an old action that cannot be written answered EFAULT and left the signal pending (Linux discards it first), and rt_sigprocmask
   with an old mask that cannot be written answered EFAULT and left the signals it unblocked pending (Linux delivers them at its
   return). The answers are Linux 7.3.9's on arm64 (this VM, by a native probe of the same calls, 2026-12-25); gcc's run on x86-64 to
   confirm. Then the reader's points of crt-dirfd-1225 (below). Checks itself: the lines that differ, exit 1. */
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/syscall.h>
#include <unistd.h>
#define F "ci-calls-more.tmp"
#ifndef FIGETBSZ
#define FIGETBSZ 2
#endif
static int bad;
static void is(int line, long r, long want, int we) {
  int e = errno;
  if (r != want || (r < 0 && e != we)) { printf("line %d: %ld (errno %d), not %ld (%d)\n", line, r, r < 0 ? e : 0, want, we); bad = 1; }
}
#define IS(x, w) (errno = 0, is(__LINE__, (long)(x), (w), 0))
#define ERR(x, e) (errno = 0, is(__LINE__, (long)(x), -1, (e)))
static volatile int ran;
static void h(int s) { ran = s; }

int main(void) {
  int p[2], bsz = 0;
  IS(pipe(p), 0);
  int f = open(F, O_RDWR | O_CREAT | O_TRUNC, 0600);
  IS(fcntl(p[0], F_GETPIPE_SZ), 65536), IS(fcntl(p[0], F_SETPIPE_SZ, 8192), 8192), IS(fcntl(p[1], F_GETPIPE_SZ), 8192);
  ERR(fcntl(f, F_GETPIPE_SZ), EBADF);
  IS(fcntl(p[0], F_GETOWN), 0), IS(fcntl(p[0], F_SETOWN, getpid()), 0), IS(fcntl(p[0], F_GETOWN), getpid());
  IS(fcntl(f, F_GETLEASE), F_UNLCK), IS(fcntl(p[0], F_GETLEASE), F_UNLCK);
  struct flock lk = {.l_type = F_WRLCK, .l_whence = SEEK_SET};
  IS(fcntl(f, F_OFD_GETLK, &lk), 0), IS(lk.l_type, F_UNLCK);
  lk.l_type = F_WRLCK, lk.l_pid = 1;
  ERR(fcntl(f, F_OFD_GETLK, &lk), EINVAL);
  IS(ioctl(f, FIGETBSZ, &bsz), 0), IS(bsz > 0, 1);

  /* SIGUSR1 pending and blocked, made ignored with an old action that faults: EFAULT, and discarded */
  unsigned long set = 0, usr1 = 1UL << (SIGUSR1 - 1), usr2 = 1UL << (SIGUSR2 - 1);
  sigset_t both;
  sigemptyset(&both), sigaddset(&both, SIGUSR1), sigaddset(&both, SIGUSR2), sigprocmask(SIG_BLOCK, &both, 0);
  struct sigaction sa = {0};
  sa.sa_handler = h, sigaction(SIGUSR2, &sa, 0);
  raise(SIGUSR1), raise(SIGUSR2);
  IS(syscall(SYS_rt_sigpending, &set, 8), 0), IS(set, usr1 | usr2);
  unsigned long ign[4] = {(unsigned long)SIG_IGN, 0, 0, 0};
  ERR(syscall(SYS_rt_sigaction, SIGUSR1, ign, (void *)8, 8), EFAULT);
  IS(syscall(SYS_rt_sigpending, &set, 8), 0), IS(set, usr2);
  /* SIGUSR2 unblocked with an old mask that faults: EFAULT, and delivered */
  ERR(syscall(SYS_rt_sigprocmask, SIG_UNBLOCK, &usr2, (void *)8, 8), EFAULT), IS(ran, SIGUSR2);
  IS(syscall(SYS_rt_sigpending, &set, 8), 0), IS(set, 0);

  /* crt-dirfd-1225: F_SETOWN_EX and F_GETOWN_EX (musl's F_GETOWN asks the latter first; EINVAL before), EBADF on an O_PATH descriptor;
     FIGETBSZ of a directory (ENOTTY before); F_OFD_GETLK of the program's own lock its pid (the host's before); mremap of no mapping
     with an old size of 0 EFAULT (EINVAL before); a pipe's read into a buffer that ends at a hole EFAULT, its bytes left (the
     writable part's count before) */
  struct f_owner_ex ox = {F_OWNER_PID, getpid()};
  IS(fcntl(p[1], F_SETOWN_EX, &ox), 0), ox.type = 9, ox.pid = 0;
  IS(fcntl(p[1], F_GETOWN_EX, &ox), 0), IS(ox.type, F_OWNER_PID), IS(ox.pid, getpid());
  ox.type = 5;
  ERR(fcntl(p[1], F_SETOWN_EX, &ox), EINVAL);
  int o = open(F, O_PATH), d = open(".", O_RDONLY | O_DIRECTORY), g = open(F, O_RDWR);
  ERR(fcntl(o, F_GETOWN_EX, &ox), EBADF), ERR(fcntl(o, F_GETOWN), EBADF);
  bsz = 0, IS(ioctl(d, FIGETBSZ, &bsz), 0), IS(bsz > 0, 1);
  lk = (struct flock){.l_type = F_WRLCK, .l_whence = SEEK_SET}, IS(fcntl(f, F_SETLK, &lk), 0);
  lk = (struct flock){.l_type = F_RDLCK, .l_whence = SEEK_SET}, IS(fcntl(g, F_OFD_GETLK, &lk), 0), IS(lk.l_type, F_WRLCK), IS(lk.l_pid, getpid());
  char *m = mmap(0, 8192, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0), buf[300] = {0};
  munmap(m + 4096, 4096);
  ERR(syscall(SYS_mremap, m + 4096, 0, 4096, 0), EFAULT);
  IS(write(p[1], buf, 300), 300), ERR(read(p[0], m + 4096 - 96, 300), EFAULT), IS(ioctl(p[0], FIONREAD, &bsz), 0), IS(bsz, 300);
  IS(read(p[0], buf, 300), 300);
  unlink(F);
  return bad;
}
