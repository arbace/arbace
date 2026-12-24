/* ci-run verdict: exit 0. mkfifo and mknod, and a FIFO's open as Linux's fifo_open: a reader waits for a writer and a writer for a reader, the
   other end another thread's or another process's; O_NONBLOCK's answers; a signal ends the wait. Before crt-fifo-1223 crt had no mknod
   (ENOSYS), and an open waited on the host with every other thread stopped, so two threads that opened the two ends never met, and
   O_NONBLOCK waited too. mknod of a device is left out: it is EPERM or done by who runs it. Checks itself. */
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <pthread.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/sysmacros.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <unistd.h>

#define F "ci-fifo-open.tmp"
#define G "ci-fifo-open2.tmp"
static int bad;
#define CK(x) ((x) ? (void)0 : (void)(printf("line %d: %s (errno %d)\n", __LINE__, #x, errno), bad++))
#define NO(e, x) (errno = 0, CK((x) == -1 && errno == (e)))
static void ms(int n) { usleep(n * 1000); }

static volatile int step, ran;
static void on(int s) { ran++; }

static void *writes(void *a) { /* opens after the reader waits */
  ms(20);
  int fd = open(F, O_WRONLY);
  CK(fd >= 0 && write(fd, "ab", 2) == 2);
  close(fd);
  return 0;
}
static void *reads(void *a) {
  char b[4];
  ms(20);
  int fd = open(a, O_RDONLY);
  CK(fd >= 0 && read(fd, b, 4) == 2 && !memcmp(b, "cd", 2) && read(fd, b, 4) == 0);
  close(fd);
  return 0;
}
static void *renames(void *a) {
  ms(20);
  CK(rename(F, G) == 0);
  ms(20);
  return reads(G);
}
static void *opens(void *a) { /* a writer that comes and goes, nothing written */
  ms(20);
  close(open(F, O_WRONLY));
  return 0;
}
static void *holds(void *a) { /* one that stays, nothing written yet */
  int fd = open(F, O_WRONLY);
  while (!step) ms(1);
  CK(write(fd, "e", 1) == 1);
  close(fd);
  return 0;
}
static void alarm_in(int n, int every) {
  struct itimerval t = {{0, every * 1000}, {0, n * 1000}};
  setitimer(ITIMER_REAL, &t, 0);
}
static void handler(int flags) {
  struct sigaction a = {.sa_handler = on, .sa_flags = flags};
  sigaction(SIGALRM, &a, 0);
  ran = 0;
}

