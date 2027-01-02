// The C beside object-desk-sheets.c: a loft with room for six desks that counts four, then three, then none.
#include <stdio.h>
#include <stdlib.h>

struct sheet { short bars; unsigned char notes[30]; };
struct desk { int singers; int lamp; struct sheet sheet; long scratches; };
struct loft { const char *name; int dark; int desks; struct desk desk[]; };

int bag_filled(struct loft *l, int from, long room);
long front_sheet(struct loft *l, long room);
void desk_asked(struct loft *l, int number);
void desk_left(struct loft *l, int number);
void desk_before(struct loft *l, int number);

static struct loft *loft;
void looked(const char *what, const void *from, long room) { printf("%s: %ld in, %ld\n", what, (long)((const char *)from - (const char *)loft), room); }
void covers(const char *what, unsigned long all, unsigned long there) { printf("%s: %s\n", what, all >= there ? "enough" : "too few"); }
void lit(int desk) { printf("a lamp at %d\n", desk); }

int main(void)
{
	loft = calloc(1, sizeof(*loft) + 6 * sizeof(struct desk));
	loft->desks = 4;
	for (int i = 0; i < 6; i++) {
		loft->desk[i].singers = i != 1;
		loft->desk[i].sheet.bars = 5 + i;
	}
	printf("up to %d\n", bag_filled(loft, 0, 100));
	printf("up to %d\n", bag_filled(loft, 0, 25));
	printf("up to %d\n", bag_filled(loft, 2, 14));
	printf("up to %d\n", bag_filled(loft, 4, 14));
	for (int i = 0; i < 6; i++)
		desk_asked(loft, i);
	desk_left(loft, 1);
	desk_before(loft, 1);
	loft->dark = 1;
	printf("up to %d\n", bag_filled(loft, 1, 100));
	printf("left %ld\n", front_sheet(loft, 12));
	loft->desks = 0;
	printf("left %ld\n", front_sheet(loft, 8));
	return 0;
}
