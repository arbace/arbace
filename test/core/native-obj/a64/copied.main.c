/* Our own writing. */
#include <stdio.h>
#define S(n) struct s##n { unsigned char b[n]; }; void put##n(struct s##n *, const struct s##n *), swap##n(struct s##n *, struct s##n *); int first##n(const volatile struct s##n *, int);
S(1) S(2) S(3) S(4) S(5) S(6) S(7) S(8) S(9) S(10) S(11) S(12) S(13) S(14) S(15) S(16)
union tide { struct { unsigned short high, low; }; unsigned both; }; int falls(union tide *); void rises(union tide *, union tide);
static unsigned char a[64], b[64]; static unsigned long h;
static void fill(void) { for (int i = 0; i < 64; i++) a[i] = i * 7 + 1, b[i] = i * 11 + 128; }
static void sum(void) { for (int i = 0; i < 64; i++) h = h * 131 + a[i] * 257 + b[i]; }
#define T(n) for (int i = 0; i < 9; i++) for (int j = 0; j < 9; j++) { fill(); put##n((void *)(a + 8 + i), (void *)(b + 8 + j)); sum(); swap##n((void *)(a + 8 + i), (void *)(b + 16 + j)); sum(); put##n((void *)(a + 8 + i), (void *)(a + 8 + i)); sum(); h = h * 5 + first##n((void *)(b + j), n - 1); } printf("%d %lx\n", n, h);
int main(void) {
  T(1) T(2) T(3) T(4) T(5) T(6) T(7) T(8) T(9) T(10) T(11) T(12) T(13) T(14) T(15) T(16)
  union tide sea = { .both = 0x70012 }; printf("%d ", falls(&sea)); rises(&sea, (union tide) { { 3, 900 } }); printf("%d %x\n", falls(&sea), sea.both); return 0;
}
