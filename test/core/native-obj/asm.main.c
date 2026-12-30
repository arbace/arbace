/* Our own writing. */
#include <stdio.h>
typedef unsigned long ul; typedef unsigned char u8; typedef unsigned int u32;
int payments(ul *, long); u8 swap8(u8 *, u8); ul wide_mul(ul, ul, ul *); short rot(short, u8); u32 leaf(u32); ul kept(ul), early(ul, ul), many(ul, ul, ul, ul, ul, ul);
int unnamed(int *), by_symbol(void); char by_string(int); ul shifts(ul); int guest(int), half(int, int *), three(int); ul sum(const u32 *, int); long read_all(void);
int main(void) {
  ul w[2] = { 0, 2 }, hi; u8 b = 9; int q = 0; const u32 v[] = { 1, 2, 3, 4000000000u };
  int p = payments(w, 5), p2 = payments(w, -9); printf("%d %d %lx %ld\n", p, p2, w[0], (long) w[1]); printf("%d %d\n", swap8(&b, 200), b);
  printf("%lx ", wide_mul(-1ul, 16, &hi)); printf("%lx %d %u\n", hi, rot((short) 0x8001, 4), leaf(0));
  register ul x asm("rbx") = 11, y asm("r12") = 12; asm volatile("" : "+r"(x), "+r"(y)); ul k = kept(21); asm volatile("" : "+r"(x), "+r"(y)); printf("%lu %lu %lu\n", k, x, y);
  printf("%lu %lu\n", early(10, 20), many(1, 2, 3, 4, 5, 6)); int n = 41; int r = unnamed(&n); printf("%d %d\n", r, n);
  printf("%d %c%c %lu\n", by_symbol(), by_string(0), by_string(2), shifts(3)); printf("%d %d %d %ld\n", guest(29), guest(54), guest(55), read_all());
  int a = half(9, &q); printf("%d %d ", a, q); a = half(8, &q); printf("%d %d %d %d %d\n", a, q, three(-4), three(0), three(4)); printf("%lu\n", sum(v, 4)); extern long compared(void); printf("%ld\n", compared()); return 0;
}
