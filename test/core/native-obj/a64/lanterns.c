/* Our own writing (weak-pie-1228): lighthouses that may not have been built, asked for under -fPIE: the address of a weak name comes from the linker's table,
 * not from a word in .rodata that the start of the program would have to write.
 * nobj-opts-arm64: -fPIE
 * nobj-regs: body
 * nobj-no-line-arm64: pushsection[[:space:]]+[.]rodata
 * nobj-mutant: weak-word
 */
#define MAYBE __attribute__((__weak__))
struct lamp { int reach; struct lamp *next; };
extern MAYBE struct lamp north; extern MAYBE __attribute__((__visibility__("hidden"))) struct lamp cellar; extern MAYBE int foghorn(int); extern MAYBE struct lamp south;
MAYBE struct lamp harbour = { 4, 0 };
int seen(void) { return (&north ? north.reach : 0) + 10 * (&south ? south.reach : 0) + 100 * (&cellar != 0); }
int warned(int night) { return foghorn ? foghorn(night) : -night; }
struct lamp *nearest(int from) { struct lamp *l = from & 1 ? &south : &north; return l ? l : &harbour; }
int *reach_of(int k) { return k ? &south.reach : &harbour.reach; }
static struct lamp *const row[] = { &north, &south, &harbour };
int lit(void) { int n = 0; for (unsigned i = 0; i < 3; i++) n = n * 2 + (row[i] != 0); return n; }
