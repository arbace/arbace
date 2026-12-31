/* object-align-rows.c's harness. The pipes stand 48 past a multiple of 64 by this: `bench`, 48 bytes at a multiple of 64, is in their section, and this file is linked first, so they follow it, each 64 bytes long and every row at a multiple of 8. (48 is a multiple of 16, which gcc on x86-64 wants where it copies a whole object of such a type.) Each line has what a function gave, the low bits of the element's address as the unit says and, in brackets, as reckoned here; at the end every pipe and bell is read out.
   Arbace's own, EPL-1.0. */
#include <stdio.h>
struct pipe { long length; int air; short pitch, dents; unsigned char stop[12]; } __attribute__((__aligned__(64)));
struct bell { int weight, strokes; short crack; } __attribute__((__aligned__(64)));
extern unsigned long past;
long file_the_flutes(int, int), measure_reeds(int), measure_flutes(int), tap_a_flute(int);
int spare_flute(int, int), blow_the_reeds(int, int), pull_the_drone(int), pull_a_reed(int, int), ring_the_chime(int, int);
unsigned long place(int);
static char bench[48] __attribute__((__aligned__(64), __section__(".organ_loft"))) = "up in the loft";
static void say(const char *what, long gave, int which)
{
	volatile unsigned long at = place(which);
	printf("%-16s %7ld, %lu past (%lu)\n", what, gave, past, at % 64);
}
int main(void)
{
	printf("%s\n", bench);
	say("file_the_flutes", file_the_flutes(1, 15), 1);
	say("spare_flute", spare_flute(3, 0), 0);
	say("blow_the_reeds", blow_the_reeds(1, 2), 9);
	say("blow_the_reeds", blow_the_reeds(0, 1), 5);
	say("measure_reeds", measure_reeds(3), 9);
	say("measure_flutes", measure_flutes(4), 3);
	say("pull_the_drone", pull_the_drone(7), 10);
	say("pull_a_reed", pull_a_reed(2, 3), 6);
	say("tap_a_flute", tap_a_flute(2), 2);
	say("ring_the_chime", ring_the_chime(2, 5), 13);
	for (int i = 0; i < 11; i++) {
		volatile unsigned long at = place(i);
		const struct pipe *p = (const struct pipe *)at;
		printf("pipe %2d: %-8s length %ld, air %d, pitch %d, dents %d\n", i, (const char *)p->stop, p->length, p->air, p->pitch, p->dents);
	}
	for (int i = 11; i < 14; i++) {
		volatile unsigned long at = place(i);
		const struct bell *b = (const struct bell *)at;
		printf("bell %d: weight %d, strokes %d, crack %d\n", i - 10, b->weight, b->strokes, b->crack);
	}
	return 0;
}
