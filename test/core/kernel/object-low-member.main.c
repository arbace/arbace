#include <stdio.h>
#include <string.h>
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long u64;
struct both { u8 m; u16 n; u32 o; } __attribute__((__packed__, __aligned__(8)));
struct apart { u8 m; u16 n; u32 o; } __attribute__((__packed__)) __attribute__((__aligned__(4)));
extern struct both plain_static;
u8 shared[16] = { 1, 2, 3, 4, 5, 6, 7, 8 };
extern u8 row_static[], deep_static[], zeroed[];
u64 sizes(int), read_both(void *, void *), read_bits(void *), read_rows(void *, int), taken(struct both), copied(void *, void *), in_tight(void *), local(int);
void write_both(void *, u32), write_bits(void *, u32), write_rows(void *, int, u16), write_deep(void *, int);
u16 *into(void *, int); u32 *address(void *); long read_one(void *), read_deep(void *, int); struct both made(u32); u32 quick(volatile void *);
static u8 a[128] __attribute__((aligned(16))), b[128] __attribute__((aligned(16)));
static void fill(void) { for (int i = 0; i < 128; i++) a[i] = i * 37 + 5, b[i] = i * 91 + 3; }
static void show(const char *n, const u8 *p, int k) { printf("%s", n); for (int i = 0; i < k; i++) printf(" %02x", p[i]); puts(""); }
int main(void) {
  for (int i = 0; i < 16; i++) printf("%lu ", sizes(i)); puts("");
  show("both", (u8 *)&plain_static, 8); show("rows", row_static, sizes(6) * 2); show("one", zeroed, sizes(8)); show("deep", deep_static, 19);
  printf("%ld\n", read_deep(deep_static, 1)); write_deep(deep_static, 77); printf("%ld\n", read_deep(deep_static, 2));
  fill(); printf("%lu\n", read_both(a, b)); write_both(a, 0x12345); show("wb", a, 16);
  fill(); printf("%lu\n", read_bits(a)); write_bits(a, 0xabcde); show("wi", a, 16);
  fill(); printf("%lu\n", read_rows(a, 2)); write_rows(a, 1, 0x7788); show("wr", a, 32); printf("%ld %ld\n", (long)((u8 *)into(a, 3) - a), (long)((u8 *)address(a) - a));
  fill(); printf("%ld\n", read_one(a));
  struct both m = made(0x55667788); show("made", (u8 *)&m, 7); printf("%lu\n", taken(m));
  fill(); printf("%lu\n", copied(a, b)); a[15] = b[7] = 0; for (int i = 5; i < 8; i++) a[16 + i] = a[32 + i] = 0; /* (padding: any) */ show("ca", a, 80); show("cb", b, 16);
  fill(); printf("%lu\n", in_tight(a)); show("ti", a, 16);
  fill(); printf("%u\n", quick(a)); show("vo", a, 16);
  printf("%lu\n", local(41));
}
