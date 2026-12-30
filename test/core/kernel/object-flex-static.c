/* A static object whose structure ends in an array of no size, given its elements by the initializer (GNU's; doc/core/SPEC.md §15.82): the object is as long as its
   elements say, its type is not. Judged against gcc's object of this file, linked with object-flex-static.main.c. Arbace's own, EPL-1.0. */
/* c2r-text: pub static menu: c2r_rt::Image<c2r_ptrs_course, course> */
/* c2r-mutant: static-flex */
/* c2r-mutant: image-zero */
typedef unsigned long word;
struct price { short euro, cent; };
struct course { char name[7]; const struct course *after; unsigned char n; struct { char dish[5]; const struct price *price; int (*spice)(int); } dishes[]; };
static int mild(int v) { return v + 1; }
extern int hot(int);
static struct price low = { 2, 50 };
static const struct price high = { 19, 99 };

const struct course menu = { .name = "sweet", .n = 2, .dishes = { { "cake", &low, mild }, { .dish = "ice", .price = &high } } };
/* one length after another in a section of their own, which something may walk */
#define SHELF __attribute__((__section__(".shelf")))
static const struct course soup SHELF = { "soup", &menu, 1, { { "leek", &high, hot } } };
static const struct course bare SHELF = { "bare", &soup };
static const struct course *const board[] SHELF = { &soup, &bare };
/* bytes that begin before the type ends, a string, an address held as a number, a hole and a run; written to */
struct tail { word key; short n; unsigned char bytes[]; };
static struct tail tail = { 1, 3, { 7, 8, 9 } }, stub = { .n = 4 };
struct sign { unsigned len; char text[]; } sign = { 5, "open" };
static const struct sign shut = { .text = "no\0way", .len = 6 };
struct chain { int n; word at[]; } chain = { 12, { [1] = (word)&low, [3 ... 10] = 4, [11] = (word)&chain } };

int dish(int i, int v) { const struct course *c = board[i]; int s = 0; for (int k = 0; k < c->n; k++) s += c->dishes[k].price->euro * 100 + c->dishes[k].dish[0] + (c->dishes[k].spice ? c->dishes[k].spice(v) : 0); return s; }
const struct course *next(int i) { return board[i]->after; }
int total(void) { int s = 0; for (int k = 0; k < menu.n; k++) s += menu.dishes[k].price->cent; return s; }
int push(int v) { tail.bytes[tail.n - 1] += v; tail.key++; stub.n--; return tail.bytes[0] * 100 + tail.bytes[2] + (int)tail.key + stub.n; }
int letter(int i) { return sign.text[i] * 1000 + shut.text[i]; }
int links(void) { int s = 0; for (int i = 0; i < chain.n; i++) s = s * 2 + (chain.at[i] == 4 || chain.at[i] == (word)&chain || chain.at[i] == (word)&low); return s; }
int sizes(void) { return sizeof menu * 10000 + sizeof tail * 100 + sizeof sign; }
