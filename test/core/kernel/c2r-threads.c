/* Two threads, a mutex and a join on c2r's route (doc/core/SPEC.md §15.27, C2R-T-B2). The lowering renames pthread_create to its
   layer's cx$pthread_create (arbace.cpp.lower's runtime-renames), which c2r's judge's layer lacked: the Rust program ended 139,
   "cirun: fault: undefined function", where ci answers. Each worker adds under the mutex and tells whether it runs on a thread of
   its own; both are joined before anything is printed, so no race decides the line. gcc 15 -pthread and ci: 25150 200 400 1 1.
   Control driver-thread (the layer's routine called on the calling thread). Arbace's own, EPL-1.0. */
#include <pthread.h>
#include <stdio.h>
static pthread_mutex_t mu = PTHREAD_MUTEX_INITIALIZER;
static pthread_t main_id;
static long total;
static int own[2];
static void *work(void *arg)
{
  long n = (long)arg;
  own[n == 200] = !pthread_equal(pthread_self(), main_id);
  for (long i = 1; i <= n; i++) { pthread_mutex_lock(&mu); total += i; pthread_mutex_unlock(&mu); }
  return (void *)(n * 2);
}
int main(void)
{
  pthread_t a, b; void *ra, *rb;
  main_id = pthread_self();
  if (pthread_create(&a, 0, work, (void *)100L) != 0) return 3;
  if (pthread_create(&b, 0, work, (void *)200L) != 0) return 4;
  if (pthread_join(a, &ra) != 0 || pthread_join(b, &rb) != 0) return 5;
  printf("%ld %ld %ld %d %d\n", total, (long)ra, (long)rb, own[0], own[1]);
  return 0;
}
