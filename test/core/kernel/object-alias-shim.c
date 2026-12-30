/* K3 (doc/core/SPEC.md §15.52): aliases in a unit with a C shim: made once, by the Rust, where their targets stand; the shim, which holds
   the function of x87 asm, knows the names alone. Judged by core-kernel c2r-objects-judge against gcc's object of this file, linked with
   object-alias-shim.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: shim-alias */
#define A(...) __attribute__((__VA_ARGS__))
extern int plus_four(int);
inline int plus_four(int a) { return a + 4; }	/* a symbol, by the declaration before */
extern int four_more(int) A(alias("plus_four"));
static int plus_five(int a) { return a + 5; }
int five_more(int) A(weak, noinline, alias("plus_five"));
static int number = 6;
extern int number_too A(unused, alias("number"));
extern int *where(void);
int *where(void) { return &number; }
extern int *A(alias("where")) place(void);
/* the shim's: its own use of an alias another unit's name to it */
int negated(double d) { __asm__("fchs" : "+t"(d)); return (int)d + four_more(1); }
int sum(int a) { return four_more(a) * 100 + five_more(a) * 10 + number_too + *place(); }
