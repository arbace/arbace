/* ci-run verdict: exit 0. A thread waits in read(2) on an empty pipe into a page that is unmapped before the pipe is written:
   Linux's pipe_read finds no byte to copy to, -1, EFAULT. The c-left-rows round 3 re-check's MEDIUM (rvclr3-unmap.c): crt
   answered 4, errno 0, the bytes written into the dead slab's array. Checks itself (gcc's run on x86-64 to confirm). */
#include <stdio.h>
#include <errno.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/mman.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static char *pg; static int fd[2]; static volatile int started; static int er;
static void *reader(void *x) { (void)x; started = 1; long r = read(fd[0], pg + 100, 4); er = errno; return (void *)r; }
int main(void) {
  pg = mmap(0, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  pipe(fd);
  pthread_t t; pthread_create(&t, 0, reader, 0);
  while (!started) sched_yield();
  usleep(20000);
  munmap(pg, 4096);
  write(fd[1], "abcd", 4);
  void *r; pthread_join(t, &r);
  want("the reader's read", (long)r, -1);
  want("its errno", er, EFAULT);
  return bad;
}
