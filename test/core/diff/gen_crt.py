#!/usr/bin/env python3
"""Random C programs that use the system (doc/core/SPEC.md §50.1): a seed is 10 to 40 calls over a small state (descriptors, files and
directories, pipes, mappings, signals, children, threads), right ones and wrong ones, each call's result, errno's name and bytes printed.

  gen_crt.py --out FILE.c [--family F] LO-HI | S...     one C file, a program a seed, chosen by argv[1]
  gen_crt.py --families
  gen_crt.py --check N                                  the seeds 1 to N of each family are programs of their own (below)

What a program may do, by construction (it runs as root beside gcc's): every path is relative, of the names below, with no "..", so nothing
leaves the directory it starts in, which must hold the file .crt-diff (else status 99, nothing done); no chmod, chown, mknod or mount; no kill
but of itself (raise, kill(getpid())); no close, dup2 or fcntl of 0 to 2; every size at most 1 MiB or past what a file can have, so nothing fills
the disk; no call that waits without knowing what ends it (blocks() asks poll first). Never printed: an address, a time, an id, an inode's
number. Ours, no code of another's.
"""
import random
import sys

FAMILIES = ["files", "paths", "fds", "pipes", "maps", "signals", "procs", "threads", "mix", "ranges"]
ROUND = FAMILIES[:9]  # a seed's families without a name, and mix's: ranges came later, by its name alone, so that their programs are what they were
APART = ["absent"]  # calls crt has not (epoll, eventfd, socketpair): apart, since what follows an ENOSYS says little

