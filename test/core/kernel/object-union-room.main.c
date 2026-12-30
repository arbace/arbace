// The harness of object-union-room.c.
#include <stdio.h>
struct coat { union { const char *owner; int : 32; }; char hook; };
union tally { long total; short part; long : 40; };
struct lane { union tally in; union { short left; int : 9, : 0; int both; } out; char open; };
union dial { int whole; int low : 12; };
union slot { short coin; long : 40; };
union step { short high; int : 8; } __attribute__((aligned(4)));
union scale { float grams; int : 32; };
int coat_hung(struct coat *rail, int hooks, const char *owner);
const char *coat_fetched(struct coat *rail, char hook);
long tally_sum(union tally a, union tally b);
union tally lane_closed(struct lane *l, short late);
int named(union dial *d, int turn);
int wider(union slot *row, int n);
int raised(union step *s);
float floating(union scale *s, float tare);

int main(void)
{
	struct coat rail[2] = { { { 0 }, 0 } };
	struct lane l = { { 900000000001 }, { .both = 0x20003 }, 1 };
	union tally a = { .total = 5000000000 }, b = { .total = 0x7ffff };
	union dial d = { 0x12345678 };
	union slot row[3] = { { 5 }, { 20 }, { -3 } };
	union step s[2] = { { 1 }, { 6 } };
	union scale w = { 750.5f };
	const char *who;
	int r;

	r = coat_hung(rail, 2, "Ada"); printf("hung at %d\n", r);
	r = coat_hung(rail, 2, "Bo"); printf("hung at %d\n", r);
	r = coat_hung(rail, 2, "Cy"); printf("hung at %d\n", r);
	who = coat_fetched(rail, 'b'); printf("fetched %s, left %s\n", who, rail[1].owner ? "one" : "none");
	r = coat_hung(rail, 2, "Cy"); printf("hung at %d: %s %c\n", r, rail[1].owner, rail[1].hook);
	printf("sum %ld\n", tally_sum(a, b));
	a = lane_closed(&l, -2); printf("closed at %ld, out %x, open %d\n", a.total, l.out.both, l.open);
	r = named(&d, 0x9ab); printf("named %x\n", r);
	r = wider(row, 3); printf("wider %d\n", r);
	r = raised(s); printf("raised %d\n", r);
	printf("floating %.2f\n", floating(&w, 50.25f));
	return 0;
}
