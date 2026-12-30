/* a64-handed.c's second control, without gcc's object (doc/core/SPEC.md §15.55): one function that gcc inlines, called with a size that is enough and with one that is not, each past a condition that hangs on a question of its own. gcc 15.2 makes the second's call at -O1, -O2 and -Os and refuses the unit:
   that the first's is false says nothing of it, and it is refused by name. Arbace's own, EPL-1.0. */
/* c2r-refused: stow_few: an assertion that fails where gcc inlines weigh: the call of spills (GNU's attribute error) kept */
/* c2r-refused: weigh: an assertion c2r cannot decide: its condition depends on __builtin_constant_p's answer */
/* c2r-printed: stow_enough */
/* c2r-gcc-refuses: call to 'spills' declared with attribute error */
/* c2r-mutant: sites-drop */
#define KNOWN(x) __builtin_constant_p(x)
void spills(void) __attribute__((__error__("more than the barn holds")));
struct barn { unsigned doors; int hands; };
int look(struct barn *);
static long enough[4], few[1];
#define BOLTED(b) (KNOWN((b)->doors) ? ((b)->doors & 1) : look(b))
static inline __attribute__((__always_inline__)) void weigh(long sacks, long room) { if (KNOWN(sacks - room) && sacks > room) spills(); }
int stow_enough(struct barn *b) { if (BOLTED(b)) return -1; weigh(24, __builtin_object_size(enough, 0)); enough[2] = b->hands; return b->hands; }
int stow_few(struct barn *b) { if (BOLTED(b)) return -2; weigh(24, __builtin_object_size(few, 0)); few[0] = b->hands; return b->hands; }
