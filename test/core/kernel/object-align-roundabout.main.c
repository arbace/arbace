/* object-align-roundabout.c's harness. The trunks squeezed in stand 24 spans past a pillar by this: `umbrellas`, 24 bytes at a multiple of 256, is in their section, and this file is linked first, so they all follow it, each a whole number of 256 bytes long and at a multiple of 8. Each line has the trunk's coins, read here through the address the unit gave of the trunk by its name; how far from there the trunk was found by the roundabout way, which is 0; and how far past a pillar, as the unit says and, in brackets, as this file reckons it from the number.
   Arbace's own, EPL-1.0. */
#include <stdio.h>
struct trunk { long coins; int gloves; short hats; unsigned char tag[6]; } __attribute__((__aligned__(256)));
struct slip { unsigned long found, past_pillar; };
typedef unsigned long tip(int, struct slip *);
tip tip_red, tip_green, tip_amber, tip_blue, tip_white, tip_ivory, tip_black, tip_brown, tip_grey, tip_olive, tip_silver, tip_gold;
static char umbrellas[24] __attribute__((__aligned__(256), __section__(".cloakroom"))) = "in the cloakroom";
static int leave(const char *name, tip *way, int coins)
{
	struct slip s = { 1, 999 };
	volatile unsigned long at = way(coins, &s);
	if (!at) { printf("%-7s lost\n", name); return 0; }
	printf("%-7s %4ld coins, found %ld away, %lu past a pillar (%lu)\n", name, ((const struct trunk *)at)->coins, (long)(s.found - at), s.past_pillar, at % 256);
	return at % 256 != 0;
}
int main(void)
{
	int off = 0;
	printf("%s\n", umbrellas);
	off += leave("red", tip_red, 1);
	off += leave("green", tip_green, 2);
	off += leave("amber", tip_amber, 3);
	off += leave("blue", tip_blue, 4);
	off += leave("white", tip_white, 5);
	off += leave("ivory", tip_ivory, 6);
	off += leave("black", tip_black, 7);
	off += leave("brown", tip_brown, 8);
	off += leave("grey", tip_grey, 9);
	off += leave("olive", tip_olive, 10);
	printf("%d of 10 stand past a pillar\n", off);
	off = leave("silver", tip_silver, 11);
	off += leave("gold", tip_gold, 12);
	printf("%d of 2 stand past a pillar\n", off);
	return 0;
}
