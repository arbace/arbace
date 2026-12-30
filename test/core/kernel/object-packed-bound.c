/* kread-1226 (doc/core/SPEC.md §15.20 rule 16): a packed structure's member assigned a value with effects, or an argument held for
   a later call: c2r binds the member's address first. A `*mut T` promises T's alignment, so rustc stored and read the 32 bytes with
   movaps at addresses 1 past a multiple of 16 (a fault of the program; without SSE, undefined all the same): the bound place is a
   c2r_rt::Unaligned<T>. The records stand one after another, so the pointer moves and rustc cannot put the member's path back. */
/* c2r-mutant: una-bind */
typedef unsigned __int128 u128;
struct two { u128 a, b; };
struct __attribute__((packed)) rec { unsigned char tag; struct two w; unsigned v; };
int turns;
static int turn(void) { return ++turns; }
static struct two pair(int k) { turns++; return (struct two){ k, k + 1 }; }
struct rec *clear(struct rec *p, int n) { for (; n > 0; n--, p++) p->w = ({ struct two z = { 0, 0 }; turns++; z; }); return p; }
struct rec *fill(struct rec *p, int n) { for (; n > 0; n--, p++) { p->w = pair(n); p->v = turn(); } return p; }
__attribute__((noinline)) int take(int k, struct two t, int m) { return k * 100 + (int)t.a * 10 + (int)t.b + m; }
int pass(struct rec *p, int n) { int r = 0; for (; n > 0; n--, p++) r += take(turn(), p->w, turn()); return r; }
