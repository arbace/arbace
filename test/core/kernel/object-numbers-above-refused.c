/* Beside object-numbers-refused.c: a condition over the call that says the assertion's own answer, or leaves its number a range that does (doc/core/SPEC.md §15.55): the two operands compared,
   by a flag, of loads, of a number made twice, through a third number or a constant between, the other way round after a return; and a store that a function of the unit makes just
   before. __builtin_constant_p is 1 there for gcc 15.2, which keeps each call (-O1, -O2, -Os), whatever the numbers are. Two posts and a rope between them. Arbace's own, EPL-1.0. */
/* c2r-flags: -fno-strict-overflow */
/* c2r-refused: swapped: an assertion c2r cannot decide */
/* c2r-refused: flagged: an assertion c2r cannot decide */
/* c2r-refused: loaded: an assertion c2r cannot decide */
/* c2r-refused: planed: an assertion c2r cannot decide */
/* c2r-refused: stepped: an assertion c2r cannot decide */
/* c2r-refused: by_wall: an assertion c2r cannot decide */
/* c2r-refused: after_all: an assertion c2r cannot decide */
/* c2r-refused: gone_home: an assertion c2r cannot decide */
/* c2r-refused: within: an assertion c2r cannot decide */
/* c2r-refused: under_ground: an assertion c2r cannot decide */
/* c2r-refused: driven: an assertion c2r cannot decide */
/* c2r-printed: drive_in */
/* c2r-gcc-refuses: call to 'past' declared with attribute error: past the end */
/* c2r-mutant: sites-drop */
typedef unsigned long size;
void past(void) __attribute__((__error__("past the end"), __noreturn__));
int ask(int);
/* the rope's length: the near post must not be known to stand beyond the far one */
#define ROPE(near, far) ({ const long n_ = (near), f_ = (far); if (__builtin_constant_p(f_ < n_) ? f_ < n_ : 0) past(); f_ - n_ + 1; })
long swapped(long far, long near) { return far < near ? ROPE(near, far) : 0; }
long flagged(long far, long near) { const _Bool wrong = near > far; const int wet = ask(2); if (!wrong) return 0; return wet ? ROPE(near, far) : -1; }
struct posts { const long *near; long far; };
long loaded(const struct posts *p) { if (p->far >= *p->near) return 0; return ROPE(*p->near, p->far); }
long planed(long far, long near) { if ((near | 7) <= far) return 0; return ROPE(near | 7, far) * 2; }
long stepped(long far, long near, long tree) { if (tree > far) if (near > tree) return ROPE(near, far); return 0; }
long by_wall(long far, long near) { if (far <= 29 && near >= 31) return ROPE(near, far); return 0; }
long after_all(long far, long near) { if (near > far) return ROPE(near, far); if (near == far) return 1; return ROPE(far, near); }
long gone_home(long far) { if (far > 11) return 0; ask(far); return ROPE(12, far); }
long within(long far) { long sum = 0; while (far <= 11) { sum += ROPE(12, far); far += ask(1); } return sum; }
long under_ground(long depth) { if (depth >= 0 || depth < -40) return 0; return ROPE(1 - depth, depth); }
static void drive_in(long *post, int deep) { post[deep] = 5; }
long driven(long *post) { drive_in(post, 1); return ROPE(12, post[1]); }