PRELUDE = r'''/* made by test/core/diff/gen_crt.py */
#define _GNU_SOURCE
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <pthread.h>
#include <semaphore.h>
#include <setjmp.h>
#include <signal.h>
#include <spawn.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/epoll.h>
#include <sys/eventfd.h>
#include <sys/file.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <sys/time.h>
#include <sys/uio.h>
#include <sys/wait.h>
#include <unistd.h>
#ifndef RWF_NOAPPEND
#define RWF_NOAPPEND 0x20
#endif
extern char **environ;
static char B[1 << 21], W[8192], longname[301], *self;
static int f[8], seedno, stepno;
static char *m[4];
static size_t ml[4];
static struct stat st;
static volatile sig_atomic_t hits, last, onalt, value;
static volatile int feed = -1;
static char alt[32768];
static sigjmp_buf jb;

static const char *en(int e) {
  static char t[16];
  switch (e) {
#define E(x) case x: return #x;
  E(EPERM) E(ENOENT) E(ESRCH) E(EINTR) E(EIO) E(ENXIO) E(E2BIG) E(ENOEXEC) E(EBADF) E(ECHILD) E(EAGAIN) E(ENOMEM) E(EACCES) E(EFAULT) E(EBUSY)
  E(EEXIST) E(EXDEV) E(ENODEV) E(ENOTDIR) E(EISDIR) E(EINVAL) E(ENFILE) E(EMFILE) E(ENOTTY) E(ETXTBSY) E(EFBIG) E(ENOSPC) E(ESPIPE) E(EROFS)
  E(EMLINK) E(EPIPE) E(EDOM) E(ERANGE) E(EDEADLK) E(ENAMETOOLONG) E(ENOSYS) E(ENOTEMPTY) E(ELOOP) E(EOPNOTSUPP) E(EOVERFLOW) E(ENOTSOCK) E(ETIMEDOUT)
  E(ENOPKG) E(ENODATA) E(ENOTCONN) E(EDESTADDRREQ)
  }
  snprintf(t, sizeof t, "errno%d", e);
  return t;
}
static void out(const char *a, ...) {
  char t[600];
  int e = errno, n = snprintf(t, sizeof t, "%d.%d ", seedno, stepno);
  va_list v;
  va_start(v, a), n += vsnprintf(t + n, sizeof t - n - 1, a, v), va_end(v);
  if (n > (int)sizeof t - 2) n = sizeof t - 2;
  t[n++] = '\n', write(1, t, n), errno = e;
}
static long rep(const char *w, long r) {
  if (r == -1) out("%s = -1 %s", w, en(errno));
  else out("%s = %ld", w, r);
  return r;
}
#define T(x) rep(#x, (long)(x))
/* a call that gives its error (posix_spawn, pthread_*) */
#define X(x) do { int e_ = (x); out("%s = %s", #x, e_ ? en(e_) : "0"); } while (0)
static unsigned sum(const void *p, long n) {
  unsigned h = 2166136261u;
  for (long i = 0; i < n; i++) h = (h ^ ((const unsigned char *)p)[i]) * 16777619u;
  return h;
}
static void bytes(const void *p, long n) {
  char t[33];
  int i = 0;
  if (n <= 0) return;
  for (; i < n && i < 16; i++) snprintf(t + 2 * i, 3, "%02x", ((const unsigned char *)p)[i]);
  out("  %ld bytes %s %08x", n, t, sum(p, n));
}
/* whether the call would wait: a pipe or a socket not open with O_NONBLOCK and not ready */
static int blocks(int fd, int ev) {
  struct stat s;
  struct pollfd p = {fd, ev, 0};
  int e = errno, fl = fcntl(fd, F_GETFL), r;
  r = fl != -1 && !(fl & O_NONBLOCK) && !fstat(fd, &s) && (S_ISFIFO(s.st_mode) || S_ISSOCK(s.st_mode)) && poll(&p, 1, 0) == 0;
  if (r && seedno) out("  would wait"); /* a child (seedno 0, its status says it) prints nothing: its line raced its parent's report of the spawn */
  return errno = e, r;
}
static void rd(const char *w, int fd, size_t n) { if (!blocks(fd, POLLIN)) bytes(B, rep(w, read(fd, B, n))); }
static void prd(const char *w, int fd, size_t n, off_t o) { bytes(B, rep(w, pread(fd, B, n, o))); }
static void wr(const char *w, int fd, const void *p, size_t n) { if (!blocks(fd, POLLOUT)) rep(w, write(fd, p, n)); }
static void rv(const char *w, int fd, int a, int b, int c, int n) {
  struct iovec v[3] = {{B, a}, {B + 5000, b}, {B + 10000, c}};
  if (blocks(fd, POLLIN)) return;
  memset(B, '.', 15000);
  if (rep(w, readv(fd, v, n)) > 0) out("  %08x", sum(B, 15000));
}
static void wv(const char *w, int fd, int a, int b, int c, int n) {
  struct iovec v[3] = {{W, a}, {W + 100, b}, {W + 200, c}};
  if (!blocks(fd, POLLOUT)) rep(w, writev(fd, v, n));
}
static void prv(const char *w, int fd, int a, int b, int n, off_t o, int fl) {
  struct iovec v[2] = {{B, a}, {B + 5000, b}};
  if (o == -1 && blocks(fd, POLLIN)) return;
  memset(B, '.', 10000);
  if (rep(w, preadv2(fd, v, n, o, fl)) > 0) out("  %08x", sum(B, 10000));
}
static void pwv(const char *w, int fd, int a, int b, int n, off_t o, int fl) {
  struct iovec v[2] = {{W, a}, {W + 100, b}};
  if (o != -1 || !blocks(fd, POLLOUT)) rep(w, pwritev2(fd, v, n, o, fl));
}
static void shows(const char *w, long r) {
  if (rep(w, r) == -1) return;
  if (S_ISDIR(st.st_mode)) out("  mode %o", st.st_mode); /* a directory's size and links are the file system's */
  else out("  mode %o size %ld links %ld", st.st_mode, (long)st.st_size, S_ISREG(st.st_mode) ? (long)st.st_nlink : -1L);
}
static int byname(const void *a, const void *b) { return strcmp(*(char *const *)a, *(char *const *)b); }
static void ls(const char *p) {
  DIR *d = opendir(p);
  struct dirent *e;
  char *n[64], t[500] = "";
  int k = 0;
  if (!d) { out("ls %s: %s", p, en(errno)); return; }
  while ((e = readdir(d)) && k < 64)
    if (e->d_name[0] != '.') asprintf(&n[k++], "%s:%d", e->d_name, e->d_type);
  closedir(d), qsort(n, k, sizeof *n, byname);
  for (int i = 0; i < k; i++) strncat(t, " ", sizeof t - strlen(t) - 1), strncat(t, n[i], sizeof t - strlen(t) - 1), free(n[i]);
  out("ls %s:%s", p, t);
}
static void polls(const char *w, int a, int ea, int b, int eb, int n) {
  struct pollfd p[2] = {{a, ea, 77}, {b, eb, 77}};
  if (rep(w, poll(p, n, 0)) >= 0) out("  revents %d %d", n > 0 ? p[0].revents : -1, n > 1 ? p[1].revents : -1);
}
static void sel(const char *w, int a, int b, int n) {
  fd_set r, x;
  struct timeval t = {0, 0};
  if (a >= FD_SETSIZE || b >= FD_SETSIZE) return;
  FD_ZERO(&r);
  FD_ZERO(&x);
  if (a >= 0) FD_SET(a, &r);
  if (b >= 0) FD_SET(b, &x);
  if (rep(w, select(n, &r, &x, 0, &t)) >= 0) out("  %d %d", a >= 0 && FD_ISSET(a, &r), b >= 0 && FD_ISSET(b, &x));
}
static void pipes(const char *w, int a, int b, int fl) {
  int p[2] = {-7, -7};
  if (rep(w, pipe2(p, fl)) == 0) f[a] = p[0], f[b] = p[1], out("  %d %d", p[0], p[1]);
}
/* mappings: slot k, never its address */
static void map(const char *w, int k, size_t n, int pr, int fl, int fd, off_t o) {
  if (m[k]) munmap(m[k], ml[k]), m[k] = 0;
  char *p = mmap(0, n, pr, fl, fd, o);
  out("%s = %s", w, p == MAP_FAILED ? en(errno) : "mapped");
  if (p != MAP_FAILED) m[k] = p, ml[k] = (n + 4095) & ~4095UL;
}
static void fault(int s) { siglongjmp(jb, s); }
static void guard(int on) {
  struct sigaction a = {.sa_handler = on ? fault : SIG_DFL, .sa_flags = SA_NODEFER};
  sigaction(SIGSEGV, &a, 0), sigaction(SIGBUS, &a, 0);
}
static void peek(int k, size_t o) {
  int s;
  if (!m[k] || o >= ml[k]) return;
  guard(1);
  if ((s = sigsetjmp(jb, 1))) out("peek %d %zu: %s", k, o, s == SIGBUS ? "SIGBUS" : "SIGSEGV");
  else out("peek %d %zu: %d", k, o, ((volatile char *)m[k])[o]);
  guard(0);
}
static void poke(int k, size_t o, int v) {
  int s;
  if (!m[k] || o >= ml[k]) return;
  guard(1);
  if ((s = sigsetjmp(jb, 1))) out("poke %d %zu: %s", k, o, s == SIGBUS ? "SIGBUS" : "SIGSEGV");
  else ((volatile char *)m[k])[o] = v, out("poke %d %zu", k, o);
  guard(0);
}
static void prot(int k, size_t o, size_t n, int p) {
  if (!m[k] || o + ((n + 4095) & ~4095UL) > ml[k]) return;
  out("mprotect %zu %zu %d = %s", o, n, p, mprotect(m[k] + o, n, p) ? en(errno) : "0");
}
static void grow(const char *w, int k, size_t n, int fl) {
  if (!m[k]) return;
  char *p = mremap(m[k], ml[k], n, fl);
  out("%s = %s", w, p == MAP_FAILED ? en(errno) : "moved");
  if (p != MAP_FAILED) m[k] = p, ml[k] = (n + 4095) & ~4095UL;
}
/* a hole in the middle, looked at before anything can fill it, then the rest unmapped */
static void hole(int k, size_t o, size_t n) {
  if (!m[k] || o + n > ml[k]) return;
  out("hole %d: %d", k, munmap(m[k] + o, n)), peek(k, 0), peek(k, o), peek(k, o + n), peek(k, ml[k] - 1);
  out("mprotect over it: %s", mprotect(m[k], ml[k], PROT_READ) ? en(errno) : "0"), out("rest: %d", munmap(m[k], ml[k])), m[k] = 0;
}
/* signals */
static void on(int s) {
  char c;
  hits++, last = s, onalt = &c >= alt && &c < alt + sizeof alt;
  if (feed >= 0) write(feed, "!", 1);
}
static void oni(int s, siginfo_t *i, void *u) { on(s), value = i->si_code == SI_QUEUE ? i->si_value.sival_int : 1000 + (i->si_code == SI_USER || i->si_code == SI_TKILL); }
static void told(void) { out("  handled %d last %d alt %d value %d", (int)hits, (int)last, (int)onalt, (int)value); }
static unsigned long bits(const sigset_t *s) {
  unsigned long r = 0;
  for (int i = 1; i <= 64; i++) if ((i < 32 || i > 34) && sigismember(s, i) == 1) r |= 1UL << (i - 1);
  return r;
}
static sigset_t set(unsigned long b) {
  sigset_t s;
  sigemptyset(&s);
  for (int i = 1; i <= 64; i++) if (b >> (i - 1) & 1) sigaddset(&s, i);
  return s;
}
static void act(const char *w, int s, int kind, int fl, unsigned long mask) {
  struct sigaction a = {.sa_flags = fl, .sa_mask = set(mask)}, o;
  if (kind == 3) a.sa_sigaction = oni, a.sa_flags |= SA_SIGINFO;
  else a.sa_handler = kind == 0 ? SIG_DFL : kind == 1 ? SIG_IGN : on;
  memset(&o, 0, sizeof o);
  if (rep(w, sigaction(s, &a, &o)) == 0)
    out("  was %s %x %lx", o.sa_handler == SIG_DFL ? "DFL" : o.sa_handler == SIG_IGN ? "IGN" : o.sa_handler == on ? "on" : o.sa_sigaction == oni ? "oni" : "?", o.sa_flags & ~0x04000000, bits(&o.sa_mask));
}
static void mask(const char *w, int how, unsigned long b) {
  sigset_t n = set(b), o;
  sigemptyset(&o);
  if (rep(w, sigprocmask(how, &n, &o)) == 0) out("  was %lx", bits(&o));
  told();
}
static void pending(void) {
  sigset_t s;
  sigemptyset(&s), sigpending(&s), out("pending %lx", bits(&s));
}
/* s blocked, raised and waited for: nothing else can end it, so the handler is on's */
static void suspend(int s, int n) {
  struct sigaction a = {.sa_handler = on}, o;
  sigset_t b = set(1UL << (s - 1)), old, w;
  sigaction(s, &a, &o), sigprocmask(SIG_BLOCK, &b, &old);
  for (int i = 0; i < n; i++) raise(s);
  pending(), w = old, sigdelset(&w, s), rep("sigsuspend", sigsuspend(&w)), told(), pending();
  sigprocmask(SIG_SETMASK, &old, 0), sigaction(s, &o, 0);
}
static void timedwait(unsigned long b, int n) {
  sigset_t s = set(b), old;
  siginfo_t i;
  struct timespec t = {0, 0};
  sigprocmask(SIG_BLOCK, &s, &old);
  for (int k = 0; k < n; k++) for (int j = 1; j <= 64; j++) if (b >> (j - 1) & 1) raise(j);
  for (int k = 0; k <= n + 1; k++) memset(&i, 0, sizeof i), rep("sigtimedwait", sigtimedwait(&s, &i, &t)), out("  signo %d", i.si_signo);
  sigprocmask(SIG_SETMASK, &old, 0);
}
static void altstack(const char *w, size_t n, int fl) {
  stack_t a = {.ss_sp = alt, .ss_size = n, .ss_flags = fl}, o = {0};
  if (rep(w, sigaltstack(&a, &o)) == 0) out("  was %d %zu %d", o.ss_sp == alt, o.ss_size, o.ss_flags);
}
/* a timer ends a read that waits: EINTR, or, restarted, the byte the handler wrote */
static void eintr(int fl) {
  int p[2];
  struct sigaction a = {.sa_handler = on, .sa_flags = fl}, o;
  struct itimerval t = {{0, 0}, {0, 20000}}, z = {{0, 0}, {0, 0}};
  sigset_t u = set(1UL << (SIGALRM - 1)), old;
  if (pipe(p)) { out("eintr: %s", en(errno)); return; }
  sigaction(SIGALRM, &a, &o), sigprocmask(SIG_UNBLOCK, &u, &old), feed = p[1], setitimer(ITIMER_REAL, &t, 0);
  rep("read of a pipe", read(p[0], B, 9)), told(), feed = -1, setitimer(ITIMER_REAL, &z, 0);
  sigprocmask(SIG_SETMASK, &old, 0), sigaction(SIGALRM, &o, 0), close(p[0]), close(p[1]);
}
/* close_range by its number (musl has no function of it), never of 0 to 2 */
static int closes(unsigned a, unsigned b, unsigned f) { return a < 3 ? -1 : syscall(SYS_close_range, a, b, f); }
/* a wait under a mask of its own: what is ready first, then the signals it lets come */
static void waits(const char *w, int fd, int ev, unsigned long b, int kind) {
  sigset_t s = set(b);
  struct timespec t = {0, 0};
  struct pollfd p = {fd, ev, 77};
  fd_set r;
  if (kind && (fd < 0 || fd >= FD_SETSIZE)) return;
  FD_ZERO(&r);
  if (kind) FD_SET(fd, &r);
  rep(w, kind ? pselect(fd + 1, &r, 0, 0, &t, &s) : ppoll(&p, 1, &t, &s)), out("  %d", kind ? !!FD_ISSET(fd, &r) : p.revents), told(), pending();
}
/* children: this program again, "c", what to do, a number */
static void status(int s) {
  if (WIFEXITED(s)) out("  exited %d", WEXITSTATUS(s));
  else if (WIFSIGNALED(s)) out("  signal %d", WTERMSIG(s));
  else out("  status %x", s);
}
static void spawn(const char *what, int n, int from, int to, const char *path, int cl, unsigned long mk, unsigned long dfl, int opts) {
  char t[16];
  char *a[] = {self, "c", (char *)what, t, 0};
  int p = 0, s = -1, e;
  posix_spawn_file_actions_t fa;
  posix_spawnattr_t at;
  sigset_t x = set(mk), y = set(dfl);
  snprintf(t, sizeof t, "%d", n), posix_spawn_file_actions_init(&fa), posix_spawnattr_init(&at);
  if (to >= 3) posix_spawn_file_actions_adddup2(&fa, from, to);
  if (path) posix_spawn_file_actions_addopen(&fa, 61, path, O_RDWR | O_CREAT, 0644);
  if (cl >= 3) posix_spawn_file_actions_addclose(&fa, cl);
  if (mk || dfl) posix_spawnattr_setsigmask(&at, &x), posix_spawnattr_setsigdefault(&at, &y), posix_spawnattr_setflags(&at, POSIX_SPAWN_SETSIGMASK | POSIX_SPAWN_SETSIGDEF);
  e = posix_spawn(&p, self, &fa, &at, a, environ), out("spawn %s %d = %s", what, n, e ? en(e) : "0");
  posix_spawn_file_actions_destroy(&fa), posix_spawnattr_destroy(&at);
  if (e) return;
  if (opts & 1) { siginfo_t i = {0}; rep("waitid WNOWAIT", waitid(P_PID, p, &i, WEXITED | WNOWAIT)), out("  %d %d %d", i.si_signo, i.si_code, i.si_status); }
  if (opts & 2) rep("waitpid, an option Linux has not", waitpid(p, &s, 0x100));
  s = -1, e = waitpid(opts & 4 ? -1 : p, &s, 0), out("waitpid = %s", e == p ? "the child" : e == -1 ? en(errno) : "?"), status(s);
  rep("waitpid again", waitpid(p, &s, WNOHANG));
}
static int child(const char *w, int n) {
  if (!strcmp(w, "exit")) return n;
  if (!strcmp(w, "raise")) raise(n);
  if (!strcmp(w, "fd")) return (fcntl(n, F_GETFD) != -1) + 2 * (fcntl(n, F_GETFL) != -1 && (fcntl(n, F_GETFL) & O_APPEND)) + 4 * (lseek(n, 0, SEEK_CUR) > 0);
  if (!strcmp(w, "write")) return write(n, "child", 5) + 10 * (errno % 20);
  if (!strcmp(w, "read")) return blocks(n, POLLIN) ? 200 : read(n, B, 7) + 10 * (errno % 20);
  if (!strcmp(w, "mask")) { sigset_t s; sigprocmask(0, 0, &s); return (bits(&s) >> 9 & 7) + 8 * sigismember(&s, SIGHUP); }
  return 77;
}
/* threads */
static pthread_mutex_t mu = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t cv = PTHREAD_COND_INITIALIZER;
static int turn, tp[2];
static void *t_io(void *a) { long k = (long)a; int fd = open("t", O_RDWR | O_CREAT | O_APPEND, 0600); long r = write(fd, "tttttttttttttttt", 10 + k); close(fd); return (void *)r; } /* one letter: whose bytes come first is not said */
static void *t_read(void *a) { char c[8]; long s = 0, k; while ((k = read(tp[0], c, sizeof c)) > 0) s += k; return (void *)(s + (k < 0 ? 1000 : 0)); }
static void *t_turn(void *a) {
  long me = (long)a, s = 0;
  for (int i = 0; i < 5; i++) { pthread_mutex_lock(&mu); while (turn % 2 != me) pthread_cond_wait(&cv, &mu); s = s * 3 + turn++, pthread_cond_broadcast(&cv), pthread_mutex_unlock(&mu); }
  return (void *)s;
}
static void *t_mask(void *a) { sigset_t s; pthread_sigmask(0, 0, &s); unsigned long r = bits(&s); s = set(1UL << (SIGUSR2 - 1)), pthread_sigmask(SIG_BLOCK, &s, 0), pthread_kill(pthread_self(), SIGUSR2), sigpending(&s); return (void *)(r * 100 + (bits(&s) >> (SIGUSR2 - 1) & 1)); }
static void *t_wait(void *a) { sigset_t s = set((unsigned long)a); int g = 0; sigwait(&s, &g); return (void *)(long)g; }
static void threads(int kind, int n) {
  pthread_t t[4];
  void *r;
  int k = kind == 2 ? 2 : n;
  sigset_t s = set(1UL << (SIGUSR1 - 1)), old;
  if (kind == 1 && pipe(tp)) { out("threads: %s", en(errno)); return; }
  if (kind == 2) turn = 0;
  if (kind == 4) k = 1, pthread_sigmask(SIG_BLOCK, &s, &old);
  for (long i = 0; i < k; i++) X(pthread_create(&t[i], 0, kind == 0 ? t_io : kind == 1 ? t_read : kind == 2 ? t_turn : kind == 3 ? t_mask : t_wait, kind == 4 ? (void *)(1UL << (SIGUSR1 - 1)) : (void *)i));
  long all = 0;
  if (kind == 1) { for (int i = 0; i < 9; i++) all += write(tp[1], W, 100 * i + 1); close(tp[1]); out("written %ld", all), all = 0; }
  if (kind == 4) kill(getpid(), SIGUSR1);
  for (int i = 0; i < k; i++) { X(pthread_join(t[i], &r)); all += (long)r; if (kind != 1) out("  %ld", (long)r); }
  if (kind == 1) out("  %ld", all), close(tp[0]);
  if (kind == 4) pthread_sigmask(SIG_SETMASK, &old, 0);
}
/* the end: what is left */
static void left(void) {
  static const char *n[] = {"a", "b", "c", "d", "d/a", "d/e", "l", "t"};
  stepno = 99, ls("."), ls("d");
  for (int i = 0; i < 8; i++) {
    if (lstat(n[i], &st)) continue;
    out("%s mode %o size %ld", n[i], st.st_mode, S_ISREG(st.st_mode) ? (long)st.st_size : -1L);
    if (S_ISREG(st.st_mode)) { int fd = open(n[i], O_RDONLY); long k = fd < 0 ? -1 : read(fd, B, sizeof B); out("  %ld %08x", k, sum(B, k)), close(fd); }
  }
  for (int i = 0; i < 8; i++) if (f[i] >= 0) out("f%d %d %d %lo", i, f[i], fcntl(f[i], F_GETFD), (long)fcntl(f[i], F_GETFL)), errno = 0;
  told(), pending();
}
'''

