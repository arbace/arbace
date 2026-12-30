/* Our own writing: statements.c's other side. */
#include <stdio.h>
typedef unsigned long ul; typedef unsigned int u32; typedef unsigned char u8;
int unnamed(int *), by_symbol(void), evening(u32), sent(ul), lamps(void), inspect(void), half(int, int *), three(int), aligned(void), scalable(int, void *); ul bare(ul, ul), lock(ul *, int, ul); u8 swap8(u8 *, u8), low(ul); char by_string(int); short rot(short, u8);
ul wide_mul(ul, ul, ul *), kept(ul), named(ul, ul), calls(ul), many(ul, ul, ul, ul, ul, ul), consts(ul), past(ul), shifts(ul), sum(const u32 *, int); extern long oil;
ul helper(ul x) { return x * 3 + 1; }
static long __attribute__((noinline)) held(void)
{
  register long a __asm__("x20") = 21, b __asm__("x27") = 28; ul r = 0; __asm__ volatile("" : "+r"(a), "+r"(b)); r = kept(4) + many(1, 2, 3, 4, 5, 6);
  register long c __asm__("x20"), d __asm__("x27"); __asm__ volatile("" : "=r"(c), "=r"(d)); return r * 10000 + c * 100 + d;
}
int main(void)
{
  ul basins[3] = { 90, 14, 5 }, hi; int v = 5, h = 0; u8 b = 200; const u32 p[5] = { 1, 2, 3, 4, 5 };
  for (ul gate = 60; gate < 64; gate++) { ul by = lock(basins, 1, gate); printf("%lu %lu %lu %lu, ", by, basins[0], basins[1], basins[2]); } printf("\n");
  int s8 = swap8(&b, 250); printf("%d %d ", s8, b); ul lo = wide_mul(~0ul, 7, &hi); printf("%lx %lx %d %d\n", lo, hi, rot(0x1234, 3), low(0x1ff));
  printf("%ld %ld %ld %ld\n", held(), named(4, 11), calls(9), many(10, 20, 30, 40, 50, 60));
  int u = unnamed(&v); printf("%d %d %ld %ld %d %c%c %ld\n", u, v, consts(77), past(1), by_symbol(), by_string(0), by_string(6), shifts(3));
  for (u32 down = 0; down < 16; down += 3) { int n = evening(down); printf("%d %ld, ", n, oil); } printf("%d %d", evening(8), inspect()); for (ul way = 0; way < 3; way++) printf(" %d", sent(way)); printf(" %d\n", lamps());
  for (int i = -3; i < 4; i++) { int o = half(i, &h); printf("%d %d %d ", o, h, three(i)); } printf("%ld %d\n", sum(p, 5), aligned() + scalable(0, &h)); printf("%lx\n", bare(0x1234, 0x40205678));
  return 0;
}
