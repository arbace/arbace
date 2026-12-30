/* object-reserved.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
extern int raised, freed;
int used(void), quotient(int, int);
void *malloc(size_t);
void free(void *);
int main(void)
{
	static char out[200];
	setvbuf(stdout, out, _IOFBF, sizeof out);	/* no stream's buffer from the unit's malloc */
	int u = used();
	free(out);
	printf("%d %d %d %d %d\n", u, raised, freed, quotient(-17, 5), malloc(5000) == 0);	/* 16 2 2 -3 1 */
	return 0;
}
