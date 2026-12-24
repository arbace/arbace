/* ci-run verdict: exit 0. A program run by another, itself: it has the descriptors that were left open, by their numbers, their places and their
   flags, its standard error one open for both, which it reads; and what it writes to a pipe is there at once for one who reads it and answers. Before crt-spawn-1224 ci's program had none above 2,
   and its writes to 1 were kept back till its end, so the two waited for each other; a pipe with no reader ended it by Go's SIGPIPE or
   not at all. gcc 15.2 passes it on x86-64 Linux 7.3.9 (2026-12-24). Checks itself. */
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <signal.h>
#include <spawn.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>
#define F "ci-kept.tmp"
extern char **environ;
static int bad;
#define CK(x) ((x) ? (void)0 : (void)(fprintf(stderr, "line %d: %s (errno %d)\n", __LINE__, #x, errno), bad++))

static int child(char *self) {
  char b[8] = "";
  struct stat st;
  CK(fcntl(39, F_GETFL) == (O_RDWR | O_APPEND | O_LARGEFILE) || fcntl(39, F_GETFL) == (O_RDWR | O_APPEND | 0100000)), CK(!(fcntl(39, F_GETFD) & FD_CLOEXEC));
  CK(lseek(39, 0, SEEK_CUR) == 3), CK(write(39, "de", 2) == 2);
  CK(!fstat(40, &st) && S_ISDIR(st.st_mode)), CK(openat(40, F, O_RDONLY) >= 3), CK(fcntl(40, F_GETFL) & O_DIRECTORY);
  CK(fcntl(41, F_GETFD) == -1 && errno == EBADF);
  CK(write(42, "x", 1) == 1);
  CK(write(1, "ask\n", 4) == 4), CK(read(0, b, 8) == 4 && !memcmp(b, "yes\n", 4));
  int s, p;
  char *a[] = {self, "child", "of the child", 0};
  CK(!fcntl(39, F_SETFD, FD_CLOEXEC)), close(40), CK(!posix_spawn(&p, self, 0, 0, a, environ)), CK(waitpid(p, &s, 0) == p && !s);
  /* its own streams: a pipe is one, a file has its size and places, and a close is seen at the other end */
  CK(!fstat(0, &st) && S_ISFIFO(st.st_mode)), CK(!fstat(2, &st) && S_ISREG(st.st_mode) && st.st_size == 5), CK(lseek(2, 1, SEEK_SET) == 1 && read(2, b, 1) == 1 && *b == 'b');
  CK(lseek(2, 0, SEEK_END) == 5), CK(!close(0)), CK(read(38, b, 1) == 1), signal(SIGPIPE, SIG_IGN), CK(fcntl(2, F_GETFL) == (O_RDWR | O_APPEND | 0100000)), CK(pread(2, b, 2, 0) == 2 && !memcmp(b, "ab", 2)), CK(write(1, "more", 4) == -1 && errno == EPIPE);
  return bad != 0;
}

int main(int n, char **v) {
  if (n > 2) return !(fcntl(39, F_GETFD) == -1 && fcntl(40, F_GETFD) == -1 && fcntl(41, F_GETFD) == -1 && fcntl(42, F_GETFD) == 0);
  if (n > 1) return child(v[0]);
  int in[2], out[2], other[2], go[2], s, p, fd = open(F, O_RDWR | O_CREAT | O_TRUNC | O_APPEND, 0600), d = open(".", O_RDONLY | O_DIRECTORY);
  char *a[] = {v[0], "child", 0}, b[8] = "";
  posix_spawn_file_actions_t f;
  CK(write(fd, "abc", 3) == 3), pipe2(in, O_CLOEXEC), pipe2(out, O_CLOEXEC), pipe2(other, O_CLOEXEC), pipe2(go, O_CLOEXEC), dup3(fd, 41, O_CLOEXEC);
  posix_spawn_file_actions_init(&f), posix_spawn_file_actions_adddup2(&f, in[0], 0), posix_spawn_file_actions_adddup2(&f, out[1], 1), posix_spawn_file_actions_adddup2(&f, fd, 2);
  posix_spawn_file_actions_adddup2(&f, fd, 39), posix_spawn_file_actions_adddup2(&f, d, 40), posix_spawn_file_actions_adddup2(&f, other[1], 42), posix_spawn_file_actions_adddup2(&f, go[0], 38);
  CK(!posix_spawn(&p, v[0], &f, 0, a, environ)), close(in[0]), close(out[1]), close(other[1]);
  struct pollfd q = {out[0], POLLIN, 0};
  CK(poll(&q, 1, 20000) == 1), CK((q.revents & POLLIN) && read(out[0], b, 8) == 4 && !memcmp(b, "ask\n", 4)), close(out[0]);
  CK(write(in[1], "yes\n", 4) == 4), CK(poll(&(struct pollfd){in[1], 0, 0}, 1, 20000) == 1), CK(write(go[1], "g", 1) == 1), close(in[1]), CK(waitpid(p, &s, 0) == p && WIFEXITED(s) && WEXITSTATUS(s) == 0);
  CK(read(other[0], b, 8) == 1 && b[0] == 'x'), CK(pread(fd, b, 8, 0) == 5 && !memcmp(b, "abcde", 5)), CK(lseek(fd, 0, SEEK_CUR) == 5);
  if (bad) { /* the child's own words are in the file, its standard error */
    char t[4096];
    ssize_t k = pread(fd, t, sizeof t, 0);
    if (k > 0) write(2, t, k);
  }
  return unlink(F), bad != 0;
}
