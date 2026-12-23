/* ci-run verdict: exit 0. A thread whose stack (pthread_attr_setstack) is two adjacent mappings, 128 KiB each, its frames
   going on from the upper into the lower: Linux runs it as one stack; so too three adjacent mappings of 64 KiB, the frames
   reaching the lowest. ci took a frame below the upper mapping's base for a stack overflow, a SIGSEGV (ci/thread.ae: the
   thread's lowest address its stack top's slab's base); crt's Mem.StackLo walks down the adjacent slabs. A find of row 53's
   round; the three mappings the review of e2b2989a27's (s3). Checks itself (gcc's run on x86-64 to confirm). */
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <pthread.h>
#include <sys/mman.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static char *lower, *upper, *mark;
static volatile int reached;
static long deep(int n) { /* about 1 KiB a frame */
  volatile char buf[1024];
  memset((char *)buf, n, sizeof buf);
  if ((uintptr_t)buf < (uintptr_t)mark) reached = 1;
  long s = n ? deep(n - 1) : 0;
  return s + buf[n % 1024];
}
static void *run(void *a) { (void)a; return (void *)deep(160); }
int main(void) {
  lower = mmap(0, 2 * 131072, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  upper = mmap(lower + 131072, 131072, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0);
  want("two mappings", upper == lower + 131072, 1);
  mark = upper;
  pthread_attr_t at; pthread_attr_init(&at);
  want("setstack", pthread_attr_setstack(&at, lower, 2 * 131072), 0);
  pthread_t t; void *r;
  want("create", pthread_create(&t, &at, run, 0), 0);
  want("join", pthread_join(t, &r), 0);
  long want_sum = 0; for (int n = 0; n <= 160; n++) want_sum += (char)n;
  want("its sum", (long)r, want_sum);
  want("its frames reached the lower mapping", reached, 1);
  /* three adjacent mappings, 64 KiB each: the frames reach the lowest */
  char *b3 = mmap(0, 3 * 65536, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  char *m2 = mmap(b3 + 65536, 65536, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0);
  char *m3 = mmap(b3 + 131072, 65536, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0);
  want("three mappings", m2 == b3 + 65536 && m3 == b3 + 131072, 1);
  mark = b3 + 65536; reached = 0;
  pthread_attr_t a3; pthread_attr_init(&a3);
  want("setstack", pthread_attr_setstack(&a3, b3, 3 * 65536), 0);
  want("create", pthread_create(&t, &a3, run, 0), 0);
  want("join", pthread_join(t, &r), 0);
  want("its sum", (long)r, want_sum);
  want("its frames reached the lowest mapping", reached, 1);
  return bad;
}
