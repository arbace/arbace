/* Our own writing: a turnstile's tallies. Each switch's index is known where it stands, or at the call, and a label has another sign or width than it, or both pass what a long holds:
 * index and labels are compared as the index's promoted type has them. The last three turn the other way: conversions between a mask and its switch.
 * nobj-mutant: case-bare
 * nobj-mutant: cased-through
 */
#define LAID static inline __attribute__((__always_inline__))

/* the closed gate's mark, all bits set, in three widths */
int closed(int n) { switch (~0ul) { case -1: n += 7; break; default: n += 9; } return n; }
int shut(int n) { switch (~0u) { default: n += 9; break; case -1: n += 7; } return n; }
int barred(int n) { switch (-1) { case 0xffffffffu: n += 7; break; default: n += 9; } return n; }
int locked(int n) { switch (-1l) { case 0xffffffffffffffffu: n += 7; break; default: n += 9; } return n; }
/* a label wider than its index comes round to nought */
int round_to(int n) { switch (0) { case 0x100000000l: n += 7; break; default: n += 9; } return n; }
/* eight below nought, as an unsigned tally has it; a range of such; the lowest two bits of one */
int below(int n) { switch (18446744073709551608ul) { case -8: n += 7; break; case 8: n += 3; } return n; }
int band(int n) { switch (3ul - 30ul) { case -40 ... -20: n += 7; break; default: n += 9; } return n; }
int lowest(int n) { switch ((3ul - 30ul) & 3) { case 1: n++; break; case 2: n += 5; break; } return n; }

/* a tally that each call gives: the top bit's two sides, one below nought, and none of them */
LAID int gate(unsigned long tally, int n)
{
	switch (tally) {
	case -1: return n + 1;
	case 3ul - 30ul: return n + 2;
	case 0x7ffffffffffffffeul ... 0x8000000000000001ul: return n + 3;
	case 12: return n + 4;
	default: return n + 5;
	}
}
int gates(int n) { return ((((gate(~0ul, n) * 10 + gate(-27, 0)) * 10 + gate(1ul << 63, 0)) * 10 + gate(12, 0)) * 10 + gate(13, 0)); }
LAID int arm(signed char side, int n) { switch (side) { case 0xffffffffu: return n + 1; case 255: return n + 2; case 0x100000003l: return n + 3; default: return n + 5; } }
int arms(int n) { return (arm(-1, n) * 10 + arm(3, 0)) * 10 + arm(4, 0); }

/* the same labels asked of a tally that nobody knows before */
int asked(unsigned long tally) { return gate(tally, 20); }

/* the top bit of a byte: as a signed byte it is none of the cases, so the default is entered; as an unsigned one it is; cut off it is nought */
int worn(int token) { switch ((signed char)(token & 0x80)) { case 0: return 1; case 0x80: return 2; default: return 3; } }
int fresh(int token) { switch ((unsigned char)(token & 0x80)) { case 0: return 1; case 0x80: return 2; default: return 3; } }
int clipped(int token) { switch ((unsigned char)(token & 0x180)) { case 0: return 1; case 0x180: return 2; case 0x100: return 4; case 0x80: return 5; } return 6; }
/* the top bit of a long with the lowest, each of the four has its case */
int ends(unsigned long tally) { switch (tally & 0x8000000000000001ul) { case 0: return 1; case 1: return 2; case 1ul << 63: return 3; case (1ul << 63) + 1: return 4; } return 5; }
