// The harness of object-step-joined.c: a size is told where gcc and c2r have one number for it.
#include <stdio.h>
#include <string.h>
struct pan { int size; char handle[4]; char base[16]; };
void rim_gone_round(unsigned long bytes, int on);
void base_scraped(int back);

static _Alignas(16) char iron[128];
void *cast(unsigned long bytes) { return bytes <= sizeof(iron) ? iron : 0; }
void oiled(struct pan *p) { memset(p, 1, sizeof(*p)); }
void scraped(const char *what, int sure, long left)
{
	if (sure)
		printf("%s: %ld\n", what, left);
	else
		printf("%s\n", what);
}

int main(void)
{
	rim_gone_round(40, 0);
	rim_gone_round(40, 1);
	base_scraped(0);
	base_scraped(3);
	return 0;
}
