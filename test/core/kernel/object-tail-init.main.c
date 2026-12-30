/* object-tail-init.c's harness: every byte of both objects after each. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct two; struct three; struct outer;
void two_swap(struct two *, struct two *), two_part(struct two *, struct two *, int), three_swap(struct three *, struct three *), three_part(struct three *, struct three *, int);
int two_read(struct two *), three_read(struct three *);
void in_outer(struct outer *, struct outer *), a_member(struct two *, struct outer *);
static unsigned char d[64] __attribute__((aligned(8))), s[64] __attribute__((aligned(8)));
static void begin(void) { for (int i = 0; i < 64; i++) { d[i] = i + 1; s[i] = i + 101; } }
static void show(const char *what) { printf("%s", what); for (int i = 0; i < 48; i++) printf(" %d.%d", d[i], s[i]); printf("\n"); begin(); }
int main(void)
{
	begin();
	two_swap((void *)d, (void *)s); show("two_swap");
	two_part((void *)d, (void *)s, 1); show("two_part");
	three_swap((void *)d, (void *)s); show("three_swap");
	three_part((void *)d, (void *)s, 1); show("three_part");
	a_member((void *)d, (void *)s); show("a_member");
	in_outer((void *)d, (void *)s); show("in_outer");
	printf("%d %d\n", two_read((void *)s), three_read((void *)s));
	return 0;
}
