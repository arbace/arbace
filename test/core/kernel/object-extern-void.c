/* kflags-1226 (doc/core/SPEC.md §15.57): an extern object declared of type void, a place another unit or the linker names: its address alone is taken,
   in a function, in an initializer, compared and subtracted. Refused before (type :void), the function lost. Arbace's own, EPL-1.0. */
/* c2r-mutant: opaque-void */
/* three marks on a river's bank, from the weir down to the mill, and a raft */
extern const void weir, ford, mill;
extern void raft;
static const void *const marks[3] = { &weir, &ford, &mill };
extern int cried(const void *mark);
/* how many marks a boat has reached, the mill only once it is past it */
int passed(const void *boat) { return (boat >= &weir) + (boat >= &ford) + (boat > &mill); }
/* the ford's way to the mill, or the weir's to the ford; below 0 upstream */
long from_ford(int down) { return (const char *) (down ? &mill : &weir) - (const char *) &ford; }
int cry(int loud) { return loud * cried(&mill) - cried(&ford); }
const void *mark(unsigned int which) { return marks[which % 3]; }
void *raft_at(unsigned long n) { return &raft + n; }
