/* What a caller knows of a number that the function called reads anew (doc/core/SPEC.md §15.55): a ferry's seats and its hour stand in a structure, and each function of the quay asks whether gcc knows something of them that only its caller's condition says, or the caller's hand. `full`: as many wait as there are
   seats, so their difference is known. `late`: it leaves after fifty and the clock is before twenty. `room`: there is a seat for every one, beside a constant handed over. `sure`: the seats themselves are handed over and compared with the ferry's. `alone`: a comparison and a product with one of a size, which is
   none, so both are 0. gcc 15.2 keeps the call in these five (-O1, -O2, -Os). `wait` says nothing of the clock, and there gcc leaves the call out. c2r reads a call by an outline first, without what is in memory and without sizes: a number reckoned of those is open there, not the running program's, so the
   function is read in full and refused by name. The mutant takes it for the running program's and leaves all five calls out without a word. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fno-strict-overflow */
/* c2r-refused: full: an assertion c2r cannot decide: the call of none_over */
/* c2r-refused: late: an assertion c2r cannot decide: the call of gone */
/* c2r-refused: room: an assertion c2r cannot decide: the call of all_in */
/* c2r-refused: sure: an assertion c2r cannot decide: the call of counted */
/* c2r-refused: alone: an assertion c2r cannot decide: the call of nobody */
/* c2r-printed: seat_all run_for board recount punch wait */
/* c2r-gcc-refuses: declared with attribute error: */
/* c2r-mutant: sites-runs-open */
#define ALWAYS static inline __attribute__((__always_inline__))
void none_over(void) __attribute__((__error__("not a seat is over")));
void gone(void) __attribute__((__error__("it is known who comes first")));
void all_in(void) __attribute__((__error__("everybody has a seat")));
void counted(void) __attribute__((__error__("the seats were counted before")));
void nobody(void) __attribute__((__error__("nobody has a ticket")));
int cast_off(long, const char *);
struct ferry { char name[8]; long seats, leaves; };
ALWAYS int seat_all(const struct ferry *f, long queue)
{
	long over = f->seats - queue;
	if (__builtin_constant_p(over * 2) && over == 0) none_over();
	return cast_off(over, f->name);
}
ALWAYS int run_for(const struct ferry *f, long clock)
{
	if (__builtin_constant_p(f->leaves > clock)) gone();
	return cast_off(clock, f->name);
}
ALWAYS int board(const struct ferry *f, long queue, int decks)
{
	if (__builtin_constant_p(f->seats >= queue && decks < 3)) all_in();
	return cast_off(queue, f->name);
}
ALWAYS int recount(const struct ferry *f, long seats)
{
	if (__builtin_constant_p(f->seats != seats)) counted();
	return cast_off(seats, f->name);
}
ALWAYS int punch(long queue, long clock, char *ticket)
{
	if (__builtin_constant_p((queue < clock) & (__builtin_object_size(ticket, 0) > 30)) && __builtin_constant_p(queue * (__builtin_object_size(ticket, 0) > 30))) nobody();
	ticket[0] = 'x';
	return cast_off(queue, ticket);
}
int full(const struct ferry *f, long queue)
{
	if (f->seats == queue) return seat_all(f, queue);
	return cast_off(0, f->name);
}
int late(const struct ferry *f, long clock)
{
	if (f->leaves > 50 && clock < 20) return run_for(f, clock);
	return 0;
}
int room(const struct ferry *f, long queue)
{
	if (f->seats >= queue) return board(f, queue, 2);
	return 1;
}
int sure(const struct ferry *f)
{
	return recount(f, f->seats);
}
int alone(long queue, long clock)
{
	char ticket[16];
	return punch(queue, clock, ticket);
}
int wait(const struct ferry *f, long clock)
{
	return run_for(f, clock);
}
