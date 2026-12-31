/* __builtin_constant_p of an address asked for null where -fno-delete-null-pointer-checks says that an object may lie at address 0: gcc's front end is sure of one only that has its initializer already
   (doc/core/SPEC.md §15.3; `!&staked` isn't asked here: gcc says 1 the first time and 0 from then on); and of a choice by two addresses compared, whose arm is what counts;
   and of a part of an object seen through another type. A gardener's list of plots: which are dug, which only staked out, and how long the labels are that hang on the
   answer. Judged against gcc's object with object-const-p-null.main.c. Arbace's own, EPL-1.0. */
/* c2r-flags: -fno-delete-null-pointer-checks */
/* c2r-mutant: const-p-null */
/* c2r-mutant: const-p-arm */
/* c2r-mutant: const-p-number */
/* c2r-mutant: const-p-narrow */
/* c2r-mutant: const-p-seen */
#define SURE(x) __builtin_constant_p (x)
struct plot { int beans, peas; };
static int staked, beds[3]; int open_ground;            /* staked out: not told yet what they hold */
static struct plot border;
static int dug = 1, rows[3] = { 4, 5, 6 };              /* dug */
static struct plot herbs = { 2, 3 };
static int water(int n) { return n + 1; }
int neighbour(int);

int staked_out[] = { SURE (&staked == 0), SURE (&staked != 0), SURE (!&border.beans), SURE (&border.peas == 0), SURE (beds == 0), SURE (&open_ground == 0), SURE ((&staked == 0) == 0), SURE (beds == (int *) neighbour) };
int well_dug[] = { SURE (&dug == 0), SURE (&dug != 0), SURE (&dug && 1), SURE (!&dug), SURE ((_Bool) &dug), SURE (&herbs.peas == 0), SURE (rows == 0), SURE (!rows), SURE (water != 0), SURE (!water), SURE (&staked == &staked) };
int choice[] = { SURE ((&dug == &dug) ? dug : 3), SURE ((&dug == &dug) ? 2 : dug), SURE (!((&dug == &dug) ? dug : 3)), SURE (((&dug != &dug) ? 3 : dug) == 1), SURE (&dug == &dug ? 2 : 3), SURE (&rows[1] == &rows[2] ? 3 : dug) };
int numbers[] = { SURE (!(int *) ((long) &dug + 4)), SURE ((int *) 8 < &rows[1]), SURE (&rows[1] > (int *) 8), SURE (&((struct plot *) 0)->peas == &dug), SURE (&((struct plot *) 0)->peas >= rows), SURE ((int *) 0 == &dug), SURE ((char) ((long) &dug & 3)), SURE ((long) &dug & 3) };
/* rows and one plant's bed looked at as plots */
int seen_as[] = { SURE (&((struct plot *) rows)->peas == &dug), SURE (&((struct plot *) rows)->beans == &dug), SURE (&((struct plot *) &herbs)->peas == &dug), SURE (&((struct plot *) rows)->peas == 0), SURE (&((struct plot *) ((long) &herbs + 0))->peas == 0), SURE (&((struct plot *) ((long) &herbs + 0))->beans == 0), SURE (&((struct plot *) (long) &herbs)->peas == 0) };
/* what is read as an enumerator, a length and a width */
enum { STAKES = SURE (&staked == 0) ? 70 : 7, SPADES = SURE (!&dug) ? 80 : 8, PICK = SURE ((&dug == &dug) ? dug : 3) ? 60 : 6 };
char label[SURE (&staked != 0) ? 11 : 3], tag[SURE ((_Bool) &dug) ? 11 : 3];
struct slip { int day : 8, plot : SURE (&open_ground == 0) ? 25 : 24; };
int sizes[] = { STAKES, SPADES, PICK, sizeof label, sizeof tag, sizeof (struct slip) };

int asked(int n)
{
	static int *const marker = &staked;
	static const int a[] = { SURE (&staked == 0), SURE (&staked != 0), SURE (!&dug), SURE (!marker), SURE (marker == (int *) 4), SURE ((&dug == &dug) ? dug : 3), SURE (!(int *) ((long) &dug + 4)), SURE ((int *) 8 < &rows[1]) };
	return n < (int) (sizeof a / sizeof a[0]) ? a[n] : marker ? -1 : -2;
}
int chosen(void)
{
	return __builtin_choose_expr (SURE (&staked == 0), 1, 2) * 1000 + __builtin_choose_expr (SURE (!&dug), 1, 2) * 100 + __builtin_choose_expr (SURE ((&dug == &dug) ? dug : 3), 1, 2) * 10 + __builtin_choose_expr (SURE (&border.beans == 0), 1, 2);
}
int harvest(int n)
{
	staked = water(n); beds[n & 1] = staked + open_ground; border.beans = n; border.peas = beds[n & 1] + herbs.beans; open_ground += n; dug += rows[n & 1];
	return staked + beds[1] + border.beans * border.peas + open_ground + dug + herbs.peas;
}
