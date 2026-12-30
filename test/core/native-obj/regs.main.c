#include <stdio.h>
struct two { long a, b; }; int row[8] = { 3, 1, 4, 1, 5, 9, 2, 6 };
int seldom(int); long crowd(int); int walk(const int *, int, int); long twos(int), taken(int); int *far_row(int); int into(int, int); int letters(const char *); int olds(int); int less(const unsigned char *, int, unsigned, long);
/* what the convention lets a function change is changed */
#ifdef __aarch64__
#define spoil asm volatile("mov x0, #-1\n mov x1, #-1\n mov x2, #-1\n mov x3, #-1\n mov x4, #-1\n mov x5, #-1\n mov x6, #-1\n mov x7, #-1\n mov x8, #-1\n mov x9, #-1\n mov x10, #-1\n mov x11, #-1\n mov x12, #-1\n mov x13, #-1\n mov x14, #-1\n mov x15, #-1\n mov x16, #-1\n mov x17, #-1" ::: "x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7", "x8", "x9", "x10", "x11", "x12", "x13", "x14", "x15", "x16", "x17")
#else
#define spoil asm volatile("movq $-1, %%rdi; movq $-1, %%rsi; movq $-1, %%r8; movq $-1, %%r9; movq $-1, %%r10; movq $-1, %%r11; movq $-1, %%rcx; movq $-1, %%rdx" ::: "rdi", "rsi", "r8", "r9", "r10", "r11", "rcx", "rdx")
#endif
int seen(int x) { volatile int a[4] = { x, 2, 3, 4 }; spoil; return a[0] % 7 + a[3]; }
struct two pair(int i, struct two p) { volatile struct two r = { p.b * 2 - i, p.a + 7 }; spoil; return r; }
struct node { long v; struct node *next; long pad[58]; }; extern long tally; int apart(int, int); int before(int); void count(int); long far(const struct node *); long far_all(const struct node *, int); void far_set(struct node *, int);
static struct node nodes[5];
int main(void)
{
	for (int i = 0; i < 5; i++) { nodes[i].v = i; nodes[i].next = i < 4 ? &nodes[i + 1] : 0; for (int j = 0; j < 58; j++) nodes[i].pad[j] = i * 100 + j * j; }
	printf("%ld %ld ", far(nodes), far_all(nodes, 35)); far_set(nodes, 5); printf("%ld %ld\n", far(nodes), far_all(nodes + 2, 35));
	count(9); printf("%d %d %d %ld\n", before(1), before(9), apart(20, 1), tally);
	printf("%ld %ld\n", taken(1), taken(9));
	int a[] = { 4, 8, 15, 16, 23, 42 }, b[] = { 1, 2, -3, 4, 5, 6 }, c[] = { 1, 2, 3, 95, 1, 1 };
	for (int k = 0; k < 24; k += 4) printf("%d %d %d\n", walk(a, 6, k), walk(b, 6, k), walk(c, 6, k));
	for (int n = 0; n < 12; n += 3) printf("%d %ld %ld %d %d %ld %d\n", seldom(n), crowd(n * 2), twos(n), into(n, 0), into(n, n + 1), (long)(n ? far_row(n) - row : 0), olds(n));
	printf("%d %d %d\n", letters("abacabxc"), letters("bbbbaac"), letters(""));
	for (int m = 0; m < 300; m += 60) printf("%d ", less((unsigned char[]) { 0, 60, 127, 128, 200, 255 }, 6, m, 180 - m)); puts("");
	return 0;
}
