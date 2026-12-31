/* Our own writing (c-random-1231): what a volatile object of the unit begins with is no access of it, neither the bytes its initializer leaves out nor those it copies.
 * nobj-mutant: byte:row:34
 */
typedef unsigned int u32;
struct lamp { u32 colour : 5, seconds : 11; short depth[6]; struct { char name[5]; long seen; } last; };
static volatile struct lamp harbour = { .colour = 3, .depth = { 7, [4] = -9 }, .last.name = "north" };
volatile struct lamp row[3] = { [1] = { 30, 2000 }, [2] = { .last = { "s", 1L << 40 } } };
volatile struct lamp *const all[2] = { &harbour, &row[2] };
/* one that keeps its value between two calls */
long blink (int i) { static volatile struct lamp own = { .seconds = 90, .last = { .seen = 5 } }; own.seconds += i; own.depth[i & 3]++; return own.seconds * 100 + own.depth[i & 3] * 10 + own.last.seen; }
long ask (int i, int j) { volatile struct lamp *l = i < 2 ? all[i] : &row[i - 2]; return l->colour + l->seconds * 3 + l->depth[j] * 100000l + l->last.name[j % 5] * 7 + l->last.seen; }
