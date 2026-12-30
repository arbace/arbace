/* object-stack-down-asked.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
int dived(int, int); long asked_first(int, int); int kept(int), by_day(int), last_word(int), three(int, int); _Bool moored(int *, long);
unsigned int depth_of_day; static unsigned long shore, last; static int high = 3, quiet;
__attribute__((noinline)) void sank(int who) { char here; last = shore - (unsigned long)&here; if (!quiet) printf("sank %d\n", who); }
int tide(int who) { return who ? high : 7 - (high > 5); }
void told(const char *what, long n) { printf("%s %ld\n", what, n); }
static int deep(int fit) { char here; shore = (unsigned long)&here; dived(9, fit); return (int)last; }
int main(void) {
  for (int i = 0; i < 4; i++) { depth_of_day = (unsigned int[]){ 0, 6, 0x7b, 0xffffffff }[i]; printf("dived %d\n", dived(5, 70)); printf("dived %d\n", dived(5, 1000)); }
  /* either arm stands as deep as the day says */
  quiet = 1; for (int fit = 0; fit < 801; fit += 800) { depth_of_day = 0; int none = deep(fit), bad = 0; for (depth_of_day = 2; depth_of_day < 512; depth_of_day += 14) { int want = depth_of_day & 0x1a6, more = deep(fit) - none; bad += more < want - 16 || more > want + 16; } printf("fit %d, depths wrong %d\n", fit, bad); } quiet = 0;
  high = 4; printf("first %ld %ld %ld\n", asked_first(2, 0), 0L, 0L); high = 6; printf("first %ld\n", asked_first(2, 1)); printf("first %ld\n", asked_first(2, 4)); high = 2;
  printf("kept %d\n", kept(9)); depth_of_day = 40; printf("by day %d %d\n", by_day(0), 0); printf("by day %d\n", by_day(1));
  printf("three %d %d\n", three(0, 7), three(1, 7));
  printf("last %d\n", last_word(12));
  high = 250; for (long b = 1; b < 12; b += 3) for (int boat = 3; boat < 6; boat += 2) { int w = boat; int said = moored(&w, b); printf("moored %ld %d: %d %d\n", b, boat, said, w); }
  return 0;
}
