/* ci-run verdict: exit 0. getrandom(2) of 200 KiB into a buffer across two adjacent mappings: crt fills a run across a seam
   through a buffer of 64 KiB a turn, turn after turn while each turn comes back whole (SPEC §12.1, read, pread and
   getrandom alike); the call answers the whole count and every 4 KiB of the buffer, on both sides of the seam and past the
   first turn, holds the bytes it wrote, as on Linux. The c-left-rows round 3's gap: no row ran the loop twice (a mutant
   stopping after one turn answered 65536). getrandom, not a file, so that the row writes nothing. Checks itself (gcc's run
   on x86-64 to confirm). */
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/random.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
int main(void) {
  char *p = mmap(0, 2 * 262144, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  want("two mappings", mmap(p + 262144, 262144, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0)
       == p + 262144, 1);
  char *b = p + 262144 - 102400;
  memset(b, 0, 204800);
  want("getrandom across the seam: the whole count", getrandom(b, 204800, 0), 204800);
  int empty = 0;
  for (int i = 0; i < 204800; i += 4096) {
    int any = 0;
    for (int j = 0; j < 4096; j++) any |= b[i + j];
    if (!any) { printf("BAD 4 KiB at %d left zero\n", i); empty++; }
  }
  want("4 KiB blocks left zero", empty, 0);
  want("the bytes past the buffer untouched", b[204800], 0);
  return bad;
}
