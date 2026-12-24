/* ci-run verdict: exit 0. Options crt read past, each answered as if it were not there (crt-silent-2-1224): unknown flags of the *at calls, dup3,
   pipe2 and getrandom; mmap without a kind, MAP_FIXED_NOREPLACE, MAP_32BIT, MAP_SHARED_VALIDATE and a size no program can have (Go's end); a
   file's read-only mapping made writable (a store then ended the run by Go's own fault); munmap past the address space; fsync of a pipe;
   SS_AUTODISARM; sigaction's unknown flags; futex's operands; the coarse clocks' resolution; sync, sysinfo and the program's own processor
   clock's number. The answers are gcc 15.2's with musl 1.2.6 on x86-64 Linux 7.3.9 (2026-12-24). Checks itself. */
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>
#define F "ci-options.tmp"
#define L "ci-options-l.tmp"
static int bad;
#define CK(x) ((x) ? (void)0 : (void)(printf("line %d: %s (errno %d)\n", __LINE__, #x, errno), bad++))
#define NO(e, x) (errno = 0, CK((long)(x) == -1 && errno == (e)))
#define S syscall
static struct stat st;
static char b[4096] = "0123456789";

static void flags(void) {
  int fd = open(F, O_RDWR | O_CREAT | O_TRUNC, 0600), p[2] = {-7, -7};
  CK(write(fd, b, 4096) == 4096), symlink("ci-nowhere.tmp", L);
  NO(EINVAL, fstatat(AT_FDCWD, F, &st, 1)), CK(!fstatat(AT_FDCWD, F, &st, AT_NO_AUTOMOUNT));
  NO(EINVAL, S(SYS_faccessat2, AT_FDCWD, F, 0, 1)), NO(EINVAL, S(SYS_faccessat2, AT_FDCWD, F, 8, 0));
  NO(ENOENT, S(SYS_faccessat2, AT_FDCWD, L, 0, 0)), CK(!S(SYS_faccessat2, AT_FDCWD, L, R_OK | W_OK, AT_SYMLINK_NOFOLLOW));
  CK(!S(SYS_newfstatat, fd, 0L, &st, AT_EMPTY_PATH) && st.st_size == 4096), NO(EINVAL, S(SYS_newfstatat, fd, 0L, &st, 1)), NO(EFAULT, S(SYS_newfstatat, fd, 0L, &st, 0));
  CK(!S(SYS_faccessat2, fd, "", R_OK, AT_EMPTY_PATH)), NO(ENOENT, S(SYS_faccessat2, fd, "", R_OK, 0)), CK(!S(SYS_faccessat2, AT_FDCWD, F, R_OK, AT_EACCESS));
  NO(EINVAL, S(SYS_dup3, fd, 50, 1)), NO(EINVAL, S(SYS_dup3, 99, 99, 0)), NO(EBADF, fcntl(50, F_GETFD)), CK(dup3(fd, 50, O_CLOEXEC) == 50), close(50);
  NO(EINVAL, S(SYS_pipe2, p, 1)), CK(p[0] == -7);
  NO(EINVAL, S(SYS_getrandom, b, 4, 8)), NO(EINVAL, S(SYS_getrandom, b, 4, 6)), CK(S(SYS_getrandom, b, 4, 1) == 4);
  NO(EINVAL, open(".", O_TMPFILE | O_RDONLY));
  /* a pipe, whose packets are kept apart under O_DIRECT */
  CK(!pipe2(p, O_DIRECT)), CK(fcntl(p[1], F_GETFL) == (O_WRONLY | O_DIRECT)), CK(fcntl(p[0], F_GETFL) == O_RDONLY), CK(write(p[1], "ab", 2) == 2 && write(p[1], "c", 1) == 1 && read(p[0], b, 9) == 2);
  CK(!S(SYS_faccessat2, p[0], "", R_OK, AT_EMPTY_PATH)), NO(EACCES, S(SYS_faccessat2, p[0], "", X_OK, AT_EMPTY_PATH)), CK(!S(SYS_faccessat2, 0, "", R_OK, AT_EMPTY_PATH));
  NO(EBADF, S(SYS_read, p[1], b, 0)), NO(EBADF, S(SYS_write, p[0], b, 0)), NO(ESPIPE, S(SYS_pwrite64, p[0], b, 1, 0L));
  NO(EINVAL, fsync(p[0])), NO(EINVAL, fdatasync(p[1])), CK(!futimens(p[0], 0));
  NO(EINVAL, S(SYS_pread64, fd, b, 1, -1L)), NO(EINVAL, S(SYS_pwrite64, 99, b, 1, -1L)), CK(!fsync(fd));
  close(p[0]), close(p[1]), close(fd), unlink(L);
}

