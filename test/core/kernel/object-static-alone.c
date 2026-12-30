/* statics c2r writes no Rust for (doc/core/SPEC.md §15.39), each the C shim's, the unit's others the Rust's: an internal one, read and
   written by the Rust through its alias, whose initializer names an object and two functions of the unit's, one internal, and a
   declared function; an external one,
   linked by symbol; one that only another's initializer names. Judged against gcc's object of this file, linked with
   object-static-alone.main.c. Arbace's own, EPL-1.0. */
/* c2r-statics: handler inner taken */
/* c2r-told: ok, all functions in Rust; in C: 2 statics handler, taken: a static's function pointer that is a number, no function of Rust's constants, the static inner: its initializer not constant */
/* c2r-text: static mut plain */
/* c2r-mutant: static-alone */
typedef int (*reader)(void);
extern int outside(void);

int plain = 5;
static int counts[4] = { 1, 2, 3, 4 };
struct probe { reader read; int *at; long tag; struct probe *self; reader own, seen; };
static int inside(void) { return counts[0] * 1000; }
int visible(void) { return 7; }

/* what an object's address says as a condition, c2r leaves to gcc */
static struct probe inner = { outside, &counts[1], &plain ? 19 : 4, &inner, inside, visible };
/* an address held as a number, a member (its type a number's in Rust) */
struct place { unsigned long at; int size; };
static const struct place places[] = { { (unsigned long)&counts[2], 4 }, { (unsigned long)inside, 0 }, { (unsigned long)&plain + 1, 3 } };
static const long gap = (char *)&counts[3] - (char *)&counts[1];
/* (aligned over their type: a number for a function in one that is not is Rust's, §15.80) */
reader handler __attribute__((aligned(32))) = (reader)0x4000;
static reader taken __attribute__((aligned(32))) = (reader)0x5000;

int read_inner(void) { return inner.read() + *inner.at + (int)inner.tag + (inner.self == &inner); }
int own_inner(void) { return inner.own() + inner.seen() + (inner.own == inside) + (inner.seen == visible); }
int place_ok(int i) { return places[i].at == (i == 0 ? (unsigned long)&counts[2] : i == 1 ? (unsigned long)inside : (unsigned long)&plain + 1); }
void next_inner(void) { inner.at++; counts[2] += plain; }
long gap_of(void) { return gap; }
unsigned long handler_bits(void) { return (unsigned long)handler; }
unsigned long taken_bits(void) { return (unsigned long)taken; }
void take(reader r) { taken = r; handler = r; }
int call(void) { return taken() + handler(); }
