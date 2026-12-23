/* ci-run verdict: exit 0. A thread whose stack (pthread_attr_setstack) is two adjacent mappings, 128 KiB each, its frames
   going on from the upper into the lower: Linux runs it as one stack. ci took a frame below the upper mapping's base for a
   stack overflow, a SIGSEGV (ci/thread.ae: the thread's lowest address its stack top's slab's base); crt's Mem.StackLo walks
   down the adjacent writable slabs. A find of row 53's round. Checks itself (gcc's run on x86-64 to confirm). */
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <pthread.h>
#include <sys/mman.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static char *lower, *upper;
static volatile int reached;
static long deep(int n) { /* about 1 KiB a frame */
  volatile char buf[1024];
  memset((char *)buf, n, sizeof buf);
  if ((uintptr_t)buf < (uintptr_t)upper) reached = 1;
  long s = n ? deep(n - 1) : 0;
  return s + buf[n % 1024];
}
static void *run(void *a) { (void)a; return (void *)deep(160); }
int main(void) {
  lower = mmap(0, 2 * 131072, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  upper = mmap(lower + 131072, 131072, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0);
  want("two mappings", upper == lower + 131072, 1);
  pthread_attr_t at; pthread_attr_init(&at);
  want("setstack", pthread_attr_setstack(&at, lower, 2 * 131072), 0);
  pthread_t t; void *r;
  want("create", pthread_create(&t, &at, run, 0), 0);
  want("join", pthread_join(t, &r), 0);
  long want_sum = 0; for (int n = 0; n <= 160; n++) want_sum += (char)n;
  want("its sum", (long)r, want_sum);
  want("its frames reached the lower mapping", reached, 1);
  return bad;
}