static void maps(void) {
  int fd = open(F, O_RDWR), ro = open(F, O_RDONLY);
  char *p, *q;
  NO(EINVAL, mmap(0, 4096, 3, MAP_ANONYMOUS, -1, 0)), NO(EINVAL, mmap(0, 4096, 3, MAP_ANONYMOUS | MAP_SHARED_VALIDATE, -1, 0));
  NO(EINVAL, S(SYS_mmap, 0, 4096, 3, MAP_ANONYMOUS | MAP_PRIVATE, -1, 5)), NO(EBADF, mmap(0, 0, 3, MAP_PRIVATE, -1, 0));
  p = mmap(0, 8192, 3, MAP_ANONYMOUS | MAP_PRIVATE, -1, 0), strcpy(p, "kept");
  NO(EEXIST, mmap(p, 4096, 3, MAP_ANONYMOUS | MAP_PRIVATE | MAP_FIXED_NOREPLACE, -1, 0)), CK(!strcmp(p, "kept"));
  munmap(p + 4096, 4096), CK(mmap(p + 4096, 4096, 3, MAP_ANONYMOUS | MAP_PRIVATE | MAP_FIXED_NOREPLACE, -1, 0) == p + 4096);
  q = mmap(0, 65536, 3, MAP_ANONYMOUS | MAP_PRIVATE | MAP_32BIT, -1, 0), CK((uintptr_t)q < 1UL << 31), q[65535] = 1;
  p = mmap(0, 65536, 3, MAP_ANONYMOUS | MAP_PRIVATE | MAP_32BIT, -1, 0), CK((uintptr_t)p < 1UL << 31 && p != q && !p[65535]), munmap(p, 65536), munmap(q, 65536);
  NO(EOPNOTSUPP, mmap(0, 4096, 1, MAP_SHARED_VALIDATE | 0x200000, fd, 0)), CK(mmap(0, 4096, 1, MAP_SHARED_VALIDATE, fd, 0) != MAP_FAILED);
  NO(ENOMEM, mmap(0, 1UL << 47, 3, MAP_ANONYMOUS | MAP_PRIVATE, -1, 0)), NO(ENOMEM, mmap(0, -4096UL, 3, MAP_ANONYMOUS | MAP_PRIVATE, -1, 0));
  CK(!malloc(1UL << 46)), p = mmap(0, 1UL << 40, 3, MAP_ANONYMOUS | MAP_PRIVATE | MAP_NORESERVE, -1, 0), CK(p != MAP_FAILED), p[1UL << 39] = 7, CK(!munmap(p, 1UL << 40));
  /* grown past what there is: refused, the bytes kept; a mapping that is mostly holes grown, no page of the holes made */
  p = malloc(1 << 20), strcpy(p, "kept"), errno = 0, CK(!realloc(p, 1UL << 46) && errno == ENOMEM && !strcmp(p, "kept")), free(p);
  p = mmap(0, 4096, 3, MAP_ANONYMOUS | MAP_PRIVATE, -1, 0), *p = 'k', NO(ENOMEM, mremap(p, 4096, 1UL << 46, MREMAP_MAYMOVE)), CK(*p == 'k'), munmap(p, 4096);
  p = mmap(0, 1UL << 40, 3, MAP_ANONYMOUS | MAP_PRIVATE | MAP_NORESERVE, -1, 0), p[5] = 7, p[(1UL << 40) - 1] = 8, p = mremap(p, 1UL << 40, 1UL << 41, MREMAP_MAYMOVE);
  CK(p != MAP_FAILED && p[5] == 7 && p[(1UL << 40) - 1] == 8 && !p[1UL << 40]), p[(1UL << 41) - 1] = 9, CK(!munmap(p, 1UL << 41));
  p = malloc(1 << 20), memset(p, 'm', 1 << 20), p = realloc(p, 3UL << 29), CK(p && p[0] == 'm' && p[(1 << 20) - 1] == 'm'), p[(3UL << 29) - 1] = 1, free(p);
  /* a file's mapping, read-only, then made writable: what lies before one that is refused is changed */
  p = mmap(0, 12288, PROT_READ, MAP_ANONYMOUS | MAP_PRIVATE, -1, 0), CK(mmap(p + 4096, 4096, PROT_READ, MAP_SHARED | MAP_FIXED, ro, 0) == p + 4096);
  NO(EACCES, mprotect(p, 12288, 3)), *p = 1, munmap(p, 4096), NO(ENOMEM, mprotect(p, 12288, 3)), munmap(p, 12288);
  p = mmap(0, 4096, PROT_READ, MAP_SHARED, ro, 0), CK(p != MAP_FAILED), NO(EACCES, mprotect(p, 4096, 3)), munmap(p, 4096);
  p = mmap(0, 4096, PROT_READ, MAP_PRIVATE, ro, 0), CK(!mprotect(p, 4096, 3)), p[1] = 'P', CK(p[1] == 'P' && pread(fd, b, 2, 0) == 2 && b[1] == '1'), munmap(p, 4096);
  p = mmap(0, 4096, PROT_READ, MAP_SHARED, fd, 0), CK(!mprotect(p, 4096, 3)), p[1] = 'S', CK(pread(ro, b, 2, 0) == 2 && b[1] == 'S'), munmap(p, 4096);
  NO(EINVAL, S(SYS_munmap, 0, -4096L)), NO(EINVAL, S(SYS_munmap, 1UL << 47, 4096)), NO(EINVAL, S(SYS_munmap, 0x7000, 1UL << 47));
  close(fd), close(ro), unlink(F);
}

