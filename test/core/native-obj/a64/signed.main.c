/* Our own writing: signed.c's other side. */
#include <stdio.h>
int walk(int); const char *way(void); struct big { long a[40]; }; long far_frame(int);
int leaf(int x) { return x * x; }
void fill(struct big *b) { static long n; for (int i = 0; i < 40; i++) b->a[i] = n += i; }
extern const char after[];
int main(void) { const char *p; register const char *x0 __asm__("x0"); __asm__ volatile("bl way\nafter:" : "=r"(x0) : : "x1", "x2", "x3", "x4", "x5", "x6", "x7", "x8", "x9", "x10", "x11", "x12", "x13", "x14", "x15", "x16", "x17", "x30", "cc", "memory"); p = x0;
  printf("%d %d %ld\n", walk(9), p == after, far_frame(7)); return 0; }
