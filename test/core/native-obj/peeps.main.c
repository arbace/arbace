#include <stdio.h>
#include <string.h>
struct s { int a; unsigned b; unsigned char c; signed char d; unsigned short e; short f; long g; struct s *next; unsigned char bits[4]; };
/* (a call leaves none of the registers it may write as it found them) */
#ifdef __x86_64__
#define SPOIL __asm__ volatile("mov $0x5a5a5a5a5a5a, %%r8\n\tmov %%r8, %%r9\n\tmov %%r8, %%r10\n\tmov %%r8, %%r11\n\tmov %%r8, %%rdi\n\tmov %%r8, %%rsi\n\tmov %%r8, %%rdx\n\tmov %%r8, %%rcx" ::: "r8", "r9", "r10", "r11", "rdi", "rsi", "rdx", "rcx", "cc")
#else
#define SPOIL __asm__ volatile("mov x9, #0x5a5a\n\tmov x10, x9\n\tmov x11, x9\n\tmov x12, x9\n\tmov x13, x9\n\tmov x14, x9\n\tmov x15, x9\n\tmov x1, x9\n\tmov x2, x9\n\tmov x3, x9\n\tmov x4, x9\n\tmov x5, x9\n\tmov x6, x9\n\tmov x7, x9\n\tmov x8, x9" ::: "x1", "x2", "x3", "x4", "x5", "x6", "x7", "x8", "x9", "x10", "x11", "x12", "x13", "x14", "x15")
#endif
static long seen; long spoils(long x) { seen = seen * 7 + x; SPOIL; return x ^ 5; }
long turned(long, long), past(long, long), twice(long), cut(long), kept_wide(struct s *), reads(struct s *), shared(struct s *, long), chain(struct s *), six(long, long, long, long, long, long), calls(long, long), sums(long *, int), volatiles(volatile int *), again(long *, long);
void writes(struct s *, long); int asks(struct s *), ends(int), fours(long, long, long, long);
int main(void) { static const long v[] = { 0, 1, -1, 7, 200, -300, 0x7fffffff, 0x80000000, 0x123456789abcdef, -40000 }; const int n = sizeof v / sizeof *v; struct s t[3]; memset(t, 0, sizeof t);
  for (int i = 0; i < n; i++) { long a = v[i], b = v[(i + 3) % n]; printf("%ld %ld %ld %ld ", turned(a % 1000, b % 1000), past(a, b), twice(a % 100000), cut(a));
    writes(&t[0], a); t[0].bits[2] = i * 40; printf("%ld %ld %x ", kept_wide(t), reads(t), asks(t)); t[0].bits[1] = i; t[0].next = &t[1]; t[0].b = b; writes(&t[1], b); printf("%x %x ", asks(t), asks(t + 1));
    long sh = shared(t, i); printf("%d %ld %ld %ld %d ", ends(i), sh, t[0].g, chain(t), fours(a, b, b, a)); printf("%ld %ld ", calls(a % 1000, b % 1000), sums((long *)v, i));
    volatile int w = (int)a; printf("%ld %ld %ld\n", volatiles(&w), again((long[12]){a, b, i, 1, a, 2, b, 3, i, 5, 7, 9}, i % 4 + 1), seen); }
  return 0; }
