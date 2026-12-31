/* Our own writing: the caller of satchel.c. */
#include <stdio.h>
typedef unsigned int u32; typedef unsigned long u64;
struct satchel { u32 letters; unsigned short maps; unsigned char pens[2]; }; union purse { u32 all; unsigned char in[4]; };
u64 paid(u64), weigh(const struct satchel *), both(struct satchel, u64); u32 fill(u32), leave(union purse); void turn(struct satchel *, int *, u64), keep(u32);
extern union purse mine; extern unsigned long till;
int main(void) {
  struct satchel s[3] = { { 7, 8, { 9, 10 } }, { 0xfedcba98, 0x7654, { 0x32, 0x10 } }, { 1, 2, { 3, 4 } } }; int n = 0;
  for (int k = 0; k < 3; k++) { printf("%lu ", paid(5 + 65 * k)); printf("%lu ", till); printf("%lx %u ", weigh(&s[k]), fill(0x12345678 * (k + 1)));
    turn(s, &n, 0x1234567890 + k); printf("%d %x %x %x %x %lx %u ", n, s[k].letters, s[k].maps, s[k].pens[0], s[k].pens[1], both(s[k], 77 + k), leave((union purse){ 0x70000000u * (k + 1) })); keep(k * 0x33333333u); printf("%x\n", mine.all); }
  return 0; }
