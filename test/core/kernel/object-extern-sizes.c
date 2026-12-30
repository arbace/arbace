/* An array another unit defines, declared here with its length in one place and without it in another (doc/core/SPEC.md §15.57): it is one object, and Rust's one static
   has one type, so it is of no length wherever it is named, and indexed through its address. By the last declaration's length alone an index is out of bounds, a
   constant one refused by rustc, another a panic. Arbace's own, EPL-1.0. */
/* c2r-text: static mut shelf: [jar; 0] */
/* c2r-text: static mut bins: [i32; 5] */
/* c2r-mutant: extern-sizes */
struct jar { int full, grams; };
int near(int i) { extern struct jar shelf[4]; return shelf[2].grams + shelf[i].full * 10; }
int far(int i) { extern struct jar shelf[]; return shelf[1].grams + shelf[i].grams * 10; }
void fill(int i, int g) { extern struct jar shelf[4]; struct jar j = { 1, g }; shelf[i] = j; shelf[0].grams += sizeof shelf / sizeof shelf[0]; }
/* at file scope, the length known from the second declaration on */
extern unsigned char tag[];
int early(int i) { return tag[i]; }
extern unsigned char tag[6];
int late(int i) { return tag[i] * 2 + tag[5] + (int)sizeof tag; }
const unsigned char *last(void) { return &tag[5]; }
int early2(int i) { extern unsigned char tag[]; return tag[i + 1]; }
/* declared alike in both: its length kept */
int one(int i) { extern int bins[5]; return bins[i]; }
int two(int i) { extern int bins[5]; return bins[4] - bins[i]; }
