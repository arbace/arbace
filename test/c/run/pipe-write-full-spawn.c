/* ci-run verdict: exit 0. A single-threaded program's blocking write across a fault into a full pipe, the pipe drained by
   another process (a posix_spawn child: dd reads 16 pages after 300 ms): the write waits for room as Linux's pipe_write does,
   then moves one whole page (4096) and stops at the fault; the pipe then holds those 4096 bytes. faultWrite's direct host
   write, where no other thread runs (the review of c9d8fdfc84, h3; pipe-write-full.c is threaded). Checks itself (gcc's run
   on x86-64 to confirm). */
#define _GNU_SOURCE
#include <stdio.h>
#include <errno.h>
#include <fcntl.h>
#include <spawn.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/wait.h>
extern char **environ;
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static long res(long r) { return r < 0 ? -errno : r; }
int main(void) {
  char *m = mmap(0, 3 * 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  munmap(m + 2 * 4096, 4096);
  char *src = m + 2 * 4096 - 4500;
  static char z[65536], b[65536];
  int p[2];
  want("pipe2", pipe2(p, O_CLOEXEC), 0);
  want("filled", res(write(p[1], z, sizeof z)), 65536);
  posix_spawn_file_actions_t fa; posix_spawn_file_actions_init(&fa);
  posix_spawn_file_actions_adddup2(&fa, p[0], 0);
  char *argv[] = {"sh", "-c", "sleep 0.3; dd bs=4096 count=16 of=/dev/null 2>/dev/null", 0};
  pid_t pid;
  want("spawn", posix_spawn(&pid, "/bin/sh", &fa, 0, argv, environ), 0);
  want("full pipe, write 5000", res(write(p[1], src, 5000)), 4096);
  int st = -1;
  want("the child", waitpid(pid, &st, 0) == pid && WIFEXITED(st) && WEXITSTATUS(st) == 0, 1);
  fcntl(p[0], F_SETFL, O_NONBLOCK);
  want("then", res(read(p[0], b, sizeof b)), 4096);
  return bad;
}
