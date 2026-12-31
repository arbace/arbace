/* An array's length that asks __builtin_constant_p of something C's front end has no answer for (doc/core/SPEC.md §15.55): gcc 15.2 has a variable length there and answers when it knows, and c2r had a number, the answer 0's, long before. A gardener's beds. `sown` is handed whether a gardener knows the seeds: its bed was one long and its own arm sowed
   the seventh, where gcc's bed has seven. `row` asks of its own number, `trench` steps over a bed by a pointer, `frame` has it as a member, `digger` calls a `warning` in a length, `plot` in `sizeof` alone, `lent` as a parameter, `named` by a name of the type; `fits` has it in an assertion's condition, whose call gcc drops where it is handed a number; `glance` in a condition whose arm is empty, where gcc digs with 1; `sorted` chooses by such a type, which fits seven for gcc and didn't for c2r, and `weeded` does so in an arm that c2r's 0 leaves out, though gcc calls `late` there: each is refused by name. Printed are the lengths that have their answer at once, `stakes` of an
   enumerator, `posts` of a constant and `choice`, whose question the front end has to answer; `tool`, an index and no length; and `fence` and `patch`, whose calls of `sown` and `fits` stay. The mutants fold each length with the 0, or don't look at what a type chooses, or not in an arm that is left out. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -w */
/* c2r-refuses: sown an array's length that hangs on __builtin_constant_p where C's front end has no answer */
/* c2r-refuses: row an array's length that hangs on __builtin_constant_p where C's front end has no answer */
/* c2r-refuses: trench an array's length that hangs on __builtin_constant_p where C's front end has no answer */
/* c2r-refuses: frame an array's length that hangs on __builtin_constant_p where C's front end has no answer */
/* c2r-refuses: digger an array's length that hangs on __builtin_constant_p where C's front end has no answer */
/* c2r-refuses: plot an array's length that hangs on __builtin_constant_p where C's front end has no answer */
/* c2r-refuses: lent an array's length that hangs on __builtin_constant_p where C's front end has no answer */
/* c2r-refuses: named an array's length that hangs on __builtin_constant_p where C's front end has no answer */
/* c2r-refuses: fits an array's length that hangs on __builtin_constant_p where C's front end has no answer */
/* c2r-refuses: glance an array's length that hangs on __builtin_constant_p where C's front end has no answer */
/* c2r-refuses: sorted an array's length that hangs on __builtin_constant_p where C's front end has no answer */
/* c2r-refuses: weeded an array's length that hangs on __builtin_constant_p where C's front end has no answer */
/* c2r-printed: choice fence patch posts stakes tool */
/* c2r-mutant: length-asked */
/* c2r-mutant: length-chosen */
/* c2r-mutant: length-late */
#define KNOWN(x) __builtin_constant_p(x)
enum tools { SPADE = 3 };
static const int paces = 5;
int dig(void *, long);
int late(long) __attribute__((__warning__("the seeds are known")));
static inline __attribute__((__always_inline__)) int sown(long seeds)
{
	int bed[KNOWN(seeds) ? 7 : 1];
	bed[0] = 1;
	if (KNOWN(seeds)) bed[6] = 2;
	return dig(bed, sizeof bed);
}
int fence(void) { return sown(3); }
int row(long seeds) { if (seeds != 3) return 0; char bed[KNOWN(seeds) + 2]; bed[1] = 1; return dig(bed, sizeof bed); }
int trench(long seeds) { if (seeds != 3) return 0; char (*bed)[KNOWN(seeds) ? 4 : 2] = 0; return dig(0, (long)(bed + 1)); }
int frame(long seeds) { if (seeds != 3) return 0; struct box { int lid; char bed[KNOWN(seeds) ? 9 : 3]; } box; box.lid = 1; return dig(&box, sizeof box); }
int digger(long seeds) { if (seeds != 3) return 0; int bed[2][KNOWN(seeds) ? late(seeds) : 1]; bed[0][0] = 1; return dig(bed, 1); }
int plot(long seeds) { return dig(0, sizeof(char[KNOWN(seeds) ? 6 : 5])); }
int lent(long seeds, int bed[KNOWN(seeds) ? 6 : 5]) { return dig(bed, seeds); }
int named(long seeds) { typedef char bed[KNOWN(seeds) ? 6 : 5]; bed one; one[0] = 1; return dig(one, sizeof(bed)); }
void cramped(void) __attribute__((__error__("one seed's room")));
static inline __attribute__((__always_inline__)) int fits(long seeds) { if (sizeof(char[KNOWN(seeds) ? 7 : 1]) == 1) cramped(); return dig(0, seeds); }
int patch(void) { return fits(3); }
int glance(long seeds) { if (seeds != 3) return 0; if (sizeof(char[KNOWN(seeds) ? 7 : 1]) == 7 ? dig(0, 1) : dig(0, 2)) { } return 1; }
int sorted(long seeds) { return dig(0, _Generic((char (*)[KNOWN(seeds) ? 7 : 1])0, char (*)[7]: 1, default: 2)); }
int weeded(long seeds) { if (seeds != 3) return 0; if (KNOWN(seeds)) _Generic((char (*)[KNOWN(seeds) ? 7 : 1])0, char (*)[7]: late(seeds), default: dig(0, 3)); return 1; }
int stakes(void) { char bed[KNOWN(SPADE + 1) ? 6 : 5]; bed[0] = 1; return dig(bed, sizeof bed); }
int posts(void) { char bed[KNOWN(paces) ? 6 : 5]; bed[0] = 1; return dig(bed, sizeof bed); }
int choice(long seeds) { char bed[__builtin_choose_expr(KNOWN(seeds), 6, 5)]; bed[0] = 1; return dig(bed, sizeof bed); }
int tool(long seeds) { static const int tools[3] = { 4, 5, 6 }; return dig(0, tools[KNOWN(seeds) ? 2 : 1]); }
