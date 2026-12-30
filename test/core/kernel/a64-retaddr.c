/* The way back and the frame for aarch64 (doc/core/SPEC.md §15.36, §15.69): the address a function returns to, which c2r's wrapper takes from x30 before the
   body stands, wherever the arguments end: in a register, past x7, after a gap of an odd one, behind a structure that did not fit. The harness calls
   each by assembly of its own, which knows the address exactly. Arbace's own, EPL-1.0. */
/* c2r-text: "mov x0, x30", "b {body}" */
/* c2r-text: "stp x29, x30, [sp, -16]!" */
/* c2r-mutant: ra-reg */
/* c2r-mutant: fa-place */
/* c2r-mutant: ra-own */
/* c2r-mutant: ra-once */
/* c2r-mutant: return-addr */
typedef unsigned long word;
#define BACK() ((word)__builtin_return_address(0))
#define FRAME() ((const word *)__builtin_frame_address(0))
struct duo { long a, b; };
struct trio { int a, b, c; };
struct quad { long v[4]; };
struct blank { };
struct mark { word back, frame, above, stored; };
extern void stir(void);                    /* the harness's: spoils what a call may */

/* the first register that the arguments leave */
word at_x0(void) { return BACK(); }
word at_x1(int a) { stir(); return a == 1 ? BACK() : 0; }
word at_x7(int a, long b, char c, void *d, short e, unsigned f, word g) { return a + b + c + e + f + g == 27 && !d ? BACK() : 0; }
word past_duo(struct duo p, int a) { return p.a == 1 && p.b == 2 && a == 3 ? BACK() : 0; }
word past_trio(int k, struct trio p) { return k == 1 && p.a == 2 && p.b == 0 && p.c == 3 ? BACK() : 0; }
word past_gap(int a, __int128 b) { return a == 1 && b == ((__int128)4 << 64 | 3) ? BACK() : 0; }
word past_blank(struct blank n, int a) { return a == 1 ? BACK() : 0; }
word past_quad(struct quad q, int a) { stir(); return q.v[0] == 11 && q.v[3] == 14 && a == 2 ? BACK() : 0; }
/* a result in memory: its place is x8's, not an argument's */
struct quad through_x8(int a) { struct quad q = { { a, 2, 3, (long)BACK() } }; return q; }
/* and behind the last of them, on the stack */
word on_stack(int a, int b, int c, int d, int e, int f, int g, int h) { return a == 1 && h == 8 ? BACK() : 0; }
word on_stack1(int a, int b, int c, int d, int e, int f, int g, int h, signed char i) { stir(); return a == 1 && h == 8 && i == 9 ? BACK() : 0; }
word on_stack2(int a, int b, int c, int d, int e, int f, int g, int h, long i, int *j) { *j = 5; return a == 1 && h == 8 && i == 9 ? BACK() : 0; }
/* a pair with one register left goes there whole, and what comes after it too */
word pair_whole(int a, int b, int c, int d, int e, int f, int g, struct duo p, int z) { return g == 7 && p.a == 8 && p.b == 9 && z == 10 ? BACK() : 0; }
/* a wide one there stands at a multiple of 16 */
word wide_even(int a, int b, int c, int d, int e, int f, int g, int h, int i, __int128 w) { return h == 8 && i == 9 && w == ((__int128)12 << 64 | 11) ? BACK() : 0; }

/* whose it is: an inline function's is its caller's, through two; one of its own called apart, or by its address */
static inline word near(int k) { return BACK() + k; }
static inline __attribute__((always_inline)) word nearer(int k) { return near(k) - k; }
word by_two(int k) { stir(); return nearer(k); }
static __attribute__((noinline)) word apart(int k) { stir(); return BACK() + k; }
int not_mine(void) { word w = apart(0); stir(); return w != BACK(); }
typedef word way(int);
way *by_address(void) { return near; }
static word only_once(int k) { stir(); return BACK() - k; }
word calls_once(void) { word w = only_once(4); stir(); return w + 4; }

/* the frame: two words, the frame above and the way back */
struct mark marked(int a) { const word *f = FRAME(); struct mark m; stir(); m.back = BACK(); m.frame = (word)f; m.above = f[0]; m.stored = f[1]; if (a != 1) m.back = 0; return m; }
static inline void sign(struct mark *m, word back) { const word *f = FRAME(); m->back = back; m->frame = (word)f; m->above = f[0]; m->stored = f[1]; }
void sign_for(struct mark *m) { stir(); sign(m, BACK()); }
void sign_far(int a, int b, int c, int d, int e, int f, int g, struct mark *m, int i) { sign(m, i == 9 ? BACK() : 0); }
word taken_off(void) { return (word)__builtin_extract_return_addr(__builtin_return_address(0)); }
