/* Rows whose section no directive in the text plainly names. The arm for a number known by heart writes its row by .pushsection. The other arm's asm opens a section for waste paper, goes over to the row's section by a directive that only the assembler puts together, writes the same row there and comes back to the code: in make_the_beds .irp hands in "sect" for a name that ends in "ion", in look_for_the_umbrella a macro gets "ction" for its argument, puts it behind ".se", and is purged in the same text. Three callers with three numbers, one copy of each function, and gcc answers that the number isn't known and takes the other arm. So the object holds one row in .room_slip and one in .handle_ticket, for rooms[4] and umbrellas[6], and nothing in .waste_paper, which is there and empty; and the rows prove nothing about the number, for they stand in the arm that's taken when it isn't known. So by gcc 15.2 for aarch64 at `-std=gnu11 -ffreestanding -mgeneral-regs-only -O2 -fno-pie`.
   A hotel: a room gets a slip in the pigeonhole, a lost umbrella a ticket on the handle. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-row-spelt.o */
/* c2r-accepted: look_for_the_umbrella umbrellas+144 rows-unread .handle_ticket 1/0 */
/* c2r-accepted: make_the_beds rooms+96 rows-unread .room_slip 1/0 */
/* c2r-proof: none */
/* c2r-mutant: ck-row-spelt */
struct room { long bill; int guests, towels; short beds, moths; int slept_in; };
struct umbrella { long found; int ribs, holes; int owner, wet; };
struct guest { int coins, trunks, complaints; };
extern int soap, stairs, rain;
int knock(int door);
void ring_for_the_maid(const char *what, int number, int much, int more);
void whisper(int number, int why);
void night_book(const char *when, int number, long bill, int guests, int towels, int beds, int slept_in);

struct room rooms[6];
struct umbrella umbrellas[8];
void room_by_heart(int n);
void room_from_the_board(int n);
void umbrella_by_heart(int n);
void umbrella_from_the_board(int n);

static inline int make_the_beds(int n, const struct guest *g, int pillows)
{
	struct room *r = &rooms[n];
	int smooth = 0;
	if (__builtin_constant_p(n)) {
		/* a slip in the pigeonhole: 8 bytes, the room; 8 bytes, the place where it was written */
		__asm__ volatile("1:\n"
			"	.pushsection .room_slip, \"a\"\n"
			"	.balign 8\n"
			"	.quad %c0, 1b\n"
			"	.popsection\n"
			: : "i" (&rooms[4]));
		room_by_heart(n);
	} else {
		/* the same slip, by way of the waste paper: the directive's name is two pieces, and .irp hands in the first */
		__asm__ volatile("1:\n"
			"	.pushsection .waste_paper, \"a\"\n"
			"	.irp	piece, sect\n"
			"	.\\piece\\()ion .room_slip, \"a\"\n"
			"	.endr\n"
			"	.balign 8\n"
			"	.quad %c0, 1b\n"
			"	.popsection\n"
			: : "i" (&rooms[4]));
		room_from_the_board(n);
	}
	night_book("morning", n, r->bill, r->guests, r->towels, r->beds, r->slept_in);
	for (int p = 0; p < pillows; p++) {
		int answer = knock(p) + g->complaints;
		if (answer > 6) { ring_for_the_maid("come back later", n, answer, p); whisper(n, 1); continue; }
		if (r->moths) { ring_for_the_maid("camphor", n, r->moths, p); r->moths = 0; }
		if (soap < 1) { ring_for_the_maid("soap", n, soap, smooth); soap += 24; }
		smooth++;
	}
	if (r->towels < r->guests) { ring_for_the_maid("a towel is missing", n, r->towels, r->guests); r->bill += 3; r->towels++; }
	if (g->trunks > 4) { ring_for_the_maid("who carries all this", n, g->trunks, stairs); stairs++; whisper(n, 2); }
	if (r->beds < r->guests) { ring_for_the_maid("the folding bed", n, r->beds, r->guests); r->beds++; }
	if (g->coins < 1) { ring_for_the_maid("nothing on the pillow", n, g->coins, smooth); smooth--; }
	if (r->bill > 900) { ring_for_the_maid("they've been here since spring", n, (int)r->bill, smooth); whisper(n, 3); }
	if (r->slept_in > 200) { ring_for_the_maid("turn the mattress", n, r->slept_in, smooth); r->slept_in = 0; whisper(n, 8); }
	if (stairs > 60) { ring_for_the_maid("my knees", n, stairs, g->trunks); stairs -= 60; }
	r->slept_in += smooth > 0;
	night_book("noon", n, r->bill, r->guests, r->towels, r->beds, r->slept_in);
	return smooth;
}
int beds_for_the_pianist(const struct guest *g) { return make_the_beds(1, g, knock(0)); }
int beds_for_the_family(const struct guest *g, int pillows) { return make_the_beds(4, g, pillows) + soap; }
int beds_for_the_inspector(const struct guest *g, int pillows) { return make_the_beds(5, g, pillows * 2); }

