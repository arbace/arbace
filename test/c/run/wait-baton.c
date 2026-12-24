/* ci-run verdict: exit 0. A thread computes while twenty others wait: in a poll, a read, a FIFO's open, each served after. Before
   crt-wait-1224 ci's waits slept with the scheduler's baton in hand, up to 5 ms each a turn, so that the computing thread, and the one
   that would end the waits, hardly ran (a hundred times as long). The bound is wide: ten times and a second. Checks itself. */
#include <fcntl.h>
#include <poll.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>
#define N 20
static int p[N][2], kind, bad;
static char dir[] = "wait-baton-XXXXXX", name[N][40];

static long now(void) {
  struct timespec t;
  clock_gettime(CLOCK_MONOTONIC, &t);
  return t.tv_sec * 1000 + t.tv_nsec / 1000000;
}
static long work(void) {
  long t = now();
  for (volatile int k = 0; k < 1000000; k++) ;
  return now() - t;
}
static void *waits(void *a) {
  long i = (long)a, fd = p[i][0];
  char c = 0;
  if (kind == 0) {
    struct pollfd q = {fd, POLLIN};
    if (poll(&q, 1, -1) != 1) return 0;
  }
  if (kind == 2) fd = open(name[i], O_RDONLY);
  if (read(fd, &c, 1) != 1) c = 0;
  if (kind == 2) close(fd);
  return (void *)(long)c;
}

int main(void) {
  static const char *what[] = {"poll", "read", "open"};
  long alone = work();
  if (!mkdtemp(dir)) return 2;
  for (int i = 0; i < N; i++) {
    sprintf(name[i], "%s/%d", dir, i);
    if (pipe(p[i]) || mkfifo(name[i], 0600)) return 2;
  }
  for (kind = 0; kind < 3; kind++) {
    pthread_t t[N];
    long beside, served, sum = 0;
    for (long i = 0; i < N; i++) pthread_create(&t[i], 0, waits, (void *)i);
    usleep(20000);
    beside = work(), served = now();
    for (int i = N - 1; i >= 0; i--) {
      int fd = kind == 2 ? open(name[i], O_WRONLY) : p[i][1];
      if (write(fd, "a", 1) != 1) bad = 1;
      if (kind == 2) close(fd);
    }
    for (int i = 0; i < N; i++) {
      void *v;
      pthread_join(t[i], &v), sum += (long)v;
    }
    served = now() - served;
    if (sum != N * 'a') printf("%s: %ld served, not %d\n", what[kind], sum / 'a', N), bad = 1;
    if (beside > 10 * alone + 1000) printf("%s: the work took %ld ms, alone %ld\n", what[kind], beside, alone), bad = 1;
    if (served > 1500) printf("%s: all served after %ld ms\n", what[kind], served), bad = 1;
  }
  for (int i = 0; i < N; i++) unlink(name[i]);
  rmdir(dir);
  return bad;
}
