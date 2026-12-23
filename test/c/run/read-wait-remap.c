/* ci-run verdict: exit 0. A thread waits in read(2) on an empty pipe into a page; the page is unmapped and a fresh one mapped
   at its address before the pipe is written: Linux copies the bytes at the copy, into the new page (4, "abcd"). The
   c-left-rows round 3 re-check's MEDIUM (rvclr3-remap.c): crt's read had taken the slab's own bytes before the wait and wrote
   into the dead slab's array (4, the new page's bytes 0). Checks itself (gcc's run on x86-64 to confirm). */
#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/mman.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static char *pg; static int fd[2]; static volatile int started;
static void *reader(void *x) { (void)x; started = 1; return (void *)(long)read(fd[0], pg + 100, 4); }
int main(void) {
  pg = mmap(0, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  pipe(fd);
  pthread_t t; pthread_create(&t, 0, reader, 0);
  while (!started) sched_yield();
  usleep(20000);
  munmap(pg, 4096);
  char *q = mmap(pg, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0);
  want("the same address", q == pg, 1);
  write(fd[1], "abcd", 4);
  void *r; pthread_join(t, &r);
  want("the reader's read", (long)r, 4);
  want("the byte in the new page", pg[100], 'a');
  want("the last byte in the new page", pg[103], 'd');
  return bad;
}
