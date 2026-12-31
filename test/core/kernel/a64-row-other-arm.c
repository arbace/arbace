/* A row in both arms, but not of the same element. What is asked decides which of two functions is called, and in both arms the address goes to it through one inline function that writes the row and gives the address back: that of boats[0] in the arm for a known number, that of boats[3] in the other. All three callers hand in 6, gcc makes a copy for it, row_out.constprop.0, answers there that the number is known, and calls boat_by_heart. In the object there is one row, against boats+0, and none against boats+0x48. So the row of boats[0] is there because the number is known, and is right to be. (At -O1 no copy is made, the number isn't known, and it's the other way round: one row, against boats+0x48. With -fno-toplevel-reorder nothing changes.) So by gcc 15.2 for aarch64 at `-std=gnu11 -ffreestanding -mgeneral-regs-only -O2 -fno-pie`.
   A lake with boats for hire: a knot is tied for a boat. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-row-other-arm.o */
/* c2r-left: row_out_for_an_hour a call of row_out, its argument 0 asked whether it is a constant and taken for none: gcc's object has a row of boats in row_out */
/* c2r-left: row_out_to_the_island a call of row_out, its argument 0 asked whether it is a constant and taken for none: gcc's object has a row of boats in row_out */
/* c2r-left: row_out_in_the_rain a call of row_out, its argument 0 asked whether it is a constant and taken for none: gcc's object has a row of boats in row_out */
/* c2r-mutant: key-twin-element */
/* c2r-mutant: key-row-offset */
struct boat { long trips; int oars, leaks; short seats, moss; int hired; };
struct guest { int coins, friends, hats; };
extern int waves, swans, rope;
int look_over_the_lake(int minute);
void call_through_the_hands(const char *what, int boat, int much, int more);
void ring_the_bell(int boat, int why);
void jetty_book(const char *when, int boat, long trips, int oars, int leaks, int seats, int hired);

struct boat boats[10];
int boat_by_heart(int n, const struct boat *beside);
int boat_from_the_blackboard(int n, const struct boat *beside);

/* a knot in the long rope for a boat, which is handed on: 8 bytes, the boat; 4 bytes, how many times the rope goes round the post; 4 bytes, how far from them the place lies where it was tied */
static inline const struct boat *tie_a_knot(const struct boat *b)
{
	__asm__ volatile("5:\n"
		"	.pushsection rope_knots, \"a\"\n"
		"	.balign 8\n"
		"	.quad %c0\n"
		"	.long 3\n"
		"	.long 5b - .\n"
		"	.popsection\n"
		: : "i" (b));
	return b;
}

static inline int row_out(int n, const struct guest *g, int minutes)
{
	struct boat *b = &boats[n];
	/* who knows the boat by heart ties the knot for the one by the steps, who doesn't for the one below the blackboard */
	int wet = __builtin_constant_p(n) ? boat_by_heart(n, tie_a_knot(&boats[0])) : boat_from_the_blackboard(n, tie_a_knot(&boats[3]));
	jetty_book("pushed off", n, b->trips, b->oars, b->leaks, b->seats, b->hired);
	for (int m = 0; m < minutes; m++) {
		int gust = look_over_the_lake(m) - waves;
		if (gust > 8) { call_through_the_hands("sit down", n, gust, m); wet += 2; continue; }
		if (b->leaks > 1) { call_through_the_hands("the tin is under the seat", n, b->leaks, wet); b->leaks--; ring_the_bell(n, 1); }
		if (swans > 3) { call_through_the_hands("don't feed them", n, swans, m); swans--; }
		b->trips += 1;
	}
	if (b->oars < 2) { call_through_the_hands("in circles again", n, b->oars, wet); b->oars = 2; ring_the_bell(n, 2); }
	if (g->friends >= b->seats) { call_through_the_hands("one of you walks", n, g->friends, b->seats); wet++; }
	if (g->hats < 1) { call_through_the_hands("whose hat is that", n, g->hats, waves); ring_the_bell(n, 3); }
	if (b->moss > 6) { call_through_the_hands("the brush", n, b->moss, wet); b->moss = 0; }
	if (rope < 5) { call_through_the_hands("hold on to the post", n, rope, minutes); rope += 12; }
	if (g->coins < 3) { call_through_the_hands("then you bail her out", n, g->coins, b->leaks); b->leaks = 0; }
	b->hired++;
	jetty_book("tied up", n, b->trips, b->oars, b->leaks, b->seats, b->hired);
	return wet;
}
int row_out_for_an_hour(const struct guest *g) { return row_out(6, g, look_over_the_lake(0)); }
int row_out_to_the_island(const struct guest *g, int minutes) { return row_out(6, g, minutes) + swans; }
int row_out_in_the_rain(const struct guest *g, int minutes) { return row_out(6, g, minutes / 3); }
