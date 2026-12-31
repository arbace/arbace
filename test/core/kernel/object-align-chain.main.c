/* object-align-chain.c's harness. The lenses lie 48 past a multiple of 64 by this: `velvet`, 48 bytes at a multiple of 64, is in their section, and this file is linked first, so they follow it, each 64 bytes long and at a multiple of 8. (48 is a multiple of 16, which gcc on x86-64 wants where it copies a whole object of such a type.) Each line has what a function gave, the low bits of the address as the unit says and, in brackets, as reckoned here; then every lens and mirror is read out whole.
   Arbace's own, EPL-1.0. */
#include <stdio.h>
struct rim { int width; short screws, dents; };
struct lens { long focus; unsigned tint : 3, grade : 6, cracks : 9; struct rim rim; int marks[7]; } __attribute__((__aligned__(64)));
struct mirror { long curve; int silver, spots[4]; } __attribute__((__aligned__(64)));
struct dome; struct society;
extern struct dome hill, sea;
extern struct society *royal;
extern unsigned long past;
long look(struct dome *), take_a_cast(int, struct society *), polish(struct dome *, int);
void grind(struct society *, int);
int stain(struct dome *, int), tighten(int), count_marks(int, int), fit(struct dome *, int);
unsigned long shelf_mark(int);
static char velvet[48] __attribute__((__aligned__(64), __section__(".cabinet"))) = "in the cabinet";
static void say(const char *what, long gave, int which)
{
	volatile unsigned long at = shelf_mark(which);
	printf("%-12s %5ld, %lu past (%lu)\n", what, gave, past, at % 64);
}
static void read_out(void)
{
	for (int i = 0; i < 2; i++) {
		volatile unsigned long at = shelf_mark(i);
		const struct lens *l = (const struct lens *)at;
		printf("lens %d: focus %ld, tint %d, grade %d, cracks %d, rim %d %d %d, marks", i, l->focus, l->tint, l->grade, l->cracks, l->rim.width, l->rim.screws, l->rim.dents);
		for (int m = 0; m < 7; m++) printf(" %d", l->marks[m]);
		printf("\n");
	}
	for (int i = 2; i < 4; i++) {
		volatile unsigned long at = shelf_mark(i);
		const struct mirror *m = (const struct mirror *)at;
		printf("mirror %d: curve %ld, silver %d, spots %d %d %d %d\n", i - 2, m->curve, m->silver, m->spots[0], m->spots[1], m->spots[2], m->spots[3]);
	}
}
int main(void)
{
	printf("%s\n", velvet);
	say("look", look(&hill), 0);
	say("look", look(&sea), 1);
	grind(royal, 200); say("grind", 0, 0);
	say("stain", stain(&sea, 5), 1);
	say("tighten", tighten(3), 0);
	say("count_marks", count_marks(2, 4), 0);
	say("count_marks", count_marks(9, 7), 1);
	read_out();
	say("take_a_cast", take_a_cast(8, royal), 0);
	say("fit", fit(&hill, 9), 0);
	say("fit", fit(&sea, -5), 1);
	say("polish", polish(&hill, 2), 2);
	say("polish", polish(&sea, 1), 3);
	read_out();
	return 0;
}
