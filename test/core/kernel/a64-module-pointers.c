/* As object-module-pointers.c for aarch64 (doc/core/SPEC.md §15.53): static functions with a name that takes their attributes over by GNU's `copy`, and what holds those names and is read by nothing here: a table of two rows and, in another section, a structure with one name between numbers. The Rust's, both, and under the
   mutant the C shim's. A bell tower, whose ropes are listed for the ringers. The task is this file's own. Judged with a64-module-pointers.main.c. Arbace's own, EPL-1.0. */
/* c2r-text: static mut ropes: [rope; 2] = [ */
/* c2r-text: rope { length: 31, pull: Some(tower_peal) }, */
/* c2r-text: rope { length: 18, pull: Some(tower_toll) } */
/* c2r-text: #[unsafe(link_section = ".ropes")] */
/* c2r-text: #[unsafe(link_section = ".plate")] */
/* c2r-text: says: Some(tower_motto), */
/* c2r-says: ok, whole */
/* c2r-mutant: copy-body */
/* c2r-mutant-shim: copy-body c2r-statics: plate ropes */
/* c2r-mutant: attr-used-keep */
#define A(...) __attribute__((__VA_ARGS__))
struct bell { long struck; int tone; };
static int A(used, section(".tower.text")) peal(struct bell *b, int times) { while (times-- > 0) b->struck += b->tone; return (int)b->struck & 63; }
static int A(noinline, no_instrument_function) toll(struct bell *b, int times) { b->struck -= times; return b->tone ^ times; }
static const char *A(unused, cold) motto(unsigned hour) { return hour % 12 < 6 ? "I call the living" : "I mourn the dead"; }
int tower_peal(struct bell *, int) A(copy(peal)) A(alias("peal"));
int tower_toll(struct bell *, int) A(alias("toll"), copy(toll));
const char *tower_motto(unsigned) A(copy(motto)) A(alias("motto"));
static struct rope { unsigned short length; int (*pull)(struct bell *, int); } ropes[] A(used, section(".ropes")) = { { 31, tower_peal }, { 18, tower_toll } };
static struct { long cast; const char *(*says)(unsigned); char crown; } plate A(section(".plate"), used) = { 1609, tower_motto, 'x' };
