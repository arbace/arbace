/* An address in an asm statement's `"i"` operand that is known only when gcc has worked out an index: an always_inline function asks `__builtin_constant_p` of it, and the arm for a known one leaves a row in a section of its own, with the place and the address of a member of that very element. gcc 15.2 for aarch64 at `-O2 -fno-pie` leaves two rows here, for `bells[3]` of the literal and `bells[5]` of the local that is written twice, and takes the plain arm in the two others; `by_the_book` has no symbol, as it is taken whole into its one caller. Without `-fno-pie` or `-fno-pic` that gcc refuses the text ("impossible constraint"), since it builds position-independent code by default and an address is no constant there.
   The bells of a tower: whoever pulls a rope whose number is known beforehand has it painted on the wall, once and for all; any other pull is written on the slate as it happens. Both say which bell's rope was pulled.
   gcc's object is asked (doc/core/SPEC.md §15.34, item 8): who pulls a rope whose number gcc has stays in C, and so does one whom the object doesn't name. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-pie */
/* c2r-gcc-object: a64-key-any-object.o */
/* c2r-left: strike_vespers gcc's object has a row of bells there */
/* c2r-left: by_the_book gcc's object has no function by_the_book, which it may have taken into another */
/* c2r-text: fn c2r_key_pull__3( */
/* c2r-text: fn c2r_key_pull__any( */
/* c2r-mutant: key-any-unasked */
/* c2r-mutant: key-any */
struct bell { long weight; short note; int strokes; unsigned char rope[8]; };
struct bell bells[7] = { { 900, 1 }, { 700, 3 }, { 520, 5 }, { 430, 6 }, { 310, 8 }, { 240, 10 }, { 180, 12 } };
const unsigned char *slate[16];
unsigned int pulls;
extern int hymn_board[4];

/* a row of the wall: 8 bytes, the rope; 12 bytes of paint; 4 bytes, how far the place lies from them. At the place itself the ringer gives way a moment, for the rope to swing back */
static inline __attribute__((__always_inline__)) void paint(const unsigned char *const rope)
{
	__asm__ volatile("1:	yield\n"
		"	.pushsection .tower_wall, \"a\"\n"
		"	.balign 8\n"
		"	.quad %c0\n"
		"	.asciz \"pulled here\"\n"
		"	.word 1b - .\n"
		"	.popsection\n"
		: : "i" (rope));
}
static inline __attribute__((__always_inline__)) void pull(int bell)
{
	if (__builtin_constant_p(bell))
		paint(&bells[bell].rope[0]);
	else
		slate[pulls++ % 16] = &bells[bell].rope[0];
}

/* the number stands in the text */
void strike_noon(void) { pull(3); bells[3].strokes += 12; }

/* the number is in the text only for who reckons: 1, and 4 more */
void strike_vespers(int guests)
{
	int bell = 1;
	bells[bell].strokes += guests;
	bell += 4;
	pull(bell);
	bells[bell].strokes++;
}

/* whoever calls knows it, and nobody here does */
int strike_as_asked(int bell)
{
	pull(bell);
	return ++bells[bell].strokes;
}

/* handed on through a local; its one caller reads the number from the board */
static void by_the_book(int number, int times)
{
	int bell = number;
	pull(bell);
	bells[bell].strokes += times;
}
void strike_hymn(int verse) { by_the_book(hymn_board[verse & 3], 2); }
