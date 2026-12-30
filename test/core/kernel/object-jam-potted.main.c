// The harness of object-jam-potted.c.
#include <stdio.h>
void plums_potted(unsigned int n, int ripe, unsigned int from);
void cherries_potted(unsigned int n, unsigned int from);
void quinces_potted(unsigned int n, int ripe);
void figs_potted(unsigned int n, int ripe, short *bought);
void pears_potted(unsigned int n);
void apples_potted(unsigned int n, int windfall);

static _Alignas(16) char larder[512];
void *jars(unsigned long bytes) { return bytes <= sizeof(larder) ? larder : 0; }
void told(const char *what, long all, long part) { printf("%s: %ld %ld\n", what, all, part); }

int main(void)
{
	static short bought[6];

	plums_potted(9, 0, 0);
	plums_potted(9, 1, 4);
	plums_potted(9, 1, 9);
	plums_potted(200, 0, 0);
	cherries_potted(30, 0);
	cherries_potted(30, 11);
	cherries_potted(600, 0);
	quinces_potted(7, 0);
	quinces_potted(2, 3);
	quinces_potted(100, 0);
	figs_potted(5, 1, bought);
	figs_potted(5, 0, bought);
	figs_potted(5, 0, 0);
	pears_potted(6);
	apples_potted(4, 0);
	apples_potted(4, 1);
	return 0;
}
