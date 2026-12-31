/* a64-key-any-object.c's question of an array that no other unit sees, whose place the assembler writes as its section's and a distance, and of two functions of the same code, which gcc 15.2 folds
   into one, the other a jump to it: the row stands in the one alone, and counts for both (doc/core/SPEC.md §15.34, item 8). A harbour's berths: the harbour master's tug lies at 4, storm or
   none; a ship may come to any. A function that no call gives a number c2r knows has no copy at all, and is asked about at each call all the same, and so is a function's question of a local of its own. A function on
   the way there that isn't inline goes to C with its caller, for in the Rust it would know the number no better. For aarch64; Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-key-any-own.o */
/* c2r-left: tug_out gcc's object has a row of berths there */
/* c2r-left: tug_back gcc's object has a row of berths in tug_out, which may be this call's */
/* c2r-left: ice_on gcc's object has a row of berths there */
/* c2r-left: mole a question of its own whether something is a constant, answered 0 here: gcc's object has a row of berths there */
/* c2r-left: pilots gcc's object has a row of berths in pilot, which may be this call's */
/* c2r-left: guide gcc may have a number for it in pilots, which stays in C and calls it there */
/* c2r-left: pilot gcc may have a number for it in pilots, which stays in C and calls it there */
/* c2r-accepted: ferry berths+40 rows .harbour 1/1 */
/* c2r-text: fn c2r_key_moor__2( */
/* c2r-text: fn c2r_key_moor__any( */
/* c2r-mutant: key-any-unasked */
/* c2r-mutant: key-any-folded */
/* c2r-mutant: key-zero-unasked */
/* c2r-mutant: key-own-unasked */
/* c2r-mutant: key-any-alone */
struct berth { long rope; int ships; short lamp; };
static struct berth berths[6];
extern int horn(int);
int storms;

/* the row: how far the berth's count lies, how far the place in the code, and two marks */
static inline __attribute__((__always_inline__)) void log_in(const int *const ships)
{
	__asm__ volatile("3:	clrex\n	.pushsection .harbour, \"a\"\n	.balign 8\n	.8byte %c0 - .\n	.4byte 3b - .\n	.hword 7, 0\n	.popsection" : : "i"(ships));
}
static inline __attribute__((__always_inline__)) void moor(const unsigned berth)
{
	if (!__builtin_constant_p(berth)) {
		berths[berth].ships++;
		return;
	} else
		log_in(&berths[berth].ships);
}

void ferry(void) { moor(2); berths[2].lamp = 1; }
int ship(int berth) { moor(berth); return berths[berth].ships; }

int tug_out(int storm)
{
	int berth;
	if (storm) { storms++; berth = 4; } else berth = 4;
	moor(berth);
	return horn(storm) * horn(storm + 2) - horn(storm ^ 5) * horn(storm ^ 9) + 7 * horn(storm ^ 17) + horn(storm ^ 33);
}
int tug_back(int storm)
{
	int berth;
	if (storm) { storms++; berth = 4; } else berth = 4;
	moor(berth);
	return horn(storm) * horn(storm + 2) - horn(storm ^ 5) * horn(storm ^ 9) + 7 * horn(storm ^ 17) + horn(storm ^ 33);
}

/* in winter a berth is laid up: its lamp is out, and the log says where, if that is known beforehand */
static inline __attribute__((__always_inline__)) void lay_up(int berth)
{
	berths[berth].lamp = 0;
	if (__builtin_constant_p(berth))
		log_in(&berths[berth].ships);
}
static inline __attribute__((__always_inline__)) void sound(int berth) { berths[berth].rope = 0; lay_up(berth); }
/* the ice comes to the third berth, from whichever side one counts */
void ice_on(int from_the_sea)
{
	int berth = from_the_sea ? 2 : 0;
	if (!from_the_sea) berth += 2;
	sound(berth);
}
void thaw(int berth) { sound(berth); berths[berth].lamp = 1; }
/* the mole has the last berth for itself, at ebb and at flood, and asks for itself */
void mole(int ebb)
{
	int berth = ebb ? 5 : 1;
	if (!ebb) berth *= 5;
	if (__builtin_constant_p(berth)) log_in(&berths[berth].ships);
	else berths[berth].ships += 2;
}

/* the pilots tie up at the fourth berth, calm or not, one after the other */
static __attribute__((__noinline__)) int pilot(int berth) { lay_up(berth); return horn(berth + 1); }
static __attribute__((__noinline__)) int guide(int berth) { return pilot(berth) + horn(2); }
int pilots(int calm)
{
	int berth = 3;
	if (!calm) { storms++; berth = 3; }
	return guide(berth);
}
