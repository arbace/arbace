/* ci-run verdict: exit 0. An aggregate assigned across two adjacent mappings, and a system call's zeroing of its output
   across them (the c-left-rows review's row 21, 3a: crt's Move and Fill, which musl's memcpy and memset never reach): a
   struct stored across the seam, one read from across it, a zeroed one assigned and one assigned to itself (ci's copy node,
   crt.Move), and nanosleep(2)'s rem across the seam (crt zeroes it, crt.Fill; Linux leaves it on a full sleep and answers
   0). A struct move that overlaps but not exactly is undefined (6.5.16.1p3), so no row judges Move's direction. Checks
   itself (gcc's run on x86-64 to confirm). */
#include <stdio.h>
#include <string.h>
#include <time.h>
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
  struct timespec req = {0, 1000};
  want("nanosleep with rem across the seam", nanosleep(&req, (struct timespec *)(p + 4088)), 0);
  return bad;
}