MAIN = r'''int main(int n, char **v) {
  if (access(".crt-diff", F_OK) || fcntl(0, F_GETFD) == -1 || fcntl(1, F_GETFD) == -1 || fcntl(2, F_GETFD) == -1) return 99;
  self = v[0], memset(longname, 'n', 300);
  for (int i = 0; i < 8; i++) f[i] = -1;
  for (int i = 0; i < 8192; i++) W[i] = 'A' + i %% 58;
  if (n > 3) return child(v[2], atoi(v[3]));
  umask(022), seedno = n > 1 ? atoi(v[1]) : %d;
  switch (seedno) {
%s  default: return 98;
  }
  return left(), 0;
}
'''

NAMES = ["a", "b", "c", "d", "d/a", "d/e", "l"]
ODD = ["l/a", "a/x", "", "a/", "d/", "./b", "nowhere/x", "longname", "d//a", "."]
SIGS = {"SIGUSR1": 10, "SIGUSR2": 12, "SIGHUP": 1, "SIGTERM": 15, "SIGWINCH": 28, "SIGURG": 23, "SIGCHLD": 17, "SIGRTMIN": 35, "SIGRTMIN + 3": 38}


class Gen:
    def __init__(self, family, seed):
        self.r = random.Random("crt-diff-1:%s:%d" % (family, seed))
        self.family, self.seed, self.steps = family, seed, []
        self.open, self.maps, self.handled = set(), {}, set()

    # draws
    def p(self, x):
        return self.r.random() < x

    def of(self, *xs):
        return self.r.choice(xs)

    def path(self, odd=0.12):
        n = self.r.choice(ODD) if self.p(odd) else self.r.choice(NAMES)
        return n if n == "longname" else '"%s"' % n

    def fd(self, bad=0.12):
        if self.p(bad):
            return self.of("99", "-1", "f[%d]" % self.r.randrange(8))
        return "f[%d]" % (self.r.choice(sorted(self.open)) if self.open else self.r.randrange(8))

    def slot(self):
        free = [i for i in range(8) if i not in self.open]
        return self.r.choice(free) if free and self.p(0.85) else self.r.randrange(8)

    def size(self):
        return str(self.of(0, 1, 3, 10, 100, 511, 4096, 5000, self.r.randrange(8000)))

    def off(self, bad=0.15):
        if self.p(bad):
            return self.of("-1L", "-4096L", "1L << 60", "0x7fffffffffffffffL", "-0x7fffffffffffffffL - 1")
        return str(self.of(0, 1, 5, 100, 4095, 4096, 4097, 10000, 65536, self.r.randrange(1 << 20)))

    def ors(self, xs, most=2):
        k = self.r.sample(xs, self.r.randrange(0, most + 1))
        return " | ".join(k) if k else "0"

    def sig(self, bad=0.08):
        return self.of("0", "65", "-1", "SIGKILL", "SIGSTOP") if self.p(bad) else self.r.choice(sorted(SIGS))

    def set_(self):
        b = 0
        for s in self.r.sample(sorted(SIGS), self.r.randrange(0, 4)):
            b |= 1 << (SIGS[s] - 1)
        return "0x%xUL" % b

    # steps
    def s_open(self):
        k = self.slot()
        fl = self.of("O_RDONLY", "O_WRONLY", "O_RDWR", "O_RDWR", "O_RDWR | O_CREAT", "O_RDWR | O_CREAT", "O_RDWR | O_CREAT | O_TRUNC", "O_WRONLY | O_CREAT | O_APPEND", "O_CREAT | O_EXCL | O_RDWR", "O_ACCMODE")
        if self.p(0.35):
            fl += " | " + self.of("O_APPEND", "O_NONBLOCK", "O_DIRECTORY", "O_NOFOLLOW", "O_CLOEXEC", "O_PATH", "O_SYNC", "O_DSYNC", "O_TRUNC", "O_EXCL", "O_NOATIME", "O_NOCTTY")
        p = self.path()
        if self.p(0.04):
            fl, p = self.of("O_TMPFILE | O_RDWR", "O_TMPFILE | O_WRONLY | O_EXCL", "O_TMPFILE"), self.of('"."', '"d"', '"a"')
        self.open.add(k)
        if self.p(0.15):
            return "T(f[%d] = openat(%s, %s, %s, %s));" % (k, self.of("AT_FDCWD", self.fd(0.3)), p, fl, self.mode())
        return "T(f[%d] = open(%s, %s, %s));" % (k, p, fl, self.mode())

    def mode(self):
        return self.of("0644", "0600", "0777", "0", "0444", "01640")

    def s_close(self):
        f = self.fd(0.15)
        if f[0] == "f":
            self.open.discard(int(f[2]))
        return "T(close(%s));" % f

    def s_dup(self):
        k, a = self.slot(), self.fd()
        self.open.add(k)
        return self.of("T(f[%d] = dup(%s));" % (k, a), "T(f[%d] = dup2(%s, %d));" % (k, a, self.r.randrange(40, 48)), "T(f[%d] = dup2(%s, %s));" % (k, a, a),
                       "T(f[%d] = dup3(%s, %d, %s));" % (k, a, self.r.randrange(40, 48), self.of("0", "O_CLOEXEC", "O_CLOEXEC", "O_APPEND", "1")), "T(dup3(%s, %s, 0));" % (a, a), "T(dup2(%s, %s));" % (a, self.of("-1", "1 << 30")),
                       "T(f[%d] = fcntl(%s, %s, %s));" % (k, a, self.of("F_DUPFD", "F_DUPFD_CLOEXEC"), self.of("3", "20", "35", "-1", "1 << 30")))

    def s_fcntl(self):
        a = self.fd()
        return self.of("T(fcntl(%s, F_GETFD));" % a, "T(fcntl(%s, F_SETFD, %s));" % (a, self.of("0", "FD_CLOEXEC", "7")), "T(fcntl(%s, F_GETFL));" % a, "T(fcntl(%s, F_GETFL));" % a,
                       "T(fcntl(%s, F_SETFL, %s));" % (a, self.ors(["O_APPEND", "O_NONBLOCK", "O_RDWR", "O_TRUNC", "O_NOATIME", "O_SYNC"])), "T(fcntl(%s, F_SETFL, %s));" % (a, self.of("O_NONBLOCK", "O_APPEND", "0")), "T(fcntl(%s, 9999, 0));" % a)

    def s_lock(self):
        a = self.fd()
        if self.p(0.4):
            return "T(flock(%s, %s));" % (a, self.of("LOCK_SH | LOCK_NB", "LOCK_EX | LOCK_NB", "LOCK_UN", "0", "LOCK_NB"))
        return ("{ struct flock l = {.l_type = %s, .l_whence = %s, .l_start = %s, .l_len = %s}; T(fcntl(%s, %s, &l)); out(\"  %%d %%d\", l.l_type, l.l_whence); }"
                % (self.of("F_RDLCK", "F_WRLCK", "F_UNLCK", "9"), self.of("SEEK_SET", "SEEK_SET", "SEEK_CUR", "SEEK_END", "7"), self.of("0", "5", "-1", "100"), self.of("0", "10", "-3"), a, self.of("F_SETLK", "F_SETLK", "F_GETLK")))

    def s_lseek(self):
        return "T(lseek(%s, %s, %s));" % (self.fd(), self.off(0.2), self.of("SEEK_SET", "SEEK_SET", "SEEK_CUR", "SEEK_END", "SEEK_DATA", "SEEK_HOLE", "9", "-1"))

    def call(self, h, a):
        return "%s(\"%s\", %s);" % (h, ("%s(%s)" % (h, ", ".join(a))).replace("\\", "\\\\").replace('"', "'"), ", ".join(a))

    def s_read(self):
        n = self.of("(size_t)-1", "1UL << 63", "1 << 20") if self.p(0.1) else self.size()
        if self.p(0.3):
            return self.call("prd", [self.fd(), n, self.off()])
        if self.p(0.12):
            return self.call("prv", [self.fd(), self.size(), str(self.r.randrange(300)), self.of("0", "1", "2", "2"), self.off(), self.of("0", "0", "0", "RWF_NOWAIT", "RWF_HIPRI", "1 << 20")])
        if self.p(0.2):
            return self.call("rv", [self.fd(), self.size() if self.p(0.9) else "-1", str(self.r.randrange(50)), str(self.r.randrange(300)), self.of("0", "1", "2", "3", "3", "-1", "2000")])
        return self.call("rd", [self.fd(), n])

    def s_write(self):
        n = self.of("(size_t)-1", "1UL << 63") if self.p(0.06) else self.size()
        if self.p(0.3):
            return "T(pwrite(%s, W, %s, %s));" % (self.fd(), n, self.off())
        if self.p(0.12):
            return self.call("pwv", [self.fd(), str(self.r.randrange(90)), str(self.r.randrange(90)), self.of("0", "1", "2", "2"), self.off(), self.of("0", "0", "RWF_NOAPPEND", "RWF_APPEND", "RWF_DSYNC", "RWF_NOAPPEND | RWF_APPEND", "1 << 20")])
        if self.p(0.2):
            return self.call("wv", [self.fd(), str(self.r.randrange(90)) if self.p(0.9) else "-1", str(self.r.randrange(90)), str(self.r.randrange(90)), self.of("0", "1", "2", "3", "3", "-1", "2000")])
        if self.p(0.05):
            return self.call("wr", [self.fd(), self.of("(void *)0", "(void *)-4096L"), self.of("0", "10")])
        return self.call("wr", [self.fd(), "W + %d" % self.r.randrange(58), n])

    def s_trunc(self):
        return self.of("T(ftruncate(%s, %s));" % (self.fd(), self.off(0.2)), "T(truncate(%s, %s));" % (self.path(), self.off(0.2)), "T(%s(%s));" % (self.of("fsync", "fdatasync"), self.fd()))

    def s_stat(self):
        a = self.r.randrange(6)
        if a == 0:
            return "shows(\"fstat\", fstat(%s, &st));" % self.fd()
        if a == 1:
            p = self.path()
            return "shows(\"lstat %s\", lstat(%s, &st));" % (p.strip('"'), p)
        if a == 2:
            return "shows(\"fstatat\", fstatat(%s, %s, &st, %s));" % (self.of("AT_FDCWD", self.fd()), self.path(0.3), self.of("0", "AT_SYMLINK_NOFOLLOW", "AT_EMPTY_PATH", "AT_EMPTY_PATH | AT_SYMLINK_NOFOLLOW", "1"))
        if a == 3:
            return "T(faccessat(%s, %s, %s, %s));" % (self.of("AT_FDCWD", self.fd()), self.path(0.2), self.of("F_OK", "R_OK", "W_OK", "X_OK", "R_OK | X_OK", "8"), self.of("0", "0", "AT_EACCESS", "AT_SYMLINK_NOFOLLOW", "AT_EMPTY_PATH", "1"))
        p = self.path()
        return "shows(\"stat %s\", stat(%s, &st));" % (p.strip('"'), p)

    def s_path(self):
        a, b = self.path(), self.path()
        c = self.r.randrange(13)
        at = lambda: self.of("AT_FDCWD", "AT_FDCWD", self.fd(0.3))
        return ["T(rename(%s, %s));" % (a, b), "T(renameat2(%s, %s, %s, %s, %s));" % (at(), a, at(), b, self.of("0", "RENAME_NOREPLACE", "RENAME_EXCHANGE", "3", "8")), "T(link(%s, %s));" % (a, b),
                "T(linkat(%s, %s, %s, %s, %s));" % (at(), a, at(), b, self.of("0", "AT_SYMLINK_FOLLOW", "AT_EMPTY_PATH", "1")), "T(unlink(%s));" % a, "T(unlinkat(%s, %s, %s));" % (at(), a, self.of("0", "AT_REMOVEDIR", "1", "AT_REMOVEDIR | 1")),
                "T(mkdir(%s, %s));" % (self.of('"d"', '"d/e"', a), self.mode()), "T(rmdir(%s));" % a, "T(symlink(%s, %s));" % (self.of('"a"', '"d"', '"nowhere"', '"l"', '"d/a"', '"."', '""', "longname"), self.of('"l"', '"l"', b)),
                "bytes(B, T(readlink(%s, B, %s)));" % (self.of('"l"', '"l"', a), self.of("64", "3", "1", "0")), "bytes(B, T(readlinkat(%s, %s, B, 64)));" % (at(), self.of('"l"', a)),
                "ls(%s);" % self.of('"."', '"d"', a), "T(mkdirat(%s, %s, %s));" % (at(), a, self.mode())][c]

    def s_umask(self):
        return "T(umask(%s));" % self.of("022", "077", "0", "0777", "027")

    def s_pipe(self):
        a, b = self.r.sample(range(8), 2)
        self.open |= {a, b}
        return self.call("pipes", [str(a), str(b), self.of("0", "0", "O_NONBLOCK", "O_NONBLOCK", "O_CLOEXEC", "O_CLOEXEC | O_NONBLOCK", "O_DIRECT", "O_APPEND", "1")])

    def s_poll(self):
        ev = lambda: self.of("POLLIN", "POLLOUT", "POLLIN | POLLOUT", "0", "POLLPRI", "POLLRDNORM", "POLLIN | POLLRDHUP", "POLLWRNORM | POLLHUP")
        if self.p(0.3):
            return self.call("sel", [self.fd(), self.fd(), self.of("64", "64", "5", "0", "-1", "1024")])
        return self.call("polls", [self.fd(0.2), ev(), self.fd(0.2), ev(), self.of("0", "1", "2", "2", "2")])

    def s_ioctl(self):
        return "{ int n = -5; T(ioctl(%s, FIONREAD, &n)); out(\"  %%d\", n); T(isatty(%s)); }" % (self.fd(), self.fd())

    def s_map(self):
        k = self.r.randrange(4)
        n = self.of("0", "1UL << 47", "(size_t)-4096") if self.p(0.08) else self.of("1", "4096", "8192", "12288", "65536", "70000", "1 << 20")
        pr = self.of("PROT_READ | PROT_WRITE", "PROT_READ | PROT_WRITE", "PROT_READ | PROT_WRITE", "PROT_READ", "PROT_NONE", "PROT_WRITE", "PROT_READ | PROT_EXEC")
        kind = self.of("MAP_PRIVATE", "MAP_PRIVATE", "MAP_SHARED", "MAP_SHARED", "0", "MAP_SHARED_VALIDATE") if self.p(0.3) else self.of("MAP_PRIVATE", "MAP_SHARED")
        self.maps[k] = 65536
        if self.p(0.5):
            return self.call("map", [str(k), n, pr, "%s | MAP_ANONYMOUS%s" % (kind, self.of("", "", " | MAP_NORESERVE", " | MAP_POPULATE", " | MAP_32BIT")), "-1", self.of("0", "0", "0", "0", "4096", "5")])
        return self.call("map", [str(k), n, pr, kind, self.fd(), self.of("0", "0", "0", "4096", "8192", "100", "-4096L")])

    def place(self):
        return str(self.of(0, 1, 100, 4095, 4096, 5000, 8191, 8192, 65535, self.r.randrange(70000)))

    def mk(self):
        return self.r.choice(sorted(self.maps)) if self.maps else 0

    def s_mem(self):
        k, a = self.mk(), self.r.randrange(9)
        if a < 3:
            return "poke(%d, %s, %d);" % (k, self.place(), self.r.randrange(1, 120))
        if a < 6:
            return "peek(%d, %s);" % (k, self.place())
        g = lambda t: "if (m[%d]) %s" % (k, t)
        if a == 6:
            # inside the mapping alone: what lies after it is another program's business
            return "prot(%d, %s, %s, %s);" % (k, self.of("0", "0", "4096", "1"), self.of("4096", "4096", "8192", "1", "0", "ml[%d]" % k), self.of("PROT_READ", "PROT_NONE", "PROT_READ | PROT_WRITE", "PROT_READ | PROT_WRITE", "PROT_READ | PROT_EXEC", "0x10"))
        if a == 7:
            return g("out(\"msync = %%s\", msync(m[%d]%s, %s, %s) ? en(errno) : \"0\");" % (k, self.of("", "", " + 1"), self.of("4096", "0", "ml[%d]" % k), self.of("MS_SYNC", "MS_ASYNC", "MS_SYNC | MS_ASYNC", "MS_INVALIDATE", "64")))
        return g("out(\"madvise = %%s\", madvise(m[%d]%s, %s, %s) ? en(errno) : \"0\");" % (k, self.of("", "", " + 1"), self.of("4096", "0", "ml[%d]" % k), self.of("MADV_DONTNEED", "MADV_DONTNEED", "MADV_NORMAL", "MADV_WILLNEED", "MADV_SEQUENTIAL", "999")))

    def s_remap(self):
        k = self.mk()
        if self.p(0.35):
            return "hole(%d, 4096, %s);" % (k, self.of("4096", "8192"))
        return self.call("grow", [str(k), self.of("4096", "8192", "65536", "200000", "1 << 20", "0", "1UL << 47"), self.of("MREMAP_MAYMOVE", "MREMAP_MAYMOVE", "MREMAP_MAYMOVE", "8")])

    def s_sigact(self):
        s = self.sig()
        kind = self.of(1, 2, 2, 3, 3) if SIGS.get(s, 0) in (28, 23, 17) or self.p(0.95) else 0
        self.handled.add(s) if kind in (2, 3) else self.handled.discard(s)
        if kind == 0 and s in SIGS and SIGS[s] not in (28, 23, 17):
            self.handled.discard(s)
        return self.call("act", [s, str(kind), self.ors(["SA_RESTART", "SA_NODEFER", "SA_RESETHAND", "SA_ONSTACK", "SA_NOCLDSTOP"]), self.set_()])

    def s_mask(self):
        return self.call("mask", [self.of("SIG_BLOCK", "SIG_UNBLOCK", "SIG_SETMASK", "SIG_BLOCK", "9"), self.set_()])

    def s_raise(self):
        good = sorted(self.handled & set(SIGS)) + ["SIGWINCH", "SIGURG"]
        s = self.r.choice(good) if self.p(0.97) else self.of("0", "65", "SIGTERM")
        return self.of("T(raise(%s)); told();" % s, "T(kill(getpid(), %s)); told();" % s, "T(sigqueue(getpid(), %s, (union sigval){.sival_int = %d})); told();" % (s, self.r.randrange(100)), "T(raise(%s)); T(raise(%s)); told();" % (s, s))

    def s_sigwait(self):
        s = self.r.choice(sorted(SIGS))
        if SIGS[s] == 17:
            s = "SIGUSR1"
        return self.of("suspend(%s, %d);" % (s, self.r.randrange(1, 4)), "timedwait(%s, %d);" % (self.set_(), self.r.randrange(0, 3)), "eintr(%s);" % self.of("0", "SA_RESTART"), "pending();")

    def s_waits(self):
        return self.call("waits", [self.fd(), self.of("POLLIN", "POLLOUT", "0"), self.set_(), self.of("0", "1")])

    def s_altstack(self):
        return self.call("altstack", [self.of("sizeof alt", "sizeof alt", "16384", "100", "0"), self.of("0", "0", "SS_DISABLE", "SS_ONSTACK", "4")])

    def s_timer(self):
        return self.of("{ struct itimerval t = {{0, 0}, {%s, %s}}, o = {0}; T(setitimer(ITIMER_REAL, &t, &o)); out(\"  %%d\", o.it_value.tv_sec || o.it_value.tv_usec); memset(&t, 0, sizeof t), setitimer(ITIMER_REAL, &t, 0); }" % (self.of("0", "900", "-1"), self.of("0", "0", "1000000", "-1")),
                       "T(alarm(0));", "{ struct itimerval t = {0}; T(getitimer(%s, &t)); out(\"  %%d\", t.it_value.tv_sec != 0); }" % self.of("ITIMER_REAL", "9"), "T(alarm(500) + (long)alarm(0));")

    def s_spawn(self):
        w = self.of("exit", "raise", "fd", "write", "read", "mask")
        frm, to = "-1", "-1"
        n = str(self.r.randrange(256))
        if w == "raise":
            n = self.of("SIGTERM", "SIGKILL", "SIGWINCH", "SIGUSR1", "SIGABRT")
        if w in ("fd", "write", "read"):
            n = self.of("60", "61", self.fd())
            frm, to = self.fd(0.05), "60"
        return "spawn(\"%s\", %s, %s, %s, %s, %s, %s, %s, %d);" % (w, n, frm, to, self.of("0", "0", '"a"', '"b"', '"nowhere/x"', '"d"'), self.of("-1", "-1", self.fd(0.1), "62"), self.of("0", self.set_()), self.of("0", self.set_()), self.r.randrange(8))

    def s_thread(self):
        return "threads(%d, %d);" % (self.r.randrange(5), self.r.randrange(1, 5))

    def s_wait(self):
        return self.of("T(waitpid(-1, 0, WNOHANG));", "T(waitpid(-1, 0, 0));", "T(waitpid(1, 0, WNOHANG));", "T(waitid(P_PID, 1, 0, WEXITED | WNOHANG));", "T(waitid(P_ALL, 0, 0, 0));")

    def s_absent(self):
        k = self.slot()
        c = self.r.randrange(3)
        self.open.add(k)
        return ["T(f[%d] = epoll_create1(0));" % k, "T(f[%d] = eventfd(3, EFD_NONBLOCK));" % k, "{ int p[2] = {-1, -1}; T(socketpair(AF_UNIX, SOCK_STREAM, 0, p)); f[%d] = p[0]; if (p[1] >= 0) T(write(p[1], \"xy\", 2)); }" % k][c]

    def s_fallocate(self):
        # ZERO_RANGE 0x10, COLLAPSE_RANGE 8, INSERT_RANGE 0x20 and UNSHARE_RANGE 0x40, which musl has no names for
        mode = self.of("0", "0", "0", "FALLOC_FL_KEEP_SIZE", "FALLOC_FL_PUNCH_HOLE | FALLOC_FL_KEEP_SIZE", "FALLOC_FL_PUNCH_HOLE | FALLOC_FL_KEEP_SIZE",
                       "0x10", "0x11", "8", "0x20", "0x40", "FALLOC_FL_PUNCH_HOLE", "9", "999", "-1")
        n = self.of("4096", "8192", "0", "-1") if self.p(0.4) else self.size()
        return "T(fallocate(%s, %s, %s, %s));" % (self.fd(), mode, self.of("0", "4096", self.off()), n)

    def s_copyrange(self):
        i, o = self.of("0", "&i", "&i"), self.of("0", "&o", "&o")
        call = "T(copy_file_range(%s, %s, %s, %s, %s, %s))" % (self.fd(), i, self.fd(), o, self.size(), "1" if self.p(0.06) else "0")
        return "{ off_t i = %s, o = %s; %s; out(\"  %%ld %%ld\", i, o); }" % (self.off(0.08), self.off(0.08), call)

    def s_closerange(self):
        a = self.r.randrange(3, 60)
        b = self.of("~0U", str(a - 1), str(a), str(a + self.r.randrange(1, 12)), str(a + self.r.randrange(1, 60)))
        return "T(closes(%d, %s, %s));" % (a, b, self.of("0", "0", "2", "4", "4", "6", "1", "8"))

    MIXES = {
        "files": "open*5 close*2 read*6 write*7 lseek*4 trunc*3 stat*2 fcntl*2 dup lock",
        "paths": "path*9 open*3 stat*4 close umask write read",
        "fds": "open*4 close*3 dup*7 fcntl*7 lseek read*2 write*2 lock*2 pipe stat ioctl",
        "pipes": "pipe*4 read*6 write*6 poll*6 close*3 fcntl*3 dup*2 ioctl*2 stat lseek",
        "maps": "open*3 write*3 map*6 mem*11 remap*3 trunc*2 read*2 close",
        "signals": "sigact*6 raise*7 mask*5 sigwait*3 waits*3 altstack*2 timer*2 pipe read",
        "procs": "spawn*6 open*3 pipe*2 write*2 read*2 fcntl dup sigact mask wait close",
        "threads": "thread*5 sigact*2 mask pipe write read open spawn",
        "ranges": "open*6 write*5 fallocate*5 copyrange*7 closerange*2 read*3 lseek*2 trunc*2 stat*2 fcntl dup pipe map mem*2",
        "absent": "absent*4 open*2 write read poll*2 pipe close",
    }

    def make(self):
        fam = self.family
        text = " ".join(self.MIXES[x] for x in ROUND if x != "mix") if fam == "mix" else self.MIXES[fam]
        kinds = [k for w in text.split() for k in [w.split("*")[0]] * int((w.split("*") + ["1"])[1])]
        n = self.r.randrange(10, 41)
        first = {"files": ["open"], "paths": ["path"], "fds": ["open"], "pipes": ["pipe"], "maps": ["open", "write", "map"], "procs": ["open", "write"], "absent": ["absent"], "ranges": ["open", "write", "open"]}.get(fam, [])
        for i in range(n):
            self.steps.append(getattr(self, "s_" + (first[i] if i < len(first) else self.r.choice(kinds)))())
        return "static void p%d(void) {\n%s}\n" % (self.seed, "".join("  stepno = %d; %s\n" % (i + 1, s) for i, s in enumerate(self.steps)))


