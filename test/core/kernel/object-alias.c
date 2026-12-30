/* K3 (doc/core/SPEC.md §15.52): a second symbol for a function or an object of the unit's, internal or external, as a driver's table of
   devices has one: its value, binding, type and size the target's, and used in the unit itself the target. Judged by core-kernel
   c2r-objects-judge against gcc's object of this file, linked with object-alias.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: alias-object */
/* c2r-mutant: alias-const */
/* c2r-text: static steps: [step; 4] */
/* c2r-mutant: alias-two */
/* c2r-mutant: weak-inline */
#define A(...) __attribute__((__VA_ARGS__))
struct id { unsigned vendor, product; const char *name; };
struct step { unsigned short at; unsigned char by; };
/* a table nothing but its second name leads to */
static const struct id table[] = { { 1, 2, "one" }, { 3, 4, "three" }, { 0, 0, 0 } };
extern const struct id device_table[3] A(alias("table"));
/* numbers alone, in a section by its name */
static const struct step steps[4] A(section(".rodata.steps")) = { { 10, 1 }, { 20, 2 }, { 30, 3 }, { 40, 4 } };
extern const struct step step_table[4] A(alias("steps"));
unsigned walk(void) { unsigned s = 0; for (int i = 0; i < 4; i++) s += steps[i].at * steps[i].by; return s; }
/* never written here by its own name: by the harness, and by the other one */
static int level = 4;
extern int shared_level A(alias("level"));
int read_level(void) { return level; }
static int limit = 6;
extern int other_limit A(alias("limit"));
int raise_limit(int by) { int was = limit; other_limit = was + by; return limit * 100 + was; }
int same_limit(void) { return &other_limit == &limit; }
/* a second one of the same; an alias of an alias; a weak one */
extern int plain_name A(alias("level"));
extern int third_name A(alias("shared_level"));
extern int soft_level A(weak, alias("level"));
/* functions by the same rule */
static int twice(int a) { return a * 2 + level; }
extern int twice_too(int) A(alias("twice"));
extern int twice_soft(int) A(weak, alias("twice"));
int firm(int a) { return a - 1; }
extern int firm_too(int) A(alias("firm"));
extern int firm_third(int) A(alias("firm_too"));
int by_names(int a) { return twice(a) + twice_too(a) * 100 + firm_third(a) * 10000; }
/* weak says nothing on an inline declaration: a strong symbol, as gcc makes it (one without a symbol: object-weak-alias.c) */
extern int inline_weak(int);
A(weak) inline int inline_weak(int a) { return a + 8; }
int inline_called(int a) { return inline_weak(a) * 100; }