static inline int look_for_the_umbrella(int n, const struct guest *g, int corners)
{
	struct umbrella *u = &umbrellas[n];
	int drops = 0;
	if (__builtin_constant_p(n)) {
		/* a ticket on the handle: 8 bytes, how far from them the place lies where it was tied on; 8 bytes, the umbrella; 8 bytes, its number */
		__asm__ volatile("2:\n"
			"	.pushsection .handle_ticket, \"a\"\n"
			"	.balign 8\n"
			"	.quad 2b - .\n"
			"	.quad %c0, 6\n"
			"	.popsection\n"
			: : "i" (&umbrellas[6]));
		umbrella_by_heart(n);
	} else {
		/* the same ticket, by way of the waste paper: a macro puts its argument behind the first two letters, and is thrown away */
		__asm__ volatile("2:\n"
			"	.pushsection .waste_paper, \"a\"\n"
			"	.macro	to_the rest\n"
			"	.se\\rest .handle_ticket, \"a\"\n"
			"	.endm\n"
			"	to_the	ction\n"
			"	.purgem	to_the\n"
			"	.balign 8\n"
			"	.quad 2b - .\n"
			"	.quad %c0, 6\n"
			"	.popsection\n"
			: : "i" (&umbrellas[6]));
		umbrella_from_the_board(n);
	}
	night_book("lost", n, u->found, u->ribs, u->holes, u->owner, corners);
	while (corners-- > 0) {
		int dark = knock(corners) - u->wet;
		if (dark > 5) { ring_for_the_maid("a candle", n, dark, corners); whisper(n, 4); continue; }
		if (u->holes > 3) { ring_for_the_maid("that's a sieve", n, u->holes, drops); u->holes--; u->ribs--; }
		if (rain) { ring_for_the_maid("shake it outside", n, rain, drops); u->wet++; }
		drops += 2;
	}
	if (u->ribs < 6) { ring_for_the_maid("it won't open", n, u->ribs, drops); u->ribs = 8; whisper(n, 5); }
	if (g->trunks > 9) { ring_for_the_maid("under the trunks", n, g->trunks, stairs); stairs += 2; }
	if (u->owner == g->coins) { ring_for_the_maid("that one's mine", n, u->owner, g->coins); u->owner = 0; whisper(n, 6); }
	if (g->complaints > 2) { ring_for_the_maid("take the other one", n, g->complaints, drops); drops = 0; }
	if (drops > 30) { ring_for_the_maid("a mop", n, drops, soap); soap--; whisper(n, 7); }
	if (stairs > 100) { ring_for_the_maid("we need a lift", n, stairs, drops); stairs = 0; }
	u->found++;
	night_book("found", n, u->found, u->ribs, u->holes, u->owner, drops);
	return drops;
}
int umbrella_of_the_poet(const struct guest *g) { return look_for_the_umbrella(0, g, knock(7)); }
int umbrella_of_the_widow(const struct guest *g, int corners) { return look_for_the_umbrella(6, g, corners) - rain; }
int umbrella_of_nobody(const struct guest *g, int corners) { return look_for_the_umbrella(3, g, corners + 4); }
