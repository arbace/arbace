/* ci-run verdict: exit 0. O_NONBLOCK is one flag of the open file description, which a child process shares, as Linux keeps it:
   a pipe whose write end a child holds (posix_spawn of cat) read with O_NONBLOCK answers -1 EAGAIN at once; flock on a pipe,
   then a read with O_NONBLOCK, the same; a child's cat that reads a blocking pipe while the parent waits 300 ms before it
   writes gets its bytes, no EAGAIN; the parent's O_NONBLOCK on the pipe a child's cat reads is the child's too (cat's read
   EAGAIN, its status 1), set after the child's start (fcntl's F_SETFL, ioctl's FIONBIO: the review of b291726ef9's h4) or
   before it (pipe2). crt took a host descriptor by Go's Fd (a child's start, flock, fcntl's locks, mmap), which made the host's
   description blocking for good: the read waited for the child's end, or forever (the review of b0cac56b92, F4); and the
   program's flag was never the host's. Runs /bin/sleep, /bin/cat and /bin/sh. Checks itself (gcc's run on x86-64 to confirm).
   */
#define _GNU_SOURCE
#include <stdio.h>
#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <signal.h>
#include <spawn.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/file.h>
#include <sys/ioctl.h>
#include <sys/wait.h>
extern char **environ;
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static long long ms(void) {
  struct timespec t;
  clock_gettime(CLOCK_MONOTONIC, &t);
  return t.tv_sec * 1000LL + t.tv_nsec / 1000000;
}
/* the child's output on r[0] until its end, or 3 s; its length, the child killed at the 3 s */
static int drain(int fd, char *out, int cap, pid_t pid) {
  int n = 0;
  long long t0 = ms();
  for (;;) {
    long long left = 3000 - (ms() - t0);
    struct pollfd f = {fd, POLLIN, 0};
    if (left <= 0 || poll(&f, 1, (int)left) <= 0) { kill(pid, SIGKILL); return -1; }
    long k = read(fd, out + n, cap - 1 - n);
    if (k <= 0) break;
    n += k;
  }
  out[n] = 0;
  return n;
}
int main(void) {
  int p[2], q[2], r[2], st;
  char b[64], out[512];
  pid_t pid;

  /* the child holds the write end until h is closed, however slow the host (a sleep of 1 s had ended before the read on a
     loaded one: crt-wait-forever-1224) */
  int h[2];
  pipe(p);
  pipe2(h, O_CLOEXEC);
  posix_spawn_file_actions_t ha;
  posix_spawn_file_actions_init(&ha);
  posix_spawn_file_actions_adddup2(&ha, h[0], 0);
  char *hc[] = {"cat", 0};
  want("spawn cat, the pipe's write end inherited", posix_spawn(&pid, "/bin/cat", &ha, 0, hc, environ), 0);
  posix_spawn_file_actions_destroy(&ha);
  close(h[0]);
  close(p[1]);
  fcntl(p[0], F_SETFL, O_NONBLOCK);
  errno = 0;
  long k = read(p[0], b, 4);
  want("its read with O_NONBLOCK: EAGAIN", k == -1 && errno == EAGAIN, 1);
  want("the child still there", waitpid(pid, &st, WNOHANG), 0);
  close(h[1]);
  waitpid(pid, &st, 0);
  want("then end of file", read(p[0], b, 4), 0);
  close(p[0]);

  pipe(q);
  want("flock on a pipe", flock(q[0], LOCK_SH), 0);
  fcntl(q[0], F_SETFL, O_NONBLOCK);
  errno = 0;
  k = read(q[0], b, 4);
  want("then a read with O_NONBLOCK: EAGAIN", k == -1 && errno == EAGAIN, 1);
  close(q[0]);
  close(q[1]);

  pipe(p);
  pipe(r);
  posix_spawn_file_actions_t fa;
  posix_spawn_file_actions_init(&fa);
  posix_spawn_file_actions_adddup2(&fa, p[0], 0);
  posix_spawn_file_actions_adddup2(&fa, r[1], 1);
  posix_spawn_file_actions_addclose(&fa, p[1]);
  posix_spawn_file_actions_addclose(&fa, r[0]);
  char *ca[] = {"cat", 0};
  want("spawn cat on a blocking pipe", posix_spawn(&pid, "/bin/cat", &fa, 0, ca, environ), 0);
  posix_spawn_file_actions_destroy(&fa);
  close(p[0]);
  close(r[1]);
  usleep(300000);
  write(p[1], "hello", 5);
  close(p[1]);
  int n = drain(r[0], out, sizeof out, pid);
  want("cat's bytes, no EAGAIN", n == 5 && memcmp(out, "hello", 5) == 0, 1);
  waitpid(pid, &st, 0);
  want("cat's status", WIFEXITED(st) ? WEXITSTATUS(st) : 100 + st, 0);
  close(r[0]);

  pipe(p);
  pipe(r);
  posix_spawn_file_actions_init(&fa);
  posix_spawn_file_actions_adddup2(&fa, p[0], 0);
  posix_spawn_file_actions_adddup2(&fa, r[1], 1);
  posix_spawn_file_actions_adddup2(&fa, r[1], 2);
  posix_spawn_file_actions_addclose(&fa, p[1]);
  posix_spawn_file_actions_addclose(&fa, r[0]);
  char *sh[] = {"sh", "-c", "sleep 0.3; cat; echo \"cat $?\"", 0};
  want("spawn sh with cat", posix_spawn(&pid, "/bin/sh", &fa, 0, sh, environ), 0);
  posix_spawn_file_actions_destroy(&fa);
  close(r[1]);
  want("O_NONBLOCK on the pipe the child reads", fcntl(p[0], F_SETFL, fcntl(p[0], F_GETFL) | O_NONBLOCK), 0);
  n = drain(r[0], out, sizeof out, pid);
  want("the child's cat ended (its read EAGAIN)", n > 0 && strstr(out, "cat 1\n") != 0, 1);
  waitpid(pid, &st, 0);
  close(p[0]);
  close(p[1]);
  close(r[0]);

  pipe(p);
  pipe(r);
  posix_spawn_file_actions_init(&fa);
  posix_spawn_file_actions_adddup2(&fa, p[0], 0);
  posix_spawn_file_actions_adddup2(&fa, r[1], 1);
  posix_spawn_file_actions_adddup2(&fa, r[1], 2);
  posix_spawn_file_actions_addclose(&fa, p[1]);
  posix_spawn_file_actions_addclose(&fa, r[0]);
  want("spawn sh with cat again", posix_spawn(&pid, "/bin/sh", &fa, 0, sh, environ), 0);
  posix_spawn_file_actions_destroy(&fa);
  close(r[1]);
  int one = 1;
  want("FIONBIO 1 on the pipe the child reads", ioctl(p[0], FIONBIO, &one), 0);
  n = drain(r[0], out, sizeof out, pid);
  want("the child's cat ended by FIONBIO's flag (its read EAGAIN)", n > 0 && strstr(out, "cat 1\n") != 0, 1);
  waitpid(pid, &st, 0);
  close(p[0]);
  close(p[1]);
  close(r[0]);

  pipe2(p, O_NONBLOCK);
  pipe(r);
  posix_spawn_file_actions_init(&fa);
  posix_spawn_file_actions_adddup2(&fa, p[0], 0);
  posix_spawn_file_actions_adddup2(&fa, r[1], 1);
  posix_spawn_file_actions_adddup2(&fa, r[1], 2);
  posix_spawn_file_actions_addclose(&fa, p[1]);
  posix_spawn_file_actions_addclose(&fa, r[0]);
  char *sh2[] = {"sh", "-c", "cat; echo \"cat $?\"", 0};
  want("spawn sh with cat on a pipe2(O_NONBLOCK)", posix_spawn(&pid, "/bin/sh", &fa, 0, sh2, environ), 0);
  posix_spawn_file_actions_destroy(&fa);
  close(r[1]);
  n = drain(r[0], out, sizeof out, pid);
  want("the child's cat inherits O_NONBLOCK (its read EAGAIN)", n > 0 && strstr(out, "cat 1\n") != 0, 1);
  waitpid(pid, &st, 0);
  close(p[0]);
  close(p[1]);
  close(r[0]);
  return bad;
}
