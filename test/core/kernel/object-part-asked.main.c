// The harness of object-part-asked.c: a size is told where gcc and c2r have one number for it.
#include <stdio.h>
#include <string.h>
struct cake { int guests; char icing[12]; struct { short high; char name[10]; int cut; } layer[3]; long price; };
void icing_asked(void);
void icing_two_in(unsigned long bytes, int back);
void icing_some_in(unsigned long bytes, int in, int back);
void layer_named(int which);
void cake_asked(int which);

struct cake shop[3];

static _Alignas(16) char tin[128];
void *baked(unsigned long bytes) { return bytes <= sizeof(tin) ? tin : 0; }
void mixed(struct cake *c) { memset(c, 1, sizeof(*c)); }
void sliced(const char *what, int sure, long left)
{
	if (sure)
		printf("%s: %ld\n", what, left);
	else
		printf("%s\n", what);
}

int main(void)
{
	icing_asked();
	for (int back = 0; back < 3; back++) {
		icing_two_in(64, back);
		icing_some_in(64, 2, back);
		icing_some_in(64, 9, back);
	}
	layer_named(0);
	layer_named(2);
	cake_asked(0);
	cake_asked(2);
	return 0;
}
