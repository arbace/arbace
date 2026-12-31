/* The harness of object-const-p-apart.c: every answer, the sizes that hang on them, and one round through the shelves. Arbace's own, EPL-1.0. */
#include <stdio.h>
extern int open_pairs[10], told_pairs[13], moved[6], rows[5], sizes[9], own, after;
int asked(int n), chosen(void), found(int n);
static void line(const char *name, const int *a, int n)
{
	printf("%s:", name);
	for (int i = 0; i < n; i++) printf(" %d", a[i]);
	printf("\n");
}
int main(void)
{
	line("open", open_pairs, 10); line("told", told_pairs, 13); line("moved", moved, 6); line("rows", rows, 5); line("sizes", sizes, 9);
	printf("own %d, after %d\nasked:", own, after);
	for (int i = 0; asked(i) >= 0; i++) printf(" %d", asked(i));
	printf("\nchosen %d, found %d %d\n", chosen(), found(3), found(4));
	return 0;
}
