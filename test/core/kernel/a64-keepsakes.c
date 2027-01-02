/* An answer of __builtin_constant_p kept for a later statement, beside gcc's object that names neither `lost` nor `astray` (doc/core/SPEC.md §15.55). The keys of an inn. Each function here knows after its first line that there are four, so gcc 15.2 answers 1 and drops the call, and c2r's 0 would come to it: `clerk` keeps the answer in a local, `porter` sets one under the question, `maid` has it written down by a function
   that is handed the local's address, `cook` keeps it in a drawer of three, `groom` in the inn's ledger, `page` chooses by it, `boots` hands it to `tally`, who calls. What the object says is about gcc's program, not about this text, so each is refused by name. Printed are `host`, whom the 0 keeps from the call as gcc is kept from it, `guest`, whose call hangs on the number itself and on no question, and `laundry`: `shelve` calls only where the count is known, so no 0 leads there, and which of two numbers is more our text finds at run time and gcc before. No run comes to that call at all, by the numbers of the text (5 is never more than a `room` of 9 or more), and that alone spares `laundry` too, so the second mutant takes both away. The mutants don't ask, or not whether it is the 0. Arbace's own. */
/* c2r-flags: -O2 -w -fno-pie */
/* c2r-gcc-object: a64-keepsakes.o */
/* c2r-refuses: clerk the call of lost, which gcc's object names nowhere and the Rust comes to by its own answer of __builtin_constant_p */
/* c2r-refuses: porter the call of lost, which gcc's object names nowhere and the Rust comes to by its own answer of __builtin_constant_p */
/* c2r-refuses: maid the call of lost, which gcc's object names nowhere and the Rust comes to by its own answer of __builtin_constant_p */
/* c2r-refuses: cook the call of astray, which gcc's object names nowhere and the Rust comes to by its own answer of __builtin_constant_p */
/* c2r-refuses: groom the call of lost, which gcc's object names nowhere and the Rust comes to by its own answer of __builtin_constant_p */
/* c2r-refuses: page the call of astray, which gcc's object names nowhere and the Rust comes to by its own answer of __builtin_constant_p */
/* c2r-refuses: boots the call of lost, which gcc's object names nowhere and the Rust comes to by its own answer of __builtin_constant_p */
/* c2r-printed: guest host laundry note shelve tally */
/* c2r-mutant: asks-kept */
/* c2r-mutant: asks-zero+asks-kept-arm */
#define KNOWN(x) __builtin_constant_p(x)
void lost(void) __attribute__((__error__("a key is lost")));
void astray(void) __attribute__((__warning__("a key is astray")));
int hang(long);
extern int ledger;
static inline __attribute__((__always_inline__)) void note(int *slip, int word) { *slip = word; }
static inline __attribute__((__always_inline__)) void tally(int sure) { if (!sure) lost(); }
static inline __attribute__((__always_inline__)) int shelve(long towels, long room)
{
	if (KNOWN(towels) && towels > room) astray();
	return hang(towels);
}
int clerk(long keys)
{
	if (keys != 4) return 0;
	int sure = KNOWN(keys);
	if (!sure) lost();
	return hang(1);
}
int porter(long keys)
{
	if (keys != 4) return 0;
	int doubt = 1;
	if (KNOWN(keys)) doubt = 0;
	hang(2);
	if (doubt) lost();
	return hang(3);
}
int maid(long keys)
{
	if (keys != 4) return 0;
	int slip = 0;
	note(&slip, KNOWN(keys));
	if (!slip) lost();
	return hang(4);
}
int cook(long keys)
{
	if (keys != 4) return 0;
	int drawer[3] = { 0 };
	drawer[2] = KNOWN(keys);
	if (!drawer[2]) astray();
	return hang(5);
}
int groom(long keys)
{
	if (keys != 4) return 0;
	ledger = KNOWN(keys);
	if (!ledger) lost();
	return hang(6);
}
int page(long keys)
{
	if (keys != 4) return 0;
	int sure = KNOWN(keys) + 1;
	switch (sure) {
	case 1: astray(); break;
	default: hang(7);
	}
	return 1;
}
int boots(long keys)
{
	if (keys != 4) return 0;
	tally(KNOWN(keys));
	return hang(8);
}
int laundry(long room) { return room < 9 ? 0 : shelve(5, room); }
int host(long keys)
{
	int sure = KNOWN(keys);
	if (sure) lost();
	return hang(keys);
}
int guest(long keys)
{
	if (keys != 4) return 0;
	if (keys > 6) astray();
	return hang(KNOWN(keys));
}
