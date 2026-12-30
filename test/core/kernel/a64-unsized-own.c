/* A table whose size the text says only further down: declared with `[]`, used, then defined with its elements. The type in sight has no size, and what the unit asks of the object, whether it is aligned less than its type, goes by the elements'.
   The peals of a bell tower: a change is a bell and its beats; the ringer asks for one by its number, for the first or for the end of the peal. Each table is used before its definition and after it, in functions and in other
   objects' initializers, and in a sizeof after it. Beside the peal: a table that is only read, one that functions write, one aligned over its elements, one that other units see, a structure with an array of no size at its end, and pointers to an array of no size and to one of three, given the
   whole table's address on both sides of its definition: returned, handed on, compared and in an initializer. Before the definition that address has the type in sight, so the text casts it (late-address). Judged with a64-unsized-own.main.c. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-text: static mut peal: [change; 3] = [ */
/* c2r-text: (&raw mut peal as *mut change).wrapping_add(n as usize) */
/* c2r-text: static mut early: *mut [i32; 0] = &raw mut rung as *mut [i32; 0]; */
/* c2r-text: &raw mut rung as *mut [i32; 0] as *mut [i32; 3] */
/* c2r-text: sum(&raw mut rung as *mut [i32; 0], 3) */
/* c2r-text: all as usize == &raw mut rung as *mut [i32; 0] as usize */
/* c2r-mutant: under-unsized */
/* c2r-mutant: late-address */
struct change { const char *bell; int beats; struct change *next; };
static struct change peal[];
static const short pause[];
static int rung[];
static int far_bells[] __attribute__((__aligned__(32)));
extern struct change chimes[];
struct card { int bells; char order[]; };
static struct card card;
static struct change *start = peal, *second = &peal[1];
static const short *const rest = &pause[2];

struct change *step(int n) { return peal + n; }
const char *bell(int n) { return peal[n].bell; }
int pause_after(int n) { return pause[n]; }
int ring(int n)
{
	struct change *c = &peal[n];
	rung[n] += c->beats;
	c->next = n ? &peal[n - 1] : 0;
	return rung[n];
}
int far_bell(int n) { far_bells[n] += 1; return far_bells[n] + (int)((unsigned long)far_bells & 31); }
int chime(int n) { return chimes[n].beats; }
char first(void) { return card.order[0]; }
static int (*early)[] = &rung, (*early_three)[3] = &rung;
__attribute__((__noinline__)) static int sum(int (*all)[], int n) { return n ? (*all)[n - 1] + sum(all, n - 1) : 0; }
__attribute__((__noinline__)) static int last_of(int (*all)[3]) { return (*all)[2]; }
int (*all_rung(void))[] { return &rung; }
int (*three_rung(void))[3] { return &rung; }
int rung_so_far(void) { return sum(&rung, 3) * 100 + last_of(&rung); }
int is_rung(int (*all)[]) { return all == &rung; }

static struct change peal[] = { { "treble", 3, 0 }, { "second", 5, 0 }, { "tenor", 8, 0 } };
static const short pause[] = { 1, 1, 4 };
static int rung[3];
static int far_bells[] = { 40, 50 };
struct change chimes[] = { { "quarter", 4, 0 }, { "hour", 9, 0 } };
static struct card card = { 2, "ab" };
static struct change *const end = peal + sizeof peal / sizeof peal[0], *place = &peal[2];
static const unsigned long sizes[] = { sizeof peal / sizeof peal[0], sizeof pause, sizeof rung, sizeof far_bells };
static int (*late)[] = &rung, (*late_three)[3] = &rung;
int (*all_after(void))[] { return &rung; }
int (*three_after(void))[3] { return &rung; }
int rung_after(void) { return sum(&rung, 3) * 100 + last_of(&rung); }
int is_rung_after(int (*all)[], int (*three)[3]) { return (all == &rung) + 2 * (&rung == three); }
int held(void) { return (*early)[0] + (*early_three)[1] + (*late)[2] + (*late_three)[0]; }
int bells(void) { return sizeof peal / sizeof peal[0] + card.bells; }
int whole(void)
{
	int beats = 0;
	for (struct change *c = start; c != end; c++)
		beats += c->beats * *rest;
	return beats + peal[1].beats + rung[2] + pause[2] + far_bells[1] + (int)sizeof rung;
}
long size(int n) { return n < 4 ? (long)sizes[n] : end - second; }
void move(int n) { place += n; place->beats += 1; peal[0].beats += (int)(sizeof pause / sizeof pause[0]); }
