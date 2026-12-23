/* ci-run verdict: exit 0. Threads that wait for any child (waitpid(-1)): each child's end is one thread's, and a thread left with
   no child to wait for has ECHILD. Linux 7.3.9 so; before crt-silent-1223's review ci woke the first waiter alone and the other
   never ended. Checks itself. */
#include <errno.h>
#include <pthread.h>
#include <spawn.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

static void *any(void *r) {
  int st;
  pid_t p = waitpid(-1, &st, 0);
  *(long *)r = p > 0 ? (long)p << 8 | WEXITSTATUS(st) : -errno;
  return 0;
}

int main(void) {
  for (int kids = 1; kids <= 2; kids++) {
    char *const v[] = {"sh", "-c", "sleep 0.2; exit 3", 0};
    pid_t p[2] = {0, 0};
    pthread_t t[3];
    long r[3];
    int none = 0, seen = 0;
    for (int i = 0; i < kids; i++)
      if (posix_spawn(&p[i], "/bin/sh", 0, 0, v, 0)) return 1;
    for (int i = 0; i < 3; i++)
      if (pthread_create(&t[i], 0, any, &r[i])) return 2;
    for (int i = 0; i < 3; i++) {
      pthread_join(t[i], 0);
      if (r[i] == -ECHILD) none++;
      for (int k = 0; k < kids; k++) seen += r[i] == ((long)p[k] << 8 | 3);
    }
    if (seen != kids || none != 3 - kids) return printf("%d children: %d taken, %d without\n", kids, seen, none), 3;
  }
  return 0;
}
