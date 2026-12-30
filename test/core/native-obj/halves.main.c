/* Our own writing: halves.c's other side. */
#include <stdio.h>
struct wide { long a[4]; } __attribute__((aligned(16)));
long three(long, long, long), two(long, long), stands(long, int), stands_odd(long, long, int);
static int off;
long pass(long a, long b) { return a * 3 - b; }
__attribute__((noinline)) long low(struct wide *p) { long v; __asm__("mov %1, %0\n\tand $15, %0" : "=r"(v) : "r"(p)); return v; }
long keep(struct wide *p, long v) { off += low(p) != 0; for (int i = 0; i < 4; i++) p->a[i] = v * i + 1; return v ^ 5; }
int main(void) {
  for (long v = -2; v < 5; v++) printf("%ld %ld %ld %ld\n", three(v, 4, 9), two(v, 2), stands(v, 4), stands_odd(v, 6, 3));
  printf("%d not on 16\n", off); return 0;
}
