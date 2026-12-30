/* The statics that c2r writes no Rust for, one of each reason, named in the unit's line with it (doc/core/SPEC.md §15.39; more of them on x86-64: object-alias-static.c, -section-flags.c, -table-left.c, -left-rounds.c): a harbour's lamps. A letter of a string, a function at a number in an object aligned over its type (another is Rust's, §15.80), a list whose ending a section's walk would see, one in such a section
   that Rust's alignment makes longer; and, where the control prints a list an entry short, one of another size than gcc's (`tides`, §15.55). Arbace's own, EPL-1.0. */
/* c2r-gcc-object: a64-statics-told.o */
/* c2r-flags: -O2 */
/* c2r-says: ok, all functions in Rust; in C: the static absent: a static's function pointer that is a number, no function of Rust's constants, the static letter: its initializer not constant, the static loose: its size, an array of no size given elements, in a section that may be walked, the static wick: 12 bytes aligned to 16 in the section lamps: Rust's is longer, and the section may be walked */
/* c2r-mutant-ends: flex-empty ok, all functions in Rust; in C: the static absent: a static's function pointer that is a number, no function of Rust's constants, the static letter: its initializer not constant, the static loose: its size, an array of no size given elements, in a section that may be walked, the static tides: gcc's object has 32 bytes, the text 24, the static wick: 12 bytes aligned to 16 in the section lamps: Rust's is longer, and the section may be walked */
/* c2r-mutant-ends: static-silent ok, all functions in Rust; in C: the static letter: its initializer not constant, the static loose: its size, an array of no size given elements, in a section that may be walked, the static wick: 12 bytes aligned to 16 in the section lamps: Rust's is longer, and the section may be walked */
#define ROW __attribute__((__section__("lamps"), __used__))
int swing(int);
typedef int (*keeper)(int);
struct tide { int hour, height; };
struct book { long year; struct tide days[]; };
struct rope { long knots; char ends[]; };
static const long letter = "mainsail"[3];
static keeper __attribute__((__aligned__(16))) absent = (keeper)0x7000;
static struct rope ROW loose = { 3, { 1, 2, 3 } };
static int ROW __attribute__((__aligned__(16))) wick[3] = { 1, 2, 3 };
static struct book tides = { 1884, { { 5, 31 }, { 11, 2 }, { } } };
long third(void) { return letter; }
int call_keeper(int n) { return n ? absent(n) : swing(n); }
void replace(keeper k) { absent = k; }
int pull(int i) { return loose.ends[i] + wick[i]; }
int high(int i) { tides.days[i].hour++; return tides.days[i].height; }
