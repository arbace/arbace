/* ci-run verdict: exit 0. Two threads: one waits in read(2) on an empty pipe while the other faults on an unmapped page; the
   fault is the faulting thread's SIGSEGV, its handler run (it maps the page and the store is made again), not the waiting
   thread's system call's EFAULT (the c-left-rows review's row 21, main's condition 1: crt's "in a system call" is each
   thread's own). Checks itself (gcc's run on x86-64 to confirm). */
#include <stdio.h>
#include <signal.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/mman.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static char *pg; static volatile int hits; static int fd[2]; static volatile int started;
static void cure(int s, siginfo_t *i, void *u) {
  (void)s; (void)u; hits++;
  mmap((void *)((unsigned long)i->si_addr & ~4095ul), 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0);
}
static void *reader(void *x) {
  (void)x; char b[4]; started = 1;
  return (void *)(long)read(fd[0], b, 4);
}
int main(void) {
  pg = mmap(0, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  struct sigaction a = {0}; a.sa_sigaction = cure; a.sa_flags = SA_SIGINFO; sigaction(SIGSEGV, &a, 0);
  pipe(fd);
  pthread_t t; pthread_create(&t, 0, reader, 0);
  while (!started) sched_yield();
  usleep(20000); /* the reader waits in read(2) */
  munmap(pg, 4096); /* here, not before pthread_create: the new thread's stack may be given the freed page */
  *(volatile char *)pg = 5;
  want("the store, cured by its own thread's handler", *pg, 5);
  want("the handler's calls", hits, 1);
  write(fd[1], "abcd", 4);
  void *r; pthread_join(t, &r);
  want("the reader's read", (long)r, 4);
  return bad;
}
