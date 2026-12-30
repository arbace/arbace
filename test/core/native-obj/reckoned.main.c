/* Our own writing (kclean3-1228) */
#include <stdio.h>
struct oven { unsigned heat; long lit; struct { unsigned flour; int door; short trays; }; char loaves[]; };
int opens(int), bakes(int), rests(int), over(int), stoked(int), byasm(int), turns(int), narrow(int), once(int), once_more(int), dough(int);
unsigned long shelves(unsigned long);
int knead(void *trough, unsigned long room) { long *l = trough; l[0] += 11; l[2] = (long)room / 8 + l[0]; return room == 24; }
void stoke(struct oven *o) { o->heat += 170; o->flour = 12; o->door -= 4; }
int main(void)
{
	for (int k = 0; k < 6; k++) {
		printf("%d %d %d; %d %d %d %d %d", opens(k), bakes(k), rests(k), over(k), stoked(k), byasm(k), turns(k), narrow(k));
		printf("; %d %d; %d %lu\n", once(k), once_more(k), dough(k), shelves(k));
	}
	return 0;
}
