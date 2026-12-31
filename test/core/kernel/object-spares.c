/* Our own writing (common-type-1231): `a ?: b` with a constant first is that constant at the type of both, as `a ? a : b` is, wherever a number is asked of it. It stayed
 * as it was written: (-5) ?: 4u was -5, less than 0l. The Rust's texts; native-obj's fixture spares asks the same of the native object. */
/* c2r-mutant: alone-kept */
#define MORE(a, b) (((a) ?: (b)) > 0l)
enum depth { SHOAL = MORE (-1, 4u) ? 5 : 6, DEEP = (-7) ?: 0ul };
struct berth { unsigned slip : MORE (-1, 4u) ? 3 : 7, rest : 9; };
static const long kept = (-5) ?: 4u;
static long chart[] = { (-5) ?: 4u, (short) -7 ?: 1, (-9) ?: 1l, (signed char) -3 ?: 2u };
static char hold[MORE (-1, 4u) ? 3 : 7];
long measured (void) { char room[MORE (-1, 4u) ? 3 : 7]; room[0] = 1; return sizeof room * 100 + sizeof hold * 10 + room[0]; }
long stored (int i) { return kept ^ chart[i & 3]; }
int compared (long y) { return ((-5) ?: 4u) > y; }
int picked (long y) { switch (y) { case MORE (-5, 4u) ? 10 : 20: return 1; case (-6) ?: 4u: return 2; default: return 3; } }
int asked (void) { switch ((-5) ?: 4u) { case 4294967291u: return 1; default: return 2; } }
long numbered (void) { return SHOAL * 10 + (DEEP > 0) + sizeof DEEP; }
unsigned filled (unsigned v) { struct berth b = { .slip = v, .rest = v }; return b.slip * 1000 + b.rest; }
unsigned long summed (unsigned long y) { return y + ((-5) ?: 4u) / 2; }
/* what the type of both leaves as it is, and a first operand of 0 */
long same (long y) { return y + ((-5) ?: 4) + (0 ?: -1) + (0u ?: 9); }
/* no constant: it was right */
unsigned long run (int x) { return x ?: 4u; }
