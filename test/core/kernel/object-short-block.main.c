// The harness of object-short-block.c.
#include <stdio.h>
void verse_read(unsigned long bytes, int step);
void verse_again(unsigned long bytes, int back);
void scrap_read(int step);

static _Alignas(16) char paper[128];
void *torn(unsigned long bytes) { return bytes <= sizeof(paper) ? paper : 0; }
void read_out(const char *what, long bytes) { printf("%s %ld\n", what, bytes); }

int main(void)
{
	static const unsigned long sizes[] = { 20, 30, 56, 80 };

	for (int i = 0; i < 4; i++) {
		printf("%lu bytes\n", sizes[i]);
		for (int step = -9; step <= 12; step += 3)
			verse_read(sizes[i], step);
		for (int back = 0; back <= 19; back += 5)
			verse_again(sizes[i], back);
	}
	for (int step = -9; step <= 15; step += 4)
		scrap_read(step);
	return 0;
}
