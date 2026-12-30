/* Our own writing (knative-1226): where a definition's attributes put it, and what a name of another unit's is said to be.
 * nobj-section: .text.unlikely AX
 * nobj-section: .text.hot AX
 * nobj-section: .noinit WA
 * nobj-section: .persistent WA
 * nobj-hidden: near_var
 * nobj-hidden: near_fn
 * nobj-mutant: sections-plain
 * nobj-mutant: hidden-none
 */
extern __attribute__((visibility("hidden"))) int near_var, never_named;
extern __attribute__((visibility("hidden"))) int near_fn(int);
extern int plain_var;
__attribute__((noinit)) int left_over;
/* objects of no size */
struct none { }; struct none nothing, filled = { }; struct { int n; struct none in; } around = { 3 };
const struct none *no_one(int i) { return i ? &nothing : &around.in; }
__attribute__((persistent)) int kept = 41;
__attribute__((cold)) int seldom(int a) { return a * 3 + near_var; }
__attribute__((hot)) int often(int a) { return near_fn(a) - plain_var; }
static __attribute__((cold, noinline)) int inner(int a) { return a ^ 0x55; }
int both(int a) { left_over = a; if (a < 0) return inner(a); return often(a) + seldom(kept++); }
