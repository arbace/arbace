// The harness of object-value-pad.c: every byte of each value, stored over bytes of 0xa5. What returns through memory is declared by its
// hidden pointer, so that no copy of the harness's own comes between.
#include <stdio.h>
#include <string.h>
struct plate { char dish; long price; short table; };
void plate_filled(void *p, int late, long price);
void letter_sent(void *l, int inside, long box);
void shelf_spanned(void *s, int wide, long from, char row);
void card_dealt(void *c, int red, long right);
long shelf_hole(char row, long book);
void *plate_empty(void *out, short table);
void *lamp_lit(void *out, long hours);
void *letter_back(void *out, int street);
long plate_shown(long price);
void lamp_hung(void *l, long hours);

static _Alignas(64) unsigned char room[64];

static void show(const char *what, const void *at, int n)
{
	const unsigned char *b = at;

	printf("%-14s", what);
	for (int i = 0; i < n; i++)
		printf("%s%02x", i % 8 ? "" : " ", b[i]);
	printf("\n");
	memset(room, 0xa5, sizeof(room));
}

long plate_seen(struct plate p)
{
	show("seen", &p, sizeof(p));
	return p.price + p.table;
}

/* old bytes on the stack */
static void __attribute__((noinline)) soil(void)
{
	volatile unsigned char old[600];

	for (int i = 0; i < 600; i++)
		old[i] = 0x5a;
	(void)old[0];
}

int main(void)
{
	long r;

	memset(room, 0xa5, sizeof(room));
	plate_filled(room, 0, 900); show("on time", room, 24);
	plate_filled(room, 1, 900); show("late", room, 24);
	letter_sent(room, 1, 1234); show("inside", room, 24);
	letter_sent(room, 0, 1234); show("outside", room, 24);
	shelf_spanned(room, 1, 0x1122334455667788, 'w'); show("wide", room, 24);
	shelf_spanned(room, 0, 0x1122334455667788, 'n'); show("narrow", room, 24);
	card_dealt(room, 1, 500); show("red", room, 24);
	card_dealt(room, 0, 500); show("black", room, 24);
	soil(); r = shelf_hole(17, 0x100); printf("hole %lx\n", r);
	soil(); plate_empty(room, 6); show("empty", room, 24);
	soil(); lamp_lit(room, 41); show("lit", room, 32);
	soil(); letter_back(room, 15); show("back", room, 24);
	soil(); r = plate_shown(77); printf("shown %ld\n", r);
	soil(); lamp_hung(room, 8); show("hung", room, 32);
	return 0;
}
