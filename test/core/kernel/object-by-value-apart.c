/* kernel-survey-2-1226 (doc/core/SPEC.md §15.60, 5): a structure by value that gcc passes in registers and rustc on the stack, or in another number of
   registers. A C caller and a Rust callee would read different places, so each road to another unit is refused by name. Arbace's own, EPL-1.0. */
/* c2r-refused: the function given, a struct by value that gcc passes in registers of int, rustc on the stack */
/* c2r-refused: the function pair, a struct by value that gcc passes in registers of int, rustc on the stack */
/* c2r-refused: the function wide, a struct by value that gcc passes in registers of int and none, rustc in registers of int and int */
/* c2r-refused: the function made, a struct by value that gcc passes in registers of int, rustc on the stack */
/* c2r-refused: a call of taker, a struct by value */
/* c2r-refused: a call through a pointer, a struct by value */
/* c2r-refused: the address of the function own, a struct by value */
/* c2r-printed: own direct */
/* c2r-mutant: by-value */
struct bits { unsigned int low : 5, high : 7; };
struct __attribute__((packed)) entry { unsigned char tag; struct bits in; };
struct __attribute__((packed)) three { unsigned short a; unsigned char b; };
struct threes { struct three t[2]; };
struct padded { unsigned int a : 3; } __attribute__((aligned(16)));
int given(struct entry e, int n) { return e.tag + e.in.high * n; }
int pair(struct threes p, int n) { return p.t[1].a * n; }
int wide(struct padded p, int n) { return p.a * n; }
struct entry made(int n) { struct entry e = { n, { 1, n } }; return e; }
extern int taker(struct entry e, int n);
extern int (*hook)(struct entry e, int n);
int call(const struct entry *e) { return taker(*e, 3); }
int through(const struct entry *e) { return hook(*e, 3); }
static int own(struct entry e, int n) { return e.tag * n; }
int direct(const struct entry *e) { return own(*e, 3); }
void *address(void) { return (void *) own; }