static char alt[16384], *in;
static stack_t seen;
static void on(int s) { in = (char *)&s, sigaltstack(0, &seen); }
static void signals(void) {
  stack_t a = {.ss_sp = alt, .ss_size = sizeof alt, .ss_flags = 1U << 31}, o;
  CK(!sigaltstack(&a, 0)), CK(!sigaltstack(0, &o)), CK(o.ss_flags == (int)(1U << 31));
  struct sigaction h = {.sa_handler = on, .sa_flags = SA_ONSTACK};
  sigaction(SIGUSR1, &h, 0);
  for (int i = 0; i < 2; i++) {
    seen.ss_flags = 9, in = 0, raise(SIGUSR1), CK(in >= alt && in < alt + sizeof alt), CK(seen.ss_flags == SS_DISABLE && !seen.ss_size);
    CK(!sigaltstack(0, &o)), CK(o.ss_flags == (int)(1U << 31) && o.ss_sp == alt && o.ss_size == sizeof alt);
  }
  unsigned long k[4] = {(unsigned long)on, 0x04000000 | 0x400 | 0x100, 0, -1UL}, r[4];
  CK(!S(SYS_rt_sigaction, SIGUSR2, k, 0, 8)), CK(!S(SYS_rt_sigaction, SIGUSR2, 0, r, 8)), CK(r[1] == 0x04000000);
  CK(r[3] == ~(1UL << (SIGKILL - 1) | 1UL << (SIGSTOP - 1)));
}

static int word;
static void *waits(void *a) { return S(SYS_futex, &word, 0, 0, 0, 0, 0), a; }
static void futexes(void) {
  /* a count of 0 or below wakes one, but a requeue's */
  pthread_t t[4];
  for (int i = 0; i < 4; i++) CK(!pthread_create(t + i, 0, waits, 0));
  usleep(200000), CK(S(SYS_futex, &word, 3, 0, 0, &bad, 0) == 0), CK(S(SYS_futex, &word, 1, 0, 0, 0, 0) == 1), CK(S(SYS_futex, &word, 10, -3, 0, 0, 1) == 1);
  CK(S(SYS_futex, &bad, 5, 0, 0, &word, 0) == 1), CK(S(SYS_futex, &word, 5, 0, 0, &in, 0x01001000) == 1), CK(!S(SYS_futex, &word, 1, 9, 0, 0, 0));
  for (int i = 0; i < 4; i++) pthread_join(t[i], 0);
  int f[3] = {1, 0, 0};
  NO(EINVAL, S(SYS_futex, f, 10, 1, 0, 0, 0)), NO(EINVAL, S(SYS_futex, (char *)f + 1, 1, 1, 0, 0, 0)), NO(EINVAL, S(SYS_futex, f, 3, -1, 1, f + 1, 0));
  NO(ENOSYS, S(SYS_futex, f, 1 | 256, 1, 0, 0, 0)), NO(EFAULT, S(SYS_futex, 0, 1, 1, 0, 0, 0)), CK(!S(SYS_futex, f, 1, 1, 0, 0, 0));
  NO(ENOSYS, S(SYS_futex, f, 5, 1, 1, f + 1, 0x0f005000)), CK(f[1] == 5), CK(!S(SYS_futex, f, 5, 1, 1, f + 1, 0x00006000) && f[1] == 6);
}

static void clocks(void) {
  struct timespec t = {9, 9};
  clockid_t c;
  double la[3] = {-1, -1, -1};
  CK(!clock_getres(CLOCK_MONOTONIC_COARSE, &t) && t.tv_sec == 0 && t.tv_nsec >= 1000000), CK(!clock_getres(CLOCK_MONOTONIC, &t) && t.tv_nsec == 1);
  CK(!clock_getcpuclockid(0, &c) && !clock_gettime(c, &t)), CK(!clock_getcpuclockid(getpid(), &c) && !clock_gettime(c, &t) && t.tv_sec < 600);
  CK(!S(SYS_gettimeofday, 0L, 0L)), CK(!S(SYS_sync));
  CK(sysconf(_SC_PHYS_PAGES) > 1000 && sysconf(_SC_PHYS_PAGES) < 1L << 32), CK(getloadavg(la, 3) == 3 && la[0] >= 0 && la[2] < 1e5);
}

int main(void) {
  flags(), maps(), signals(), futexes(), clocks();
  return bad != 0;
}