def check(n):
    """No two seeds or families share six steps in a row (a seed that is another's shifted, as seed + k makes them), and the first draw's low
    bits are as many ones as zeros, by three in a hundred at most."""
    seen, bad, ones = {}, 0, 0
    for f in FAMILIES + APART:
        for s in range(1, n + 1):
            g = Gen(f, s)
            ones += random.Random("crt-diff-1:%s:%d" % (f, s)).getrandbits(1)
            g.make()
            for i in range(len(g.steps) - 5):
                k = tuple(g.steps[i:i + 6])
                bad += seen.setdefault(k, (f, s)) != (f, s)
    m = n * len(FAMILIES + APART)
    print("gen_crt: %d programs, %d runs of six steps, %d shared, %d of the first bits 1" % (m, len(seen), bad, ones))
    return bad == 0 and abs(ones - m / 2) < 0.03 * m + 10


def main():
    a, fam, path, seeds = sys.argv[1:], "all", None, []
    while a:
        x = a.pop(0)
        if x == "--families":
            print(" ".join(FAMILIES + APART))
            return
        if x == "--check":
            sys.exit(0 if check(int(a.pop(0))) else 1)
        if x == "--family":
            fam = a.pop(0)
        elif x == "--out":
            path = a.pop(0)
        elif "-" in x:
            lo, hi = x.split("-")
            seeds += range(int(lo), int(hi) + 1)
        else:
            seeds.append(int(x))
    text = PRELUDE
    for s in seeds:
        f = ROUND[s % len(ROUND)] if fam == "all" else fam
        text += "/* seed %d, family %s */\n%s" % (s, f, Gen(f, s).make())
    text += MAIN % (seeds[0], "".join("  case %d: p%d(); break;\n" % (s, s) for s in seeds))
    with open(path, "w") if path else sys.stdout as o:
        o.write(text)


if __name__ == "__main__":
    main()
