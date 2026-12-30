/* Our own writing. */
#include <stdio.h>
#define S(n) struct s##n { unsigned char b[n]; }; void put##n(struct s##n *, const struct s##n *), over##n(unsigned char *, unsigned char *);
S(17) S(20) S(24) S(31) S(32) S(40) S(63) S(64) S(65) S(100) S(127) S(128) S(129) S(200)
static unsigned char a[512]; static unsigned long h;
static void fill(void) { for (int i = 0; i < 512; i++) a[i] = i * 7 + (i >> 5); }
static void sum(void) { for (int i = 0; i < 512; i++) h = h * 131 + a[i]; }
#define T(n) for (int i = 0; i < 24; i++) { fill(); put##n((void *)(a + i), (void *)(a + 256 + i / 3)); sum(); put##n((void *)(a + i), (void *)(a + i)); sum(); over##n(a + 32 + i, a + 32); sum(); over##n(a + 32, a + 32 + i); sum(); over##n(a + 32 + i, a + 44); sum(); } printf("%d %lx\n", n, h);
int main(void) { T(17) T(20) T(24) T(31) T(32) T(40) T(63) T(64) T(65) T(100) T(127) T(128) T(129) T(200) return 0; }
