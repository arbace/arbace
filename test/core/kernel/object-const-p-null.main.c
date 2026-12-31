/* The harness of object-const-p-null.c: every answer, the sizes that hang on them, and one round through the garden. Arbace's own, EPL-1.0. */
#include <stdio.h>
extern int staked_out[8], well_dug[11], choice[6], numbers[8], seen_as[7], sizes[6];
int asked(int n), chosen(void), harvest(int n);
static void line(const char *name, const int *a, int n)
{
	printf("%s:", name);
	for (int i = 0; i < n; i++) printf(" %d", a[i]);
	printf("\n");
}
int main(void)
{
	line("staked", staked_out, 8); line("dug", well_dug, 11); line("choice", choice, 6); line("numbers", numbers, 8); line("seen", seen_as, 7); line("sizes", sizes, 6);
	printf("asked:");
	for (int i = 0; asked(i) >= 0; i++) printf(" %d", asked(i));
	printf("\nchosen %d, harvest %d %d\n", chosen(), harvest(3), harvest(4));
	return 0;
}
