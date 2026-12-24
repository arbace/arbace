/* ci-run verdict: exit 0. A vfork child (clone with CLONE_VM | CLONE_VFORK) stops the thread that made it alone; its descriptors, umask, working
   directory, signal actions and pending signals are its own, and the parent's other threads go on in the parent's. Before
   c-silent-3-1223 crt had one process's state, the child's while it ran: a thread's files took the child's umask, the
   descriptors, directory and actions it set were thrown away at the child's end, and its exit was taken for the child's. */
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <sched.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/resource.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

static volatile int in, step, bad, got1, got2, exited;
static int keep, made, dirfd0;
static pthread_t mainth;
static char dir[] = "vfork-threads.XXXXXX", stk[65536] __attribute__((aligned(16)));
static void ms(int n) { struct timespec t = {0, n * 1000000L}; nanosleep(&t, 0); }
#define CK(x) do { if (!(x)) { bad++; dprintf(2, "line %d: %s\n", __LINE__, #x); } } while (0)
static void on1(int s) { got1 += pthread_equal(pthread_self(), mainth) ? 1 : 100; }
static void on2(int s) { got2++; }
static int mode(const char *f, int m) {
  struct stat s;
  unlinkat(dirfd0, f, 0);
  int fd = openat(dirfd0, f, O_CREAT | O_EXCL | O_WRONLY, m);
  if (fd < 0 || fstat(fd, &s)) return -1;
  close(fd), unlinkat(dirfd0, f, 0);
  return s.st_mode & 0777;
}

/* the first child's time: the thread's calls are the parent's, and its exit ends the thread */
static void *work(void *a) {
  char b[4096];
  while (!in) ms(1);
  CK(mode("a", 0666) == 0640);
  CK(fcntl(keep, F_GETFD) == 0);                     /* the child closed its own */
  CK((made = openat(dirfd0, ".", O_RDONLY)) >= 0);   /* stays the parent's */
  CK(getcwd(b, sizeof b) && !strstr(b, "vfork-threads."));
  struct sigaction sa;
  CK(sigaction(SIGUSR1, 0, &sa) == 0 && sa.sa_handler == on1); /* the child ignores it */
  signal(SIGUSR2, on2);                              /* stays too */
  umask(022);
  CK(mode("b", 0666) == 0644);
  CK(kill(getpid(), 0) == 0);
  CK(pthread_kill(mainth, SIGUSR1) == 0);            /* the main thread's, at the child's end */
  CK(got1 == 0);
  step = 1;
  while (in != 2) ms(1);
  exited = 1;
  return 0;
}
static int child(void *a) {
  signal(SIGUSR1, SIG_IGN), umask(0);
  if (fchdir(dirfd0)) _exit(1);
  int fd = open(".", O_RDONLY);
  close(keep);
  in = 1;
  while (!step) ms(1);
  char b[4096];
  int ok = got1 == 0 && umask(0) == 0 && fcntl(keep, F_GETFD) == -1 && errno == EBADF && fcntl(fd, F_GETFD) == 0
        && getcwd(b, sizeof b) && strstr(b, "vfork-threads.");
  in = 2;
  while (!exited) ms(1);
  ms(20); /* the thread's exit system call */
  _exit(ok ? 7 : 1);
}

/* a child of a thread that is not the main one, while the main one works */
static int child2(void *a) { umask(0777); in = 3; while (step != 2) ms(1); _exit(umask(0) == 0777 ? 9 : 1); }
static char stk2[65536] __attribute__((aligned(16)));
static void *forker(void *a) {
  int st = 0, p = clone(child2, stk2 + sizeof stk2, CLONE_VM | CLONE_VFORK | SIGCHLD, 0);
  CK(p > 0 && waitpid(p, &st, 0) == p && WIFEXITED(st) && WEXITSTATUS(st) == 9);
  return a;
}

/* a signal ignored is discarded where it is pending, in the threads of the process that ignores it alone: the child's SIG_IGN leaves what
   the parent's threads, its own too, block and hold, the parent's takes what the thread waiting for the child holds */
