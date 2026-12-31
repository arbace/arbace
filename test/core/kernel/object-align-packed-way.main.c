/* object-align-packed-way.c's harness. The messages lie at odd addresses by this: `leader`, 49 bytes at a multiple of 16, is in their section, and this file is linked first, so they follow it, each a multiple of 8 bytes long and with no alignment of its own; `knot`, 4 bytes, does the same in the section of the two that are read as volatile, so that the members read lie at multiples of 4. Each line has what a function gave and the low bits of the member's address, as the unit says (modulo what the member's type asks for: 2, 4 or 8) and, in brackets, as reckoned here from the message's own address; at the end the messages are read out byte by byte, by offsets counted here.
   Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <string.h>
struct message; struct burst;
struct reading { short hour, cloud; int heat; };
struct sheet { int number; short winds[4]; long height; struct reading list[3]; };
extern unsigned long past;
int first_wind(struct message *), third_wind(struct message *), second_wind(struct message *), number_of(struct message *);
void set_first_wind(struct message *, int), add_third_wind(struct message *, int), add_a_wind(struct message *, int, int), turn_second_wind(struct message *), renumber(struct message *, int), lift(struct message *, long);
int copy_reading(struct message *, int, int), heat_at(struct message *, int), heat_once(struct message *, int), strokes(struct burst *, int), strokes_once(struct burst *, int);
void warm_up(struct message *, int, int), more_strokes(struct burst *, int, int);
int count_on(struct message *, int), count_strokes_on(struct burst *, int, int), by_copy(struct message *, int, int), by_sheet(struct sheet *, int, int);
unsigned char *tape(int);
static char leader[49] __attribute__((__aligned__(16), __section__(".tape"))) = "from the clouds";
static char knot[4] __attribute__((__aligned__(16), __section__(".level_tape"))) = "sun";
enum { WINDS = 2, NUMBER = 10, HEIGHT = 14, LIST = 24, HEAT = 4, BURST_LIST = 8 };
static void say(const char *what, int gave, int which, int offset, int wide)
{
	volatile unsigned long at = (unsigned long)tape(which) + offset;
	printf("%-17s %6d, %lu past (%lu)\n", what, gave, past, at % wide);
}
static long get(const unsigned char *at, int size)
{
	short s; int i; long l;
	if (size == 2) { memcpy(&s, at, 2); return s; }
	if (size == 4) { memcpy(&i, at, 4); return i; }
	memcpy(&l, at, 8);
	return l;
}
int main(void)
{
	struct message *m = (struct message *)tape(0), *e = (struct message *)tape(1), *n = (struct message *)tape(3);
	struct burst *b = (struct burst *)tape(2), *q = (struct burst *)tape(4);
	struct sheet *s = (struct sheet *)tape(5);
	printf("%s, %s\n", leader, knot);
	say("first_wind", first_wind(m), 0, WINDS, 2);
	set_first_wind(m, 111); say("set_first_wind", 0, 0, WINDS, 2);
	say("third_wind", third_wind(e), 1, WINDS + 4, 2);
	add_third_wind(e, 1000); say("add_third_wind", 0, 1, WINDS + 4, 2);
	add_a_wind(e, 3, 500); say("add_a_wind", 0, 1, WINDS + 6, 2);
	say("second_wind", second_wind(m), 0, WINDS + 2, 2);
	turn_second_wind(m); say("turn_second_wind", 0, 0, WINDS + 2, 2);
	say("number_of", number_of(e), 1, NUMBER, 4);
	renumber(m, 99); say("renumber", 0, 0, NUMBER, 4);
	lift(m, 1L << 40); say("lift", 0, 0, HEIGHT, 8);
	say("copy_reading", copy_reading(m, 0, 2), 0, LIST + 16, 4);
	say("heat_at", heat_at(e, 1), 1, LIST + 8 + HEAT, 4);
	warm_up(m, 1, 12); say("warm_up", 0, 0, LIST + 8 + HEAT, 4);
	say("heat_once", heat_once(n, 1), 3, LIST + 8 + HEAT, 4);
	say("strokes", strokes(b, 4), 2, BURST_LIST + 16, 4);
	more_strokes(b, 1, 33); say("more_strokes", 0, 2, BURST_LIST + 4, 4);
	say("strokes_once", strokes_once(q, 1), 4, BURST_LIST + 4, 4);
	say("count_on", count_on(m, 5), 0, NUMBER, 4);
	say("count_on", count_on(e, 1000), 1, NUMBER, 4);
	say("count_strokes_on", count_strokes_on(b, 3, 7), 2, BURST_LIST + 12, 4);
	say("by_copy", by_copy(e, 0, 8), 1, 0, 8);
	say("by_sheet", by_sheet(s, 2, 6), 5, 0, 4);
	for (int i = 0; i < 4; i++) {
		if (i == 2) continue;
		const unsigned char *t = tape(i);
		printf("message %c: sender %d, winds %ld %ld %ld %ld, number %ld, height %ld, count %d, readings", t[0], t[1], get(t + WINDS, 2), get(t + WINDS + 2, 2), get(t + WINDS + 4, 2), get(t + WINDS + 6, 2), get(t + NUMBER, 4), get(t + HEIGHT, 8), t[22]);
		for (int r = 0; r < t[22]; r++) printf(" %ld/%ld/%ld", get(t + LIST + 8 * r, 2), get(t + LIST + 8 * r + 2, 2), get(t + LIST + 8 * r + HEAT, 4));
		printf("\n");
	}
	for (int i = 2; i < 5; i += 2) {
		const unsigned char *t = tape(i);
		printf("burst %c: number %ld, gusts %ld, strokes", t[0], get(t + 2, 4), get(t + 6, 2));
		for (int k = 0; k < get(t + 6, 2); k++) printf(" %ld", get(t + BURST_LIST + 4 * k, 4));
		printf("\n");
	}
	printf("sheet: number %d, winds %d %d %d %d, height %ld, heat %d %d %d\n", s->number, s->winds[0], s->winds[1], s->winds[2], s->winds[3], s->height, s->list[0].heat, s->list[1].heat, s->list[2].heat);
	return 0;
}
