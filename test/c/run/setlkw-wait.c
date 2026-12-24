/* ci-run verdict: exit 0. F_SETLKW waits for another process's lock as any wait: a signal's handler ends it with EINTR, or it is made again under
   SA_RESTART, and the other threads run, one of which ends the lock's holder. Before crt-silent-1224 ci's wait was the host's, every
   thread and every signal stopped until the lock came. The holder is the program again, which lets go after five seconds at the latest.
   gcc 15.2 passes it on x86-64 Linux 7.3.9 (2026-12-24). Checks itself. */
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <signal.h>
#include <spawn.h>
#include <stdio.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <unistd.h>
#define F "ci-setlkw.tmp"
extern char **environ;
static int bad, holder;
static volatile int rang;
#define CK(x) ((x) ? (void)0 : (void)(printf("line %d: %s (errno %d)\n", __LINE__, #x, errno), bad++))
static void on(int s) { rang++; }

static int lock(int fd, int cmd, int type) {
  struct flock k = {.l_type = type, .l_whence = SEEK_SET, .l_start = 2, .l_len = 1};
  return fcntl(fd, cmd, &k);
}
static double now(void) {
  struct timeval t;
  gettimeofday(&t, 0);
  return t.tv_sec + t.tv_usec / 1e6;
}
static void hold(char *me) {
  char *a[] = {me, "hold", 0}, c;
  int p[2];
  posix_spawn_file_actions_t f;
  pipe2(p, O_CLOEXEC), posix_spawn_file_actions_init(&f), posix_spawn_file_actions_adddup2(&f, p[1], 2);
  CK(!posix_spawn(&holder, me, &f, 0, a, environ)), close(p[1]), CK(read(p[0], &c, 1) == 1 && c == 'h'), close(p[0]);
}
static void *ends(void *a) { return usleep(200000), kill(holder, SIGKILL), (void *)0; }

int main(int n, char **v) {
  int fd = open(F, O_RDWR | O_CREAT, 0600), s;
  if (n > 1) return lock(fd, F_SETLK, F_WRLCK) || write(2, "h", 1) != 1 || sleep(5);
  double t;
  pthread_t th;
  hold(v[0]), t = now(), errno = 0;
  CK(lock(fd, F_SETLK, F_WRLCK) == -1 && (errno == EAGAIN || errno == EACCES));
  struct sigaction a = {.sa_handler = on};
  sigaction(SIGALRM, &a, 0), ualarm(200000, 0), errno = 0;
  CK(lock(fd, F_SETLKW, F_WRLCK) == -1 && errno == EINTR), CK(rang == 1);
  a.sa_flags = SA_RESTART, sigaction(SIGALRM, &a, 0), ualarm(100000, 0);
  pthread_create(&th, 0, ends, 0);
  CK(lock(fd, F_SETLKW, F_WRLCK) == 0), CK(rang == 2), CK(now() - t < 4);
  pthread_join(th, 0), CK(waitpid(holder, &s, 0) == holder && WIFSIGNALED(s) && WTERMSIG(s) == SIGKILL);
  CK(lock(fd, F_SETLK, F_UNLCK) == 0), close(fd), unlink(F);
  return bad != 0;
}
