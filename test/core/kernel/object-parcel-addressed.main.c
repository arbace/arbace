// The C beside object-parcel-addressed.c: a light parcel and a heavy one, and towns too long for their fields.
#include <stdio.h>
#include <string.h>

struct belt { int speed; };
struct parcel { long grams; char to[20]; char from[26]; char *slip; };

void parcel_written(struct belt *b, const char *to, unsigned number, const char *from);
void stepped_on(struct belt *b);

static char paper[80];
static struct parcel parcel = { 120, "", "", paper };

struct parcel *parcel_on(struct belt *b) { return &parcel; }
void rolled(struct belt *b, int by) { printf("on by %d\n", by); }
/* the first 24 letters at most, so that nothing outside the parcel is written where no room is told */
long town_written(char *field, const char *town, long room)
{
	long n = 0;

	for (; n < 24 && town[n] && (room < 0 || n < room); n++)
		field[n] = town[n];
	printf("%.*s in %ld; ", (int)n, field, room);
	return n;
}
/* its last digits, as many as fit */
long number_written(char *field, long at, long room, unsigned number)
{
	long n = 0;

	for (; number && (room < 0 || n < room); number /= 10)
		field[at + n++] = '0' + number % 10;
	printf("%.*s in %ld; ", (int)n, field + at, room);
	return n;
}
void room_told(const char *what, const char *from, long room) { printf("%s: %.4s, %ld\n", what, from, room); }

int main(void)
{
	struct belt b = { 37 };

	parcel_written(&b, "Tromso", 4021, "Lund");
	parcel.grams = 7350;
	parcel_written(&b, "Kirkby-in-the-Vale", 60718, "Ystad");
	parcel_written(&b, "Stoke-under-the-Seven-Oaks", 9, "Upper Marsh by the Old Canal Bridge");
	stepped_on(&b);
	return 0;
}