static volatile int htid, got3;
static void on3(int s) { got3 += syscall(SYS_gettid) == htid ? 1 : 100; }
static int held(int sig) { sigset_t p; sigpending(&p); return sigismember(&p, sig); }
static int child4(void *a) {
  /* the five its parent holds, three the waiting thread's, one the process's and one the holder's, count for RLIMIT_SIGPENDING */
  struct rlimit l = {5, 5};
  siginfo_t i = {.si_signo = SIGRTMIN, .si_code = SI_QUEUE};
  setrlimit(RLIMIT_SIGPENDING, &l);
  int full = syscall(SYS_rt_sigqueueinfo, syscall(SYS_getpid), SIGRTMIN, &i) == -1 && errno == EAGAIN;
  signal(SIGRTMIN, SIG_IGN), signal(SIGALRM, SIG_IGN), signal(SIGUSR2, SIG_IGN), signal(SIGUSR2, SIG_DFL);
  signal(SIGHUP, SIG_IGN), syscall(SYS_tkill, htid, SIGHUP); /* the holder's process handles it */
  in = 6;
  while (step != 6) ms(1);
  _exit(!full || held(SIGUSR1) || held(SIGUSR2) || held(SIGRTMIN));
}
static void *holder(void *a) {
  sigset_t u;
  sigemptyset(&u), sigaddset(&u, SIGUSR2);
  pthread_sigmask(SIG_BLOCK, &u, 0);
  pthread_kill(pthread_self(), SIGUSR2);
  htid = syscall(SYS_gettid);
  in = 5;
  while (in != 6) ms(1);
  CK(held(SIGUSR2));
  CK(got3 == 1);
  signal(SIGUSR1, SIG_IGN), signal(SIGUSR1, on1);
  step = 6;
  return 0;
}

/* the program's end by another thread while a child runs */
static void *ender(void *a) { while (in != 4) ms(1); syscall(SYS_exit_group, bad ? 1 : 0); return 0; }
static int child3(void *a) { in = 4; ms(300); _exit(5); }

int main(void) {
  pthread_t t;
  struct stat s;
  void *r;
  int st = 0, p;
  mainth = pthread_self();
  umask(027);
  if (!mkdtemp(dir) || (dirfd0 = open(dir, O_RDONLY | O_DIRECTORY)) < 0) return 2;
  keep = open(".", O_RDONLY);
  signal(SIGUSR1, on1);
  pthread_create(&t, 0, work, 0);
  p = clone(child, stk + sizeof stk, CLONE_VM | CLONE_VFORK | SIGCHLD, 0);
  CK(p > 0);
  CK(got1 == 1);
  CK(waitpid(p, &st, 0) == p && WIFEXITED(st) && WEXITSTATUS(st) == 7);
  pthread_join(t, 0);
  CK(fstat(made, &s) == 0);
  CK(fcntl(keep, F_GETFD) == 0);
  raise(SIGUSR2);
  CK(got2 == 1);
  CK(umask(027) == 022);

  pthread_create(&t, 0, forker, &r);
  while (in != 3) ms(1);
  CK(mode("c", 0666) == 0640);
  step = 2;
  pthread_join(t, &r);
  CK(r == &r);
  CK(umask(0) == 027);
  if (rmdir(dir)) bad++;

  sigset_t u;
  sigemptyset(&u), sigaddset(&u, SIGUSR1), sigaddset(&u, SIGALRM), sigaddset(&u, SIGRTMIN);
  pthread_sigmask(SIG_BLOCK, &u, 0);
  pthread_kill(mainth, SIGUSR1), pthread_kill(mainth, SIGALRM), pthread_kill(mainth, SIGRTMIN), kill(getpid(), SIGRTMIN);
  CK(held(SIGUSR1));
  signal(SIGHUP, on3);
  pthread_create(&t, 0, holder, 0);
  while (in != 5) ms(1);
  p = clone(child4, stk + sizeof stk, CLONE_VM | CLONE_VFORK | SIGCHLD, 0);
  CK(p > 0 && waitpid(p, &st, 0) == p && WIFEXITED(st) && WEXITSTATUS(st) == 0);
  CK(!held(SIGUSR1) && held(SIGALRM));
  struct timespec none = {0};
  sigemptyset(&u), sigaddset(&u, SIGRTMIN);
  CK(sigtimedwait(&u, 0, &none) == SIGRTMIN && sigtimedwait(&u, 0, &none) == SIGRTMIN && sigtimedwait(&u, 0, &none) == -1);
  pthread_join(t, 0);

  pthread_create(&t, 0, ender, 0);
  clone(child3, stk + sizeof stk, CLONE_VM | CLONE_VFORK | SIGCHLD, 0);
  for (;;) pause();
}
