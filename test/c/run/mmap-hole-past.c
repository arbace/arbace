/* ci-run verdict: exit 0. Holes past the end of crt's reservation for small mappings, and across it (the review of e6ee3280e3, F1).
   Mappings of 64 MiB and more are each by itself, so that a hole one of them leaves may lie beyond the 256 MiB the small ones come
   from: crt took it for a hole of the reservation's and died slicing past its bytes. */
#define _GNU_SOURCE
#include <stdio.h>
#include <sys/mman.h>
#define MAP(n) mmap(0, (n), 3, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0)
#define M (1ul << 20)
static int use(char *p, unsigned long n) {
  if (p == MAP_FAILED || p[0] || p[n - 1]) return 0;
  p[0] = 1; p[n - 1] = 2;
  return p[0] == 1 && p[n - 1] == 2;
}
int main(void) {
  char *a = MAP(4096), *b[6];
  if (!use(a, 4096)) return 1;
  for (int i = 0; i < 6; i++) if (!use(b[i] = MAP(70 * M), 70 * M)) return 2;
  munmap(b[4], 70 * M);                    /* past the end */
  if (!use(MAP(8192), 8192)) return 3;
  munmap(b[3], 70 * M);                    /* across it: 60 MiB is still a small one */
  if (!use(MAP(60 * M), 60 * M)) return 4;
  if (!use(MAP(8192), 8192)) return 5;
  munmap(b[0], 70 * M);                    /* before it */
  if (!use(MAP(60 * M), 60 * M)) return 6;
  if (a[0] != 1 || b[1][0] != 1 || b[1][70 * M - 1] != 2 || b[2][0] != 1 || b[5][70 * M - 1] != 2) return 7;
  puts("ok");
  return 0;
}
