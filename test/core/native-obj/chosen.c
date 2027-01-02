/* Our own writing (knative-1226): initializers that choose, compare and measure.
 * nobj-no-undef: absent_one
 * nobj-mutant: init-both
 * nobj-mutant: init-null
 * nobj-mutant: init-truth
 */
#define LATHE 1
#define FORGE 0
typedef int (*step_t)(int);
extern int absent_one(int);
static int up(int x) { return x + 1; }
static int through(int x) { return absent_one(x); } /* only a branch not taken names it */
static int row[6] = { 1, 2, 3, 4, 5, 6 };
/* a workshop's bench: how far it reaches, who turns, beats and files there, by what stands in the shop */
struct bench { long reach; step_t files; unsigned char deep; step_t turns, beats; int teeth; };
struct bench bench = {
	.teeth = sizeof(short) < sizeof(long) ? 24 : 12, .reach = &row[4] - &row[2], .deep = &row[1] < &row[5],
	.beats = FORGE ? through : (step_t) 0, .turns = LATHE ? up : through, .files = LATHE && FORGE ? through : up,
};
const long bytes = (char *) &row[3] - (char *) row;
const int order[] = { &row[1] == row + 1, &row[1] != &row[2], !FORGE, (unsigned) -1 > 1, -1 < 1, (void *) 8 > (void *) 0, (unsigned long) -1 >= 5 };
/* a function that stands in this unit has an address, never the null pointer's: which arm is taken is known, and the other one's function isn't named */
const step_t checked[] = { up == (step_t) 0 ? through : up, (step_t) 0 != up ? up : (step_t) 0 }; const int there[] = { up == (step_t) 0, &row[0] != (int *) 0 };
/* an address as the condition itself, bare or in the middle of an array: it is its own answer; the null pointer gives way */
int *const hung[] = { &row[2] ?: 0, row ?: &row[5], (int *) 0 ?: &row[3] }; const step_t handed = up ?: through; const char *const sign = "open" ?: "shut", *const plate = &"no. 7"[4] ? "bench" : 0; const int spare = 0 ?: 9, vice = 5 ?: 6;
int run(int i) { static const step_t own = FORGE ? through : up; return i ? own(i) + row[i] : bench.turns(i); }
