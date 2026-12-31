/* __builtin_constant_p of two addresses compared, and of a table's row compared, where gcc's front end must answer (doc/core/SPEC.md §15.3). Two objects are told apart there when both are already defined with
   an initializer, a function and an object always, two functions never; a row of a const table is a constant under a comparison within an initializer, a function's static one too. Lost property: umbrellas
   and hats on their shelves, who tells which from which, and how large the labels are that hang on the answer. Judged against gcc's object with object-const-p-apart.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: const-p-apart */
/* c2r-mutant: const-p-number */
/* c2r-mutant: const-p-static */
#define TOLD(x) __builtin_constant_p (x)
struct shelf { int hats, gloves; };
static int umbrella, stick;                            /* not told yet what they hold */
static int black_hat = 1, grey_hat = 2;                /* told */
static struct shelf left, right, upper = { 1, 2 }, lower = { 3, 4 };
int rack[3], stand[3];
static int boxes[2] = { 5, 6 }, crates[2] = { 7, 8 };
static int fetch(int n) { return n + 1; }
static int fold(int n) { return n - 1; }
static const int tags[3] = { 1, 2, 3 };
static const struct shelf label = { 4, 2 };

/* initializers */
int open_pairs[] = { TOLD (&umbrella == &stick), TOLD (&umbrella != &stick), TOLD (rack == stand), TOLD (&left.hats == &right.hats), TOLD (&rack[1] == &stand[1]), TOLD (&fetch == &fold), TOLD (!(&umbrella == &stick)), TOLD ((&umbrella == &stick) && 1),
	TOLD ((&umbrella == &stick) + 1), TOLD (&black_hat == &umbrella) };
int told_pairs[] = { TOLD (&black_hat == &grey_hat), TOLD (&upper.gloves == &lower.gloves), TOLD (boxes == crates), TOLD (&boxes[1] == crates), TOLD (&umbrella == &umbrella), TOLD (&left.hats == &left.gloves), TOLD (rack == &rack[2]),
	TOLD ((void *) fetch == (void *) &umbrella), TOLD ("hat" == (char *) &umbrella), TOLD ((&umbrella == &stick) == 0), TOLD (!((&umbrella == &stick) == 0)), TOLD (&umbrella == 0), TOLD (!&umbrella) };
int moved[] = { TOLD (&black_hat + 1 == &grey_hat), TOLD (boxes + 1 == crates), TOLD ((&boxes[1] + 1 == crates) == 0), TOLD (&umbrella == (int *) 8), TOLD ((&umbrella == (int *) 8) == 0), TOLD (&umbrella > (int *) 8) };
int own = TOLD (&own == 0) + TOLD (&own == &black_hat) * 2, after = TOLD (&own == 0) + TOLD (&own == &black_hat) * 2; /* an object in its own initializer, and after it */
int rows[] = { TOLD (tags[1] == 2), TOLD (label.gloves == 2), TOLD (!tags[1]), TOLD (tags[1]), TOLD (tags[1] + 1) };
/* an enumerator, a length, a member's width, a member's length: a structure's layout hangs on them */
enum { PAIR = TOLD (&umbrella == &stick) ? 70 : 7, HATS = TOLD (&black_hat != &grey_hat) ? 80 : 8, HOOKS = TOLD ((&umbrella == &stick) == 0) ? 90 : 9, ROW = TOLD (tags[1] == 2) ? 60 : 6 };
char ticket[TOLD (rack == stand) ? 11 : 3], stub[TOLD (boxes == crates) ? 11 : 3];
struct slip { int day : 8, shelf : TOLD (&left == &right) ? 25 : 24; };
struct card { char owner[TOLD (&fetch == &fold) ? 9 : 5], thing[TOLD (&upper == &lower) ? 9 : 5]; short number; };
int sizes[] = { PAIR, HATS, HOOKS, ROW, sizeof ticket, sizeof stub, sizeof (struct slip), sizeof (struct card), __builtin_offsetof (struct card, number) };

/* a function's static initializer, and an arm chosen in it */
int asked(int n)
{
	static int cloak = 1;
	static const int a[] = { TOLD (&umbrella == &stick), TOLD (&black_hat == &grey_hat), TOLD ((&umbrella == &stick) == 0), TOLD (tags[1] == 2), TOLD (label.gloves == 2), TOLD (!label.hats), TOLD (tags[1]), TOLD (&cloak == 0), TOLD (&cloak == &black_hat), TOLD (!(tags[2] == 3)) };
	return n < (int) (sizeof a / sizeof a[0]) ? a[n] : -1;
}
int chosen(void)
{
	return __builtin_choose_expr (TOLD (&umbrella == &stick), 1, 2) * 1000 + __builtin_choose_expr (TOLD (&black_hat == &grey_hat), 1, 2) * 100 + __builtin_choose_expr (TOLD (&umbrella == (int *) 8), 1, 2) * 10
	       + __builtin_choose_expr (TOLD (tags[1] == 2), 1, 2);
}
int found(int n)
{
	umbrella = fetch(n); stick = fold(umbrella); black_hat += umbrella; grey_hat += stick; left.hats = n; right.hats = left.hats + upper.hats + lower.gloves;
	return umbrella + stick + black_hat + grey_hat + right.hats + boxes[n & 1] + crates[n & 1] + tags[n & 1] + label.hats;
}
