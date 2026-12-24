/* ci-run verdict: exit 0. A call that waits keeps the open file it began with (Linux's fget): another thread closes its descriptor and opens
   another file on the number. A flock then takes the first file's lock, not the second's, a read the first pipe's bytes, a write goes on
   to its end. Its buffer is looked at after the wait: unmapped meanwhile, EFAULT. Before crt-wait-1224 ci's flock tried the host's number again, whoever's it had become. Checks itself. */
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/file.h>
#include <sys/mman.h>
#include <unistd.h>
#define BIG (1 << 20)
static int bad, fd;
static char big[BIG], buf[65536];

static void is(const char *what, long got, long want) {
  if (got != want) printf("%s: %ld, not %ld\n", what, got, want), bad = 1;
}
static void *locks(void *a) { return (void *)(long)(flock(fd, LOCK_EX) ? -errno : 0); }
static void *reads(void *a) {
  char c = 0;
  long r = read(fd, &c, 1);
  return (void *)(long)(r < 0 ? -errno : r ? c : 0);
}
static void *writes(void *a) {
  long r = write(fd, big, BIG);
  return (void *)(r < 0 ? -errno : r);
}
static char *page[2];
static volatile int first = -1;
static void *pair(void *a) {
  long i = (long)a, r = read(fd, page[i], 1);
  if (first < 0) first = i;
  return (void *)(r < 0 ? -errno : r);
}
static void begin(pthread_t *t, void *(*f)(void *), int in) {
  pthread_create(t, 0, f, 0), usleep(50000);
  close(fd), is("the number again", dup2(in, fd), fd), usleep(20000);
}

int main(void) {
  char x[] = "wait-closed-XXXXXX", y[] = "wait-closed-XXXXXX";
  int held = mkstemp(x), second = mkstemp(y), third = open(y, O_RDWR), p[2], q[2];
  long n = 0, r;
  pthread_t t;
  void *v;
  if (held < 0 || second < 0 || third < 0 || pipe(p) || pipe(q)) return 2;

  is("held", flock(held, LOCK_EX), 0), fd = open(x, O_RDWR);
  begin(&t, locks, second), flock(held, LOCK_UN), pthread_join(t, &v);
  is("flock", (long)v, 0), is("the second file is free", flock(third, LOCK_EX | LOCK_NB), 0);
  is("the first is, its open file gone", flock(held, LOCK_EX | LOCK_NB), 0), close(fd);

  fd = p[0], begin(&t, reads, q[0]), write(q[1], "q", 1), write(p[1], "p", 1), pthread_join(t, &v);
  is("read", (long)v, 'p'), is("the second pipe's byte is there", read(fd, buf, 1) == 1 && buf[0] == 'q', 1), close(fd), close(p[1]);

  if (pipe(p)) return 2;
  fd = p[1], begin(&t, writes, second);
  while ((r = read(p[0], buf, sizeof buf)) > 0) n += r;
  pthread_join(t, &v), is("write", (long)v, BIG), is("all read, then the end", n, BIG), is("nothing in the second file", lseek(fd, 0, SEEK_END), 0);

  pthread_t two[2];
  void *w[2];
  if (pipe(p)) return 2;
  fd = p[0];
  for (long i = 0; i < 2; i++) {
    page[i] = mmap(0, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    pthread_create(&two[i], 0, pair, (void *)i);
  }
  usleep(50000), write(p[1], "a", 1);
  while (first < 0) usleep(1000);
  usleep(20000), munmap(page[!first], 4096), write(p[1], "b", 1);
  pthread_join(two[0], &w[0]), pthread_join(two[1], &w[1]);
  is("one of two readers", (long)w[first], 1), is("the other, its buffer gone", (long)w[!first], -EFAULT);
  is("its byte is there still", read(fd, buf, 1) == 1 ? buf[0] : -1, 'b');
  unlink(x), unlink(y);
  return bad;
}
