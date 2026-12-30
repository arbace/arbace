// Fixture of c2r's objects: a ferry's crew asks who called and where its own frame is, in a unit whose options ask 16 bytes of `nop` before
// each function's entry, the entry at a multiple of 16, a row that says where the bytes begin, and that a function clear, before it returns, the registers it used. rustc gives
// neither the bytes, the row nor the clearing to a function that is asm alone, so c2r's entry of each says them itself: what the entry wrote is
// cleared, but not a result's registers. The last one, whose array has the length of its argument, is a function of rustc's own, whose
// bytes are an option of rustc's: only the helper beside it is c2r's, in the same section, and seen in the text alone.
// SPEC: doc/core/SPEC.md §15.36. Arbace's own, EPL-1.0.
/* c2r-flags: -falign-functions=16 -fpatchable-function-entry=16,16 -fzero-call-used-regs=used-gpr -fcf-protection=none -mfunction-return=thunk-extern */
/* c2r-text: ".balign 16", "771:", ".skip 16, 0x90" */
/* c2r-text: ".pushsection .text.hold, */
/* c2r-local: mate_asks mate_asks */
/* c2r-text: ".pushsection __patchable_function_entries, */
/* c2r-mutant: ra-room */
/* c2r-mutant: ra-row */
/* c2r-mutant: ra-clear */
/* c2r-mutant: ra-clear-result */
/* c2r-mutant: ra-bare */
/* c2r-mutant: ra-room-own */

#define CALLER() __builtin_return_address(0)
#define FRAME() ((struct frame *)__builtin_frame_address(0))

struct frame { struct frame *up; void *back; };
struct load { long cars, people; };
struct post { const char *name; void *(*asks)(int open); };

/* the harness's */
extern void *called_from;
extern long aboard;
void stowed(long *row, int n);

/* who called */
void *captain_asks(int open)
{
	return open ? CALLER() : 0;
}

/* a name that is a register of the assembler's too */
void *st(int open)
{
	return open ? CALLER() : 0;
}

/* one that wants no room of its own */
__attribute__((__patchable_function_entry__(0, 0))) void *cook_asks(int open)
{
	return open ? CALLER() : 0;
}

static void *mate_asks(int open)
{
	aboard += open;
	return CALLER();
}

const struct post posts[] = { { "captain", captain_asks }, { "mate", mate_asks } };

__attribute__((__weak__)) void *pilot_asks(int open)
{
	aboard -= open;
	return CALLER();
}

void *bell_rung(int times, ...)
{
	__builtin_va_list l;

	__builtin_va_start(l, times);
	while (times-- > 0)
		aboard += __builtin_va_arg(l, long);
	__builtin_va_end(l);
	return CALLER();
}

/* where the frame is, with one argument, two, three and seven */
long deck_one(long cars)
{
	called_from = FRAME()->back;
	return cars * 2;
}

long deck_two(long cars, long vans)
{
	called_from = FRAME()->back;
	return cars * 2 + vans * 3;
}

long deck_three(long cars, long vans, long bikes)
{
	called_from = FRAME()->back;
	return cars * 2 + vans * 3 + bikes;
}

long deck_seven(long a, long b, long c, long d, long e, long f, long g)
{
	called_from = FRAME()->back;
	return a + b * 2 + c * 3 + d * 4 + e * 5 + f * 6 + g * 7;
}

/* so little work that the frame's address stays where the entry put it, unless that is cleared */
long mast_three(long low, long mid, long high)
{
	(void)mid;
	return low + high + (FRAME()->back != 0);
}

long mast_seven(long low, long b, long c, long d, long e, long f, long high)
{
	(void)b, (void)c, (void)d, (void)e, (void)f;
	return FRAME()->back ? low + high : 0;
}

/* a result in two registers */
struct load both_decks(long cars, long people)
{
	struct load l = { cars + 1, people + cars };

	called_from = FRAME()->back;
	return l;
}

/* an array as long as the argument says, in a section of its own */
__attribute__((__section__(".text.hold"))) long hold_filled(int n)
{
	long row[n], sum = 0;

	stowed(row, n);
	for (int i = 0; i < n; i++)
		sum += row[i];
	return sum;
}
