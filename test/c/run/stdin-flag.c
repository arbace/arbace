/* ci-run verdict: exit 0. O_NONBLOCK on standard input and on a pipe is the description's, which a child sees in its
   /proc/self/fdinfo/0: FIONBIO 1 on fd 0, a child (sh) reads 04000 in its flags; FIONBIO 0, the next child none, and a read of
   standard input its bytes (stdin-flag.stdin, "x\n": 2; main's run of the review's stdinflag.c on Linux, the input a pipe whose
   writer waits 2 s: 04000, 00, 2); the same with F_SETFL on a pipe the child has as its stdin. crt's off went through Go's Fd,
   which does nothing on a file Go never made non-blocking (the review of b291726ef9, F6: cirun's standard input stayed
   non-blocking, its own blocking read then EAGAIN); and crt's flag on a standard stream or a regular file never reached the
   host's. Runs /bin/sh and grep. Checks itself (gcc's run on x86-64 to confirm). */
#define _GNU_SOURCE
#include <stdio.h>
#include <errno.h>
#include <fcntl.h>
#include <spawn.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/wait.h>
extern char **environ;
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
/* a child's view of its fd 0's flags, O_NONBLOCK's bit (1, 0), -1 when it gave none; in: the child's stdin (-1: ours) */
static int childFlag(int in) {
  int r[2];
  pipe(r);
  posix_spawn_file_actions_t fa;
  posix_spawn_file_actions_init(&fa);
  if (in >= 0) posix_spawn_file_actions_adddup2(&fa, in, 0);
  posix_spawn_file_actions_adddup2(&fa, r[1], 1);
  posix_spawn_file_actions_addclose(&fa, r[0]);
  char *sh[] = {"sh", "-c", "grep flags /proc/self/fdinfo/0", 0};
  pid_t pid;
  int st;
  if (posix_spawn(&pid, "/bin/sh", &fa, 0, sh, environ) != 0) return -1;
  posix_spawn_file_actions_destroy(&fa);
  close(r[1]);
  char out[128] = {0};
  int n = 0;
  long k;
  while (n < 127 && (k = read(r[0], out + n, 127 - n)) > 0) n += k;
  close(r[0]);
  waitpid(pid, &st, 0);
  char *f = strstr(out, "flags:");
  if (!f) return -1;
  long fl = strtol(f + 6, 0, 8);
  return (fl & O_NONBLOCK) != 0;
}
int main(void) {
  int one = 1, zero = 0;
  want("FIONBIO 1 on standard input", ioctl(0, FIONBIO, &one), 0);
  want("the child's stdin O_NONBLOCK", childFlag(-1), 1);
  want("FIONBIO 0", ioctl(0, FIONBIO, &zero), 0);
  want("the next child's stdin blocking", childFlag(-1), 0);
  char b[8];
  want("read of stdin, the flag off", read(0, b, sizeof b), 2);
  int p[2];
  pipe(p);
  want("F_SETFL O_NONBLOCK on a pipe", fcntl(p[0], F_SETFL, fcntl(p[0], F_GETFL) | O_NONBLOCK), 0);
  want("the child's stdin, that pipe: O_NONBLOCK", childFlag(p[0]), 1);
  want("F_SETFL without it", fcntl(p[0], F_SETFL, fcntl(p[0], F_GETFL) & ~O_NONBLOCK), 0);
  want("the next child's: blocking", childFlag(p[0]), 0);
  close(p[0]);
  close(p[1]);
  return bad;
}
