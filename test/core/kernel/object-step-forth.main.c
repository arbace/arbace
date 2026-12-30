// The harness of object-step-forth.c: a size is told where gcc and c2r have one number; else no more than that a length inside goes through.
#include <stdio.h>
void slid(unsigned long bytes, int down, unsigned up);
void lowered(unsigned long bytes, const int *by, int start);

static _Alignas(16) char hemp[128];
void *rope(unsigned long bytes) { return bytes <= sizeof(hemp) ? hemp : 0; }
void knotted(const char *where, int sure, long left)
{
	if (sure)
		printf("%s: %ld left\n", where, left);
	else
		printf("%s\n", where);
}

int main(void)
{
	static const int none[2] = { 0, 0 }, some[2] = { 3, 5 };

	slid(40, 0, 0);
	slid(40, 0, 11);
	slid(64, 0, 64);
	slid(64, 0, 70);
	slid(40, 6, 10);
	lowered(40, none, 4);
	lowered(40, some, 20);
	return 0;
}
