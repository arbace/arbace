/* a64-whole.c's harness, plain C; a64-whole.out is gcc 15.2.0's. Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <string.h>
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long u64;
struct vat { u32 litres; u16 days; u8 stirred[2]; };
struct skein { u8 colour; u32 metres; };
struct knot { u32 loops : 5, turns : 11, ends : 16; };
struct __attribute__((packed)) crate { u8 mark; struct vat vat; u32 dye; };
extern u32 shelf;
u32 mix(u32), tie(struct knot, struct knot), pack(struct crate *, int, const struct crate *), store(int), rinse(int, u32); u64 steep(u64 *, u16), weigh(const struct skein *); void stir(struct vat *, u64);
int main(void)
{
  u64 kettle = 0x1122334455667788ul;
  struct vat v = { 70000, 513, { 7, 200 } };
  struct skein s;
  struct crate row[3];
  printf("mix %u %u\n", mix(0x01020304), mix(0xfffefdfc));
  printf("steep %lu", steep(&kettle, 40000)); printf(" %lx\n", kettle);
  stir(&v, 0x0101010101010101ul);
  printf("stir %u %u %u %u\n", v.litres, v.days, v.stirred[0], v.stirred[1]);
  memset(&s, 0xa5, sizeof s); s.colour = 3; s.metres = 1234567;
  printf("weigh %lx\n", weigh(&s));
  printf("tie %u\n", tie((struct knot){ 21, 1027, 40001 }, (struct knot){ 9, 600, 3 }));
  memset(row, 0x3c, sizeof row); row[1].dye = 0x12345678; row[2].vat = (struct vat){ 0xdeadbeef, 4660, { 86, 120 } };
  printf("pack %x\n", pack(row, 1, row + 2));
  for (unsigned i = 0; i < sizeof row; i++) printf("%02x%c", ((u8 *)row)[i], i + 1 < sizeof row ? ' ' : '\n');
  printf("store %u", store(-77777)); printf(" %x\n", shelf);
  printf("rinse %u %u\n", rinse(0, 1000), rinse(1, 1000));
  return 0;
}
