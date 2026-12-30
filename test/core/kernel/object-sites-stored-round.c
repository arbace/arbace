/* A structure's member that gets what a function gives for the member itself, where what this gives hangs on the size behind its argument (doc/core/SPEC.md §15.83): the sizes that the function's own stores put there ask themselves, through a reading of the called function's each time, and
   nobody can say them. gcc 15.2 sees the shelf that `grown` had first, so it is grown and the call is made, at -O1, -O2 and -Os: that the second store adds nothing to the first's 16 would be a lost check. Without the bound on questions under way the unit does not end. Arbace's own, EPL-1.0. */
/* c2r-refused: grown: an assertion c2r cannot decide: its condition depends on __builtin_constant_p's answer */
/* c2r-printed: grow over */
/* c2r-gcc-refuses: call to 'past' declared with attribute error */
#define KNOWN(x) __builtin_constant_p(x)
#define ROOM(p) __builtin_object_size(p, 0)
void past(void) __attribute__((__error__("more than the shelf holds")));
extern char small[16], large[48];
extern struct shelf { char *jars, *lids; } ours;
static inline __attribute__((__always_inline__)) char *grow(char *p) { if (ROOM(p) == 16) return large; return small; }
#define FULL(p) (KNOWN(ROOM(p) == 48) && ROOM(p) == 48)
int grown(int n) { ours.jars = small; ours.jars = grow(ours.jars); if (FULL(ours.jars)) past(); return n; }
int over(int n) { ours.jars = small; ours.jars = grow(ours.jars); if (KNOWN(ROOM(ours.jars) == 48) && ROOM(ours.jars) == 90) past(); return n; }
