/* ci-run verdict: exit 0. An aggregate assigned across two adjacent mappings, and a system call's zeroing of its output
   across them (the c-left-rows review's row 21, 3a: crt's Move and Fill, which musl's memcpy and memset never reach): a
   struct stored across the seam, one read from across it, a zeroed one assigned and one assigned to itself (ci's copy node,
   crt.Move); memmove across the seam in both directions of overlap, each against the same move inside one array (a struct
   move that overlaps but not exactly is undefined, 6.5.16.1p3: memmove is the defined one, the re-check's ruling); the
   timezone gettimeofday(2) writes across the seam (crt.Fill across adjacent mappings, the one path a program reaches: ci's
   zero node writes only a frame's or a static's object, each one mapping); and nanosleep(2)'s rem across the seam left as it
   was on a full sleep (Linux's hrtimer_nanosleep writes it only when interrupted; crt zeroed it: the c-left-rows re-check's
   LOW 1). Checks itself (gcc's run on x86-64 to confirm). */
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <sys/time.h>
#include <sys/mman.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
struct S { long a, b, c; };
int main(void) {
  char *p = mmap(0, 8192, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  mmap(p + 4096, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0);
  struct S s = {1, 2, 3}, *x = (struct S *)(p + 4084);
  *x = s;
  want("a struct stored across: its first", x->a, 1);
  want("its last, after the seam", x->c, 3);
  struct S y = *x;
  want("a struct read from across", y.a + y.b * 10 + y.c * 100, 321);
  *x = (struct S){0};
  want("a struct zeroed across (a zeroed literal assigned)", x->a | x->b | x->c, 0);
  *x = s;
  *x = *(volatile struct S *)x;
  want("a struct assigned to itself across (the exact overlap 6.5.16.1 allows)", x->a + x->b * 10 + x->c * 100, 321);
  char ref[32];
  for (int i = 0; i < 32; i++) ref[i] = p[4080 + i] = 'a' + i;
  memmove(p + 4090, p + 4086, 12); memmove(ref + 10, ref + 6, 12);
  want("memmove across, the destination after the source", memcmp(p + 4080, ref, 32), 0);
  for (int i = 0; i < 32; i++) ref[i] = p[4080 + i] = 'A' + i;
  memmove(p + 4086, p + 4090, 12); memmove(ref + 6, ref + 10, 12);
  want("memmove across, the destination before the source", memcmp(p + 4080, ref, 32), 0);
  struct timezone *tz = (struct timezone *)(p + 4092);
  memset(tz, 0x55, sizeof *tz);
  struct timeval tv;
  want("gettimeofday with its timezone across the seam", syscall(SYS_gettimeofday, &tv, tz), 0);
  want("the timezone written: minutes west", tz->tz_minuteswest, 0);
  want("the timezone written: dst", tz->tz_dsttime, 0);
  struct timespec req = {0, 1000}, *rem = (struct timespec *)(p + 4088);
  rem->tv_sec = 7; rem->tv_nsec = 9;
  want("nanosleep with rem across the seam", nanosleep(&req, rem), 0);
  want("its rem as it was", rem->tv_sec * 10 + rem->tv_nsec, 79);
  return bad;
}
