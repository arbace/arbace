/* ci-run verdict: exit 0. Rust std's Command::output() on Linux, as its system calls go (the review of b0cac56b92's read2.c):
   pipe2(O_CLOEXEC) for stdout and stderr, posix_spawn with dup2 onto 1 and 2, then sys::pal::unix::pipe::read2: both set
   O_NONBLOCK, loop { poll(fds, 2, -1); read each until EAGAIN; a read of 0 closes that side }. The child (/bin/sh) sleeps 1 s,
   then writes to both. Under 20 polls, at least 1000 ms of wall time and processor time under a quarter of it (getrusage
   RUSAGE_SELF, CLOCK_MONOTONIC): Linux 2 polls and 0 ms; crt at b0cac56b92, whose poll answered every descriptor ready, spun
   (about 280,000 polls, 1364 ms of processor time in 1002 ms). Checks itself. */
#include <stdio.h>
#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <spawn.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/resource.h>
#include <sys/wait.h>
extern char **environ;
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static long now_ms(void) {
  struct timespec t;
  clock_gettime(CLOCK_MONOTONIC, &t);
  return t.tv_sec * 1000 + t.tv_nsec / 1000000;
}
static long cpu_ms(void) { struct rusage u; getrusage(RUSAGE_SELF, &u);
  return (u.ru_utime.tv_sec + u.ru_stime.tv_sec) * 1000 + (u.ru_utime.tv_usec + u.ru_stime.tv_usec) / 1000; }
int main(void) {
  int o[2], e[2]; pipe2(o, O_CLOEXEC); pipe2(e, O_CLOEXEC);
  posix_spawn_file_actions_t fa; posix_spawn_file_actions_init(&fa);
  posix_spawn_file_actions_adddup2(&fa, o[1], 1); posix_spawn_file_actions_adddup2(&fa, e[1], 2);
  char *argv[] = {"sh", "-c", "sleep 1; echo out; echo err >&2", 0};
  long w0 = now_ms(), c0 = cpu_ms();
  pid_t pid; int r = posix_spawn(&pid, "/bin/sh", &fa, 0, argv, environ);
  close(o[1]); close(e[1]);
  fcntl(o[0], F_SETFL, O_NONBLOCK); fcntl(e[0], F_SETFL, O_NONBLOCK);
  char ob[64] = {0}, eb[64] = {0}; int on = 0, en = 0; long polls = 0;
  struct pollfd f[2] = {{o[0], POLLIN, 0}, {e[0], POLLIN, 0}};
  while (f[0].fd >= 0 || f[1].fd >= 0) {
    if (poll(f, 2, -1) < 0 && errno != EINTR) { printf("poll failed %d\n", errno); return 1; }
    polls++;
    for (int i = 0; i < 2; i++) {
      if (f[i].fd < 0 || !f[i].revents) continue;
      char *b = i ? eb : ob; int *n = i ? &en : &on;
      for (;;) { long k = read(f[i].fd, b + *n, 63 - *n);
        if (k > 0) { *n += k; continue; }
        if (k == 0) { close(f[i].fd); f[i].fd = -1; }
        break; }
    }
  }
  int st; waitpid(pid, &st, 0);
  long wall = now_ms() - w0, cpu = cpu_ms() - c0;
  want("spawn", r, 0);
  want("its status", WIFEXITED(st) ? WEXITSTATUS(st) : 100 + st, 0);
  want("stdout \"out\"", strcmp(ob, "out\n"), 0);
  want("stderr \"err\"", strcmp(eb, "err\n"), 0);
  want("polls under 20", polls < 20, 1);
  want("wall at least 1000 ms", wall >= 1000, 1);
  want("processor time under a quarter of the wall", cpu * 4 < wall, 1);
  fprintf(stderr, "wall %ld ms, cpu %ld ms, polls %ld\n", wall, cpu, polls);
  return bad;
}