int main(void) {
  struct stat s;
  pthread_t t;
  char b[8];
  int r, w;
  unlink(F), unlink(G);

  /* the files */
  umask(027);
  CK(mkfifo(F, 0666) == 0 && lstat(F, &s) == 0 && s.st_mode == (S_IFIFO | 0640));
  NO(EEXIST, mkfifo(F, 0600));
  NO(ENOENT, mkfifo("ci-fifo-none.tmp/f", 0600));
  NO(ENOENT, mkfifo("", 0600));
  NO(EPERM, mknod(G, S_IFDIR | 0700, 0));
  NO(EINVAL, mknod(G, 0030000 | 0600, 0));
  NO(EBADF, mknodat(-5, G, S_IFIFO | 0600, 0));
  NO(EEXIST, mknod(F, S_IFCHR | 0600, makedev(1, 3)));
  CK(mknod(G, 0604, 0) == 0 && lstat(G, &s) == 0 && s.st_mode == (S_IFREG | 0600) && s.st_size == 0 && unlink(G) == 0);
  CK(mknodat(AT_FDCWD, G, S_IFSOCK | 0600, 0) == 0 && lstat(G, &s) == 0 && S_ISSOCK(s.st_mode) && unlink(G) == 0);

  /* O_NONBLOCK, and O_RDWR */
  NO(ENXIO, open(F, O_WRONLY | O_NONBLOCK));
  NO(EEXIST, open(F, O_RDONLY | O_CREAT | O_EXCL, 0600));
  NO(ENOTDIR, open(F, O_RDONLY | O_DIRECTORY));
  CK((r = open(F, O_RDONLY | O_NONBLOCK)) >= 0 && fcntl(r, F_GETFL) == (O_RDONLY | O_NONBLOCK | O_LARGEFILE | 0100000));
  CK(read(r, b, 8) == 0);
  CK((w = open(F, O_WRONLY | O_NONBLOCK | O_TRUNC)) >= 0);
  NO(EAGAIN, read(r, b, 8));
  CK(write(w, "xyz", 3) == 3 && read(r, b, 2) == 2 && close(w) == 0 && read(r, b, 8) == 1 && b[0] == 'z' && read(r, b, 8) == 0);
  close(r);
  NO(ENXIO, open(F, O_WRONLY | O_NONBLOCK));
  CK((r = open(F, O_RDWR)) >= 0 && write(r, "q", 1) == 1 && read(r, b, 8) == 1 && close(r) == 0);

  /* two threads, each end first */
  pthread_create(&t, 0, writes, 0);
  CK((r = open(F, O_RDONLY)) >= 0 && fcntl(r, F_GETFL) == (O_RDONLY | 0100000) && read(r, b, 8) == 2 && !memcmp(b, "ab", 2) && read(r, b, 8) == 0);
  close(r), pthread_join(t, 0);
  pthread_create(&t, 0, reads, F);
  CK((w = open(F, O_WRONLY | O_CREAT, 0600)) >= 0 && write(w, "cd", 2) == 2);
  close(w), pthread_join(t, 0);
  pthread_create(&t, 0, opens, 0);
  CK((r = open(F, O_RDONLY)) >= 0 && read(r, b, 8) == 0);
  close(r), pthread_join(t, 0);
  pthread_create(&t, 0, holds, 0);
  CK((r = open(F, O_RDONLY)) >= 0);
  struct pollfd p = {r, POLLIN};
  CK(poll(&p, 1, 0) == 0);
  step = 1;
  CK(read(r, b, 8) == 1 && b[0] == 'e');
  close(r), pthread_join(t, 0);

  /* the FIFO a writer waits on is the file, not its name, and none is made in its place */
  pthread_create(&t, 0, renames, 0);
  CK((w = open(F, O_WRONLY | O_CREAT, 0600)) >= 0 && write(w, "cd", 2) == 2);
  close(w), pthread_join(t, 0);
  NO(ENOENT, lstat(F, &s));
  CK(rename(G, F) == 0 && lstat(F, &s) == 0 && S_ISFIFO(s.st_mode));

  /* another process */
  CK(system("(sleep 0.02; echo hi > " F ") &") == 0);
  CK((r = open(F, O_RDONLY)) >= 0 && read(r, b, 8) == 3 && !memcmp(b, "hi\n", 3));
  close(r);
  CK(system("(sleep 0.02; read x < " F "; test \"$x\" = yo && : > " G ") &") == 0);
  CK((w = open(F, O_WRONLY)) >= 0 && write(w, "yo\n", 3) == 3);
  close(w);
  for (int i = 0; i < 2000 && access(G, F_OK); i++) ms(1);
  CK(unlink(G) == 0);

  /* a signal ends the wait, and no end is left open */
  handler(0), alarm_in(20, 0);
  NO(EINTR, open(F, O_RDONLY));
  CK(ran == 1);
  NO(ENXIO, open(F, O_WRONLY | O_NONBLOCK));
  handler(0), alarm_in(20, 0);
  NO(EINTR, open(F, O_WRONLY));
  CK(ran == 1);
  CK((r = open(F, O_RDONLY | O_NONBLOCK)) >= 0 && read(r, b, 8) == 0 && close(r) == 0);
  handler(SA_RESTART), alarm_in(5, 0);
  pthread_create(&t, 0, writes, 0);
  CK((r = open(F, O_RDONLY)) >= 0 && read(r, b, 8) == 2);
  CK(ran == 1);
  close(r), pthread_join(t, 0);

  unlink(F);
  return bad != 0;
}
