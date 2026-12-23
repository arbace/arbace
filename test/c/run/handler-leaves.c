/* ci-run verdict: exit 0. A handler that a wait's end runs leaves by siglongjmp, or by exit: the classic timeout of a pause, a read, an
   open. Before crt-fifo-1223 ci ended with an internal error (status 70): the handler ran at the system call's end, outside what carries
   its longjmp or exit through crt. Checks itself. */
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <setjmp.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <unistd.h>

#define F "ci-handler-leaves.tmp"
static sigjmp_buf j;
static int bad;
#define CK(x) ((x) ? (void)0 : (void)(printf("line %d: %s (errno %d)\n", __LINE__, #x, errno), bad++))
static void leaves(int s) { siglongjmp(j, s); }
static void ends(int s) {
  unlink(F);
  exit(bad ? 1 : 0);
}
static void soon(void) {
  struct itimerval t = {{0, 0}, {0, 20000}};
  setitimer(ITIMER_REAL, &t, 0);
}
static int waits(int how) {
  int p[2], r;
  char c;
  if (pipe(p)) return 0;
  if ((r = sigsetjmp(j, 1)) == 0) {
    soon();
    if (how == 0) pause();
    if (how == 1) read(p[0], &c, 1);
    if (how == 2) open(F, O_RDONLY);
    if (how == 3) open(F, O_WRONLY);
    if (how == 4) usleep(5000000);
    r = -1;
  }
  close(p[0]), close(p[1]);
  return r;
}
static void *thread(void *a) {
  while (1) pause();
}

int main(void) {
  sigset_t u;
  pthread_t t;
  signal(SIGALRM, leaves);
  mkfifo(F, 0600);
  for (int i = 0; i < 5; i++) {
    CK(waits(i) == SIGALRM);
    sigprocmask(SIG_BLOCK, 0, &u); /* siglongjmp gives the mask back */
    CK(!sigismember(&u, SIGALRM));
  }
  CK(open(F, O_WRONLY | O_NONBLOCK) == -1 && errno == ENXIO); /* no reader left by the open that ended so */
  pthread_create(&t, 0, thread, 0);
  sigemptyset(&u), sigaddset(&u, SIGALRM);
  for (int i = 0; i < 5; i++) { /* with a second thread, which blocks nothing: the main thread takes it (kernel/signal.c) */
    CK(waits(i) == SIGALRM);
  }
  signal(SIGALRM, ends);
  soon();
  pause();
  return 2;
}
