/* A row in both arms. What is asked decides only which function is called; the address of the table's first element goes to it through an inline function that writes the row and gives the address back, and both arms call that. So the row is there whatever gcc answers and says nothing about the answer. Both answers are here: play has callers with 0, 4 and 4 and stays one copy, the number isn't known, and it calls board_from_the_plan; sit has callers with 7 and 7, gcc makes the copy sit.constprop.0, the number is known, and it calls chair_by_heart. In the object each has one row, against boards+0 and against chairs+0. So by gcc 15.2 for aarch64 at `-std=gnu11 -ffreestanding -mgeneral-regs-only -O2 -fno-pie`.
   A chess club: pins in the plan of the room. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-row-fixed-twin.o */
/* c2r-says: ok, whole */
/* c2r-mutant-says: key-any-twin gcc's object has 1 row of boards+0 in board_pins, in the code of play, and the Rust writes 1 there: which statement gcc's come from can't be told */
struct board { long games; int pawns, stains; short wobbly, clock; int draws; };
struct chair { long sat; int legs, creaks; int warm, taken; };
struct player { int sighs, minutes, pipes; };
extern int smoke, coffee, silence;
int touch_a_piece(int square);
void hiss(const char *what, int number, int much, int more);
void look_at_the_ceiling(int number, int why);
void club_book(const char *when, int number, long games, int pawns, int stains, int clock, int draws);

struct board boards[6];
struct chair chairs[12];
int board_by_heart(int n, const struct board *first);
int board_from_the_plan(int n, const struct board *first);
int chair_by_heart(int n, const struct chair *first);
int chair_from_the_plan(int n, const struct chair *first);

/* a pin in the plan of the room: 8 bytes, the place where it was stuck in; 8 bytes, what it stands for. And that's handed on */
static inline const struct board *pin_board(const struct board *b)
{
	__asm__ volatile("1:\n"
		"	.pushsection board_pins, \"a\"\n"
		"	.balign 8\n"
		"	.quad 1b, %c0\n"
		"	.popsection\n"
		: : "i" (b));
	return b;
}
static inline const struct chair *pin_chair(const struct chair *c)
{
	__asm__ volatile("1:\n"
		"	.pushsection chair_pins, \"a\"\n"
		"	.balign 8\n"
		"	.quad 1b, %c0\n"
		"	.popsection\n"
		: : "i" (c));
	return c;
}

/* its callers have two numbers: nobody knows it by heart */
static inline int play(int n, const struct player *p, int moves)
{
	struct board *b = &boards[n];
	int taken = __builtin_constant_p(n) ? board_by_heart(n, pin_board(&boards[0])) : board_from_the_plan(n, pin_board(&boards[0]));
	club_book("white begins", n, b->games, b->pawns, b->stains, b->clock, b->draws);
	for (int m = 0; m < moves; m++) {
		int slip = touch_a_piece(m) - p->sighs;
		if (slip > 7) { hiss("touched is moved", n, slip, m); silence--; continue; }
		if (b->wobbly) { hiss("a beer mat under the leg", n, b->wobbly, m); b->wobbly = 0; }
		if (b->clock < 1) { hiss("the clock", n, b->clock, taken); b->clock += 60; look_at_the_ceiling(n, 1); }
		taken += slip > 2;
	}
	if (coffee < 1) { hiss("another pot", n, coffee, taken); coffee += 8; }
	if (b->stains > 3) { hiss("that's no bishop, that's jam", n, b->stains, b->pawns); b->stains--; look_at_the_ceiling(n, 2); }
	if (p->pipes > 1) { hiss("I can't see the king", n, p->pipes, smoke); smoke += p->pipes; }
	if (b->pawns < 16) { hiss("a button will do", n, b->pawns, taken); b->pawns = 16; }
	if (p->minutes < 5) { hiss("shall we say a draw", n, p->minutes, taken); b->draws++; look_at_the_ceiling(n, 3); }
	if (silence < 0) { hiss("silence", n, silence, smoke); silence = 0; }
	b->games++;
	club_book("mate", n, b->games, b->pawns, b->stains, b->clock, b->draws);
	return taken;
}
int play_by_the_window(const struct player *p) { return play(0, p, touch_a_piece(0)); }
int play_by_the_stove(const struct player *p, int moves) { return play(4, p, moves) + coffee; }
int play_for_the_cup(const struct player *p, int moves) { return play(4, p, moves * 2); }

/* and this one's have one: a copy is made that does */
static inline int sit(int n, const struct player *p, int games)
{
	struct chair *c = &chairs[n];
	int patience = __builtin_constant_p(n) ? chair_by_heart(n, pin_chair(&chairs[0])) : chair_from_the_plan(n, pin_chair(&chairs[0]));
	club_book("sits down", n, c->sat, c->legs, c->creaks, c->warm, c->taken);
	while (games-- > 0) {
		int yawn = touch_a_piece(games) + p->sighs;
		if (yawn > 9) { hiss("go home then", n, yawn, games); patience--; continue; }
		if (c->creaks > 5) { hiss("that chair", n, c->creaks, patience); c->creaks = 0; silence--; }
		if (c->legs < 4) { hiss("careful", n, c->legs, patience); look_at_the_ceiling(n, 4); }
		c->sat += 40;
	}
	if (c->taken) { hiss("that's the doctor's", n, c->taken, patience); c->taken = 0; look_at_the_ceiling(n, 5); }
	if (smoke > 30) { hiss("a window", n, smoke, c->warm); smoke = 0; c->warm--; }
	if (p->minutes > 90) { hiss("is he asleep", n, p->minutes, patience); look_at_the_ceiling(n, 6); }
	if (coffee > 6) { hiss("somebody drink this", n, coffee, p->pipes); coffee--; c->warm++; }
	if (patience < 0) { hiss("no more talking to the players", n, patience, silence); patience = 0; silence += 2; }
	if (c->sat > 10000) { hiss("a cushion", n, (int)c->sat, c->legs); c->sat = 0; }
	club_book("gets up", n, c->sat, c->legs, c->creaks, c->warm, patience);
	return patience;
}
int sit_and_watch(const struct player *p) { return sit(7, p, touch_a_piece(9)); }
int sit_and_wait(const struct player *p, int games) { return sit(7, p, games) - smoke; }
