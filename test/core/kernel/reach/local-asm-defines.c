/* dropped: made_here: */
extern int made_here;
static __attribute__((noinline)) void never(void) { __asm__(".pushsection .data\nmade_here:\t.long 4\n.popsection"); }
int f(void) { return made_here; }
