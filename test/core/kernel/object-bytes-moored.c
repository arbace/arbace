/* A pointer of the file's own that is given a block and asked for its bytes right after: the store stands for it as for a local's, for gcc 15.2 has the block's size there until something else may write it (doc/core/SPEC.md §15.83). So it has where the
   block comes out of a statement expression by a local's last value. A harbour whose boats are found by one pointer, written from that idea alone; judged with object-bytes-moored.main.c, against gcc 15.2's object. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-gcc-object */
/* c2r-rows: run launch launch_by_hand launch_tested */
/* c2r-lost: launch_and_wait launch_by_crane */
/* c2r-mutant: run-given-named */
/* c2r-mutant: os-kept-last */
#define TONS(p) (long)__builtin_dynamic_object_size(p, 0)
typedef unsigned long size;
struct boat { int mast; char hold[12]; };
void *slip(size n) __attribute__((__alloc_size__(1)));
int horn(void);
static struct boat *pier;
long launch(int n) { pier = slip(n * sizeof *pier); return TONS(pier); }
long launch_tested(int n) { pier = slip(n * sizeof *pier); if (!pier) return -5; return TONS(pier->hold); }
long launch_by_hand(int n) { pier = ({ void *b = slip(n * sizeof *pier); b; }); return pier ? TONS(pier) : -5; }
/* another may have moored there since */
long launch_and_wait(int n) { pier = slip(n * sizeof *pier); horn(); return TONS(pier); }
/* c2r says of both that it lost a size, of the second one by what the statement expression gave */
static struct boat *jetty;
long launch_by_crane(int n) { jetty = ({ void *b = slip(n * sizeof *pier); b; }); horn(); return TONS(jetty); }
struct boat *at_pier(void) { return pier; }
