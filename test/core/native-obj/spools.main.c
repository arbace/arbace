/* Our own writing. */
#include <stdio.h>
#include <stdlib.h>
typedef unsigned long u64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16; typedef signed char s8;
struct spool { u8 colour; s8 twist; u16 metres; int weight; u32 row; long all; };
long wind(long a, int b, u32 c) { return a * 5 + b * 3l + c; }
int hank(u64, int, int, u32), half(int, int), longer(int, int, int), parts(int, u32); u64 skein(u64, int, int, u64), all(u64, int); u32 knots(u32, int), half_u(u32, u32); void fill(struct spool *, long, int); long pick(const long *, u32, int), next(long, long);
struct ends { long from, to; }; struct ends ends(int, int); int slid(int, int, int); u32 shade(u64), tint(u64); u64 length(int);
int main(void) {
  static const long at[] = { 0, 1, -1, 5, 127, 128, 0x7fffffff, 0x80000000, 0xffffffff, 0x100000003, -77777777777, 0x7fffffffffffffff }; const int n = sizeof at / sizeof *at; long row[8]; for (int i = 0; i < 8; i++) row[i] = i * i + 100 * i;
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      long a = at[i], b = at[j]; struct spool s; fill(&s, a, (int) b); struct ends e = ends((int) a, (int) b); printf("%ld %ld %d ", e.from, e.to, slid((int) a, (int) b, i + j));
      printf("%d %u %d %d %ld %ld | %d %d %d %d %u %ld\n", half((int) a, (int) b), half_u((u32) a, (u32) b), longer((int) a, (int) b, 9), parts((int) a / 7, (u32) b), pick(row, (u32) a, (int) b), next(a / 9, b / 9), s.colour, s.twist, s.metres, s.weight, s.row, s.all); }
    u64 t = (u64) at[i] * 0x9e3779b97f4a7c15;
    for (int top = 0; top < 60; top += 11) for (int low = 0; top + low < 64; low += 9) printf("%d %lx ", hank(t, top, low, (u32) i), skein(t, top, low, t >> 7));
    printf("%x %x %lx ", shade(t), tint(t), length(i & 1));
    printf("%x %x %lx\n", knots((u32) t, i), knots((u32) t, 31 - i), all(t, i < 8 ? i : 8)); }
  return 0;
}
