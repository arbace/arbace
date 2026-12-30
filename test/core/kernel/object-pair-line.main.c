/* object-pair-line.c's harness (core-kernel c2r-objects-judge): the padding of what is handed over, looked at over a stack of old bytes. Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <string.h>
struct line { long a; char b; } __attribute__((aligned(64)));
/* the stack below filled with 0xaa */
static __attribute__((noinline)) void old(void) { unsigned char b[4096]; memset(b, 0xaa, sizeof b); __asm__ volatile("" : : "r"(b) : "memory"); }
/* the bytes of a line no member holds: how many are not zero */
static __attribute__((noinline)) void rest(const void *p) { const unsigned char *b = p; int n = 0; for (int i = 9; i < 64; i++) n += b[i] != 0; printf("%d ", n); }
__attribute__((noinline)) long take_line(struct line t) { __asm__ volatile("" : : "r"(&t) : "memory"); rest(&t); return t.a * 3 + t.b; }
struct line line_back(struct line *);
long line_given(struct line *), line_made(int);
int main(void)
{
	static struct line l, m; long x;
	l.a = 5; l.b = 7;
	old(); m = line_back(&l); rest(&m); printf("%ld\n", m.a);
	old(); x = line_given(&l); printf("%ld\n", x);
	old(); x = line_made(1); printf("%ld\n", x);
	return 0;
}
