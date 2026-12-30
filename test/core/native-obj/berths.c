/* Our own writing (fn-align-1228): -fmin-function-alignment=64: every function at a multiple of 64, a static one, one in a section of its own and one whose
 * attribute asks less too; one that asks more keeps its own.
 * nobj-ours: -fmin-function-alignment=64
 * nobj-fn-align: 64
 * nobj-mutant: fn-align
 */
extern int tide; int depth(int);
static __attribute__((__noinline__)) int moor(int at) { return depth(at) + tide; }
int berth(int at) { return at < 0 ? -1 : moor(at) * 2; }
__attribute__((__aligned__(8))) int buoy(int at) { return at ^ tide; }
__attribute__((__section__(".text.quay"))) int quayside(int at) { return at * 3 - 1; }
__attribute__((__section__(".text.quay"))) int harbourmaster(int at) { return quayside(at) + berth(at); }
__attribute__((__aligned__(256))) int dock(int at) { return depth(at) - buoy(at); }
int slipway(void) { return tide++; }
