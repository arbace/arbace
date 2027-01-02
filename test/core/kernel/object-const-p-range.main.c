/* object-const-p-range.c's harness: a shelf of 1000 boards, asked at its end. Arbace's own. */
#include <stdio.h>
typedef unsigned long u64;
u64 shelf = 1000;
int shifted(u64, unsigned), returned(u64, unsigned), cut(u64, u64), quarter(u64, unsigned char), left_over(u64, unsigned), turned(u64), given(u64, u64), own(u64, u64), one_more(u64, unsigned), doubled(u64, unsigned), any(u64, u64), unsaid(u64, u64), two_asked(u64, u64), known(u64);
int lay(u64 at, u64 many) { return (int) (at % 100) * 100 + (int) many; }
void counted(u64 many) { printf("counted %lu\n", many); }
int main(void) {
  static const unsigned many[] = { 0, 1, 3, 7, 8, 9, 11, 25, 40, 63, 64, 65, 66, 200 };
  for (u64 at = 900; at <= 1001; at += at < 990 ? 45 : 1)
    for (unsigned k = 0; k < sizeof many / sizeof *many; k++) {
      unsigned n = many[k];
      printf("%lu %u: %d %d %d %d %d %d", at, n, shifted(at, n), returned(at, n), cut(at, n), quarter(at, n), left_over(at, n), turned(at));
      printf(" %d %d", given(at, n), own(at, n));
      printf(" / %d %d %d %d", one_more(at, n), doubled(at, n), any(at, n), unsaid(at, n));
      printf(" %d %d\n", two_asked(at, n), known(at));
    }
  return 0;
}
