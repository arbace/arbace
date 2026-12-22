/* Threads and processes in a static executable (cr12-exe2-1222, doc/core/BACKEND-PILOT.md §29.2), through musl's pthreads and
   fork: a line a part, thr.out gcc 15.2.0's output. It has no atomic access of its own (--no-atomics): the unit would not
   mark one (P87). */
#define _GNU_SOURCE
#include <errno.h>
#include <pthread.h>
#include <semaphore.h>
#include <signal.h>
#include <spawn.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>
typedef unsigned long u64;
static void say(const char *tag, u64 v) {
  char b[64]; int k = 0;
  while (*tag) b[k++] = *tag++;
  b[k++] = ' ';
  for (int i = 60; i >= 0; i -= 4) b[k++] = "0123456789abcdef"[(v >> i) & 15];
  b[k++] = '\n';
  write(1, b, k);
}
static u64 h;
static void mix(u64 v) { h = (h ^ v) * 1099511628211ul; h ^= h >> 29; }
static _Thread_local int own = 41;
static _Thread_local struct { char c; long l[3]; } big = { 'x', { 5, 6, 7 } };
static pthread_mutex_t mu = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t cv = PTHREAD_COND_INITIALIZER;
static pthread_key_t key; static pthread_once_t once = PTHREAD_ONCE_INIT; static pthread_barrier_t bar;
static long counter, turn, destroyed; static int inits; static sem_t sem;
static void init(void) { inits++; }
static void destroy(void *p) { pthread_mutex_lock(&mu); destroyed += (long)p; pthread_mutex_unlock(&mu); }
static long deep(int n, double x, unsigned __int128 w) { char v[n + 1]; v[n] = n; return n ? deep(n - 1, x * 1.5, w * 3) + v[n] : (long)x + (long)(w >> 64); }
static void *body(void *p) {
  long id = (long)p, r = own * 1000 + big.c + big.l[2];
  own += id; big.l[1] = id; pthread_once(&once, init); pthread_setspecific(key, (void *)(id + 1));
  pthread_barrier_wait(&bar);
  for (int i = 0; i < 20000; i++) { pthread_mutex_lock(&mu); counter++; pthread_mutex_unlock(&mu); }
  for (int i = 0; i < 50; i++) r += deep(40, id + 1, (unsigned __int128)id << 60);
  pthread_mutex_lock(&mu); while (turn != id) pthread_cond_wait(&cv, &mu); turn++; pthread_cond_broadcast(&cv); pthread_mutex_unlock(&mu);
  return (void *)(r + own + big.l[1]);
}
static void *detached(void *p) { sem_post(&sem); return p; }
static void *leaver(void *p) { pthread_exit((void *)((long)p * 3)); }
static volatile int got; static pthread_t who;
static void handler(int s) { got = pthread_self() == who ? s : -1; sem_post(&sem); }
static void *waiter(void *p) { sigset_t m; who = pthread_self(); sem_post(&sem); while (!got) usleep(100); return (void *)(long)got; }
static void threads(void) {
  pthread_t t[8]; void *r;
  pthread_key_create(&key, destroy); pthread_barrier_init(&bar, 0, 8); sem_init(&sem, 0, 0);
  for (long i = 0; i < 8; i++) mix(pthread_create(&t[i], 0, body, (void *)i));
  for (int i = 0; i < 8; i++) { pthread_join(t[i], &r); mix((u64)r); }
  mix(counter); mix(inits); mix(destroyed); mix(own); mix(big.l[1]);
}
static void many(void) {
  void *r; pthread_t t; pthread_attr_t a; pthread_attr_init(&a); pthread_attr_setdetachstate(&a, PTHREAD_CREATE_DETACHED);
  for (long i = 0; i < 3000; i++) { if (pthread_create(&t, 0, leaver, (void *)i)) { mix(i); return; } pthread_join(t, &r); mix((u64)r); }
  for (long i = 0; i < 3000; i++) { if (pthread_create(&t, &a, detached, 0)) { mix(i); return; } sem_wait(&sem); }
  signal(SIGUSR1, handler); mix(pthread_create(&t, 0, waiter, 0)); sem_wait(&sem); mix(pthread_kill(t, SIGUSR1)); sem_wait(&sem); pthread_join(t, &r); mix((u64)r);
}
static int waited(pid_t p) { int s; while (waitpid(p, &s, 0) < 0 && errno == EINTR); return s; }
static void before(void) { mix(11); } static void after(void) { mix(12); }
static void processes(char *self) {
  int fd[2]; char b[8] = { 0 }; static int shared = 5; pid_t p;
  pthread_atfork(before, after, after); pipe(fd); own = 7;
  if ((p = fork()) == 0) { shared = own + 1; b[0] = shared; b[1] = getppid() != getpid(); void *r; pthread_t t; pthread_create(&t, 0, leaver, (void *)4L); pthread_join(t, &r); b[2] = (long)r; write(fd[1], b, 8); _exit(3); }
  mix(waited(p)); read(fd[0], b, 8); mix(b[0]); mix(b[1]); mix(b[2]); mix(shared);
  if ((p = fork()) == 0) { raise(SIGKILL); } mix(waited(p));
  if ((p = vfork()) == 0) { char *a[] = { self, "child", 0 }; execv("/proc/self/exe", a); _exit(9); } mix(waited(p));
  if ((p = vfork()) == 0) _exit(6); mix(waited(p));
  extern char **environ; char *a[] = { self, "child", 0 }; mix(posix_spawn(&p, "/proc/self/exe", 0, 0, a, environ)); mix(waited(p));
  mix(posix_spawn(&p, "/no/such/file", 0, 0, a, environ)); mix(own);
}
int main(int argc, char **argv) {
  if (argc > 1) return 23;
  h = 1; threads(); say("threads", h);
  h = 1; many(); say("many", h);
  h = 1; processes(argv[0]); say("processes", h);
  exit(30);
}
