/* K3 (doc/core/SPEC.md §15.50): structures of no bytes, with a member and with none, to and from functions of ms_abi. gcc gives a
   parameter's address in its register, so the arguments behind it stand one register on, and nothing for a result; rustc's
   win64 does the same: printed. The mutant's own convention passes nothing for one. Judged by core-kernel
   c2r-objects-judge. Arbace's own, EPL-1.0. */
/* c2r-text: extern "win64" */
/* c2r-mutant: abi-c */
#define MS __attribute__((ms_abi))
struct none { int a[0]; };
struct bare { };
extern struct none told(int, int) MS;
extern int first(struct none, int, int) MS;
extern int between(int, struct bare, int) MS;
extern struct bare gone(int, int) MS;
int ask(int a) { told(a, 4); return a + 1; }
int leave(int a) { gone(a, 6); return a + 2; }
int pass(int a) { struct none n; struct bare b; return first(n, a, 4) * 100 + between(a, b, 5); }
/* the unit's own, called from C */
static int kept;
MS int taken(int a, struct none n, int b, struct bare e, int c) { return a * 100 + b * 10 + c; }
MS struct none given(int a, int b) { struct none n; kept = a * 10 + b; return n; }
int last(void) { return kept; }
