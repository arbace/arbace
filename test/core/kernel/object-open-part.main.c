// The harness of object-open-part.c.
#include <stdio.h>
void ribbon_wound(unsigned long bytes, int back);
void bells_hung(unsigned long bytes, int first);
void skin_drawn(unsigned long bytes, long to);
void ribs_bent(unsigned long bytes, int from);
void bells_own(int first);

static _Alignas(16) char cloth[256];
void *cut(unsigned long bytes) { return bytes <= sizeof(cloth) ? cloth : 0; }
struct sled;
void greased(struct sled *s) { (void)s; }
void measured(const char *what, long part, long all) { printf("%s: part %ld, all %ld\n", what, part, all); }

int main(void)
{
	for (int back = 0; back <= 8; back += 4) {
		ribbon_wound(50, back);
		bells_hung(24, -(back / 4));
		skin_drawn(32, -back);
		ribs_bent(60, -back / 2);
	}
	ribbon_wound(50, -10);
	ribbon_wound(50, 17);
	bells_hung(40, 3);
	bells_hung(24, -3);
	skin_drawn(20, 5);
	ribs_bent(60, 4);
	bells_own(0);
	bells_own(3);
	bells_own(-1);
	return 0;
}
