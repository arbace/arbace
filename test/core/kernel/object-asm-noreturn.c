/* An asm statement whose end C says is never reached, `__builtin_unreachable()` after it (doc/core/SPEC.md §15.32): Rust's noreturn, no call
   behind it (rustc puts a ud2 of its own there). A potter's kiln, the task this file's own: where the firing is over the statement puts the number of the
   cone that has melted into eax, the place of a word into rdx, and stops the program; the harness reads both where it stopped. Alone in a `do { } while (0)`, with an
   operand in a register and a number written into a section, with empty statements before the unreachable, in a switch. A bell, which rings and lets the program go on, is no noreturn. A statement with
   an output or a clobbered register, one whose block runs a cleanup after it, and one with a statement between
   stay as they are (object-asm-noreturn-not.c). Judged against gcc's object of this file (object-asm-noreturn.main.c). Arbace's own, EPL-1.0. */
/* c2r-insns: int3|hlt|callq? */
/* c2r-mutant: asm-noreturn */
/* c2r-mutant: asm-noreturn-barrier */
extern int heat(int shelves);

/* the cone and the word, and the program stands still; the two registers are not named, for nothing of the program comes after */
#define MELTS(cone_, word_) \
	do { \
		__asm__ __volatile__("movl %[cone], %%eax\n" \
				     "\tleaq %c[word](%%rip), %%rdx\n" \
				     "\tint3" \
				     : : [cone] "i" (cone_), [word] "i" (word_)); \
	} while (0)
#define FIRED(cone, word) do { MELTS(cone, word); __builtin_unreachable(); } while (0)
/* the same said to a potter who goes on */
#define BELL(cone_, word_) \
	__asm__ __volatile__("movl %[cone], %%eax\n\tleaq %c[word](%%rip), %%rdx\n\tint3" \
			     : : [cone] "i" (cone_), [word] "i" (word_) : "rax", "rdx")

/* the function's end is the firing's */
int glaze(int shelves)
{
	int above = heat(shelves) - 7 * shelves;
	if (above < 14) return above;
	FIRED(14, "the glaze runs");
}
int turns(int shelves)
{
	int sum = heat(shelves);
	if (shelves & 1) {
		BELL(3, "turn the pots");
		sum -= 5;
	}
	return sum * 2;
}
/* the statement itself before it, what it takes in a register, and the number of its vent in a section beside */
int draught(int holes)
{
	if (holes % 4 == 0) {
		__asm__ __volatile__("hlt\n"
				     "\t.pushsection vents, \"a\"\n"
				     "\t.long %c[vent]\n"
				     "\t.popsection"
				     : : "D" (holes * 10 + 1), [vent] "i" (5207) : "memory");
		__builtin_unreachable();
	}
	return heat(holes % 4) - holes;
}
/* nothing between them but barriers of the compiler's own, in the same block or at the head of the next */
int coals(int shovels)
{
	int ash = heat(shovels);
	if (ash == 21) {
		MELTS(17, "ash up to the grate");
		__asm__ __volatile__("" : : : "memory");
		__builtin_unreachable();
	}
	for (; shovels > 12; shovels -= 3)
		if (shovels == 19) {
			MELTS(19, "the grate bends");
			do { __asm__ __volatile__(""); { __asm__ __volatile__("" : : : "memory"); __builtin_unreachable(); } } while (ash);
		}
	return ash * 10 + shovels;
}
/* in one way of several */
int door(int hour)
{
	switch (hour) {
	case 4: return heat(hour) - 30;
	case 2: FIRED(23, "the door is open");
	case 9: hour = 40;
	default: return hour * hour;
	}
}
