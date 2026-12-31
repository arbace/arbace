/* A constant table that a function left to the C reads (doc/core/SPEC.md §15.39, rule 7): gcc must see what stands in it, as in the whole C, so its C is the shim's
   and the Rust reads it by its symbol. What it points to stays where it is, a table of a walked section too. A mill's gears. Arbace's own, EPL-1.0. */
/* c2r-switch: C2R_LEAVE */
/* c2r-refused: an assertion c2r cannot decide: the call of slip under a condition that asks __builtin_constant_p */
/* c2r-statics: gears levers mills */
/* c2r-told: ok, in part: 8 of 18 functions stay in C; in C: 3 statics gears, levers, mills: a constant table that a function in C names; 1 assertion that c2r reads gcc doesn't know the number of: no object says so */
/* c2r-mutant: table-rust */
/* c2r-shim-no-text: turned = */
/* c2r-shim-no-text: row_two = */
int slips;
__attribute__((__warning__("a gear slips"), __noinline__)) void slip(int by) { slips = slips * 3 + by; }
#define ALWAYS static inline __attribute__((__always_inline__))
/* rings where gcc knows the number */
ALWAYS int teeth(int n) { if (__builtin_constant_p(n) && n > 6) slip(n); return n * 2; }

struct gear { int teeth; int (*turn)(int); int *count; const struct gear *next; };
struct mill { const struct gear *first; const char *name; int size; };
static int turned, back = 3;
int stones = 5;
static __attribute__((__noinline__)) int slow(int n) { turned += n; return turned; }
int quick(int n) { return n + stones; }
static const struct gear gears[3] = { { 7, slow, &turned, 0 }, { 4, quick, &stones, &gears[0] }, { 9, slow, &back, &gears[1] } };
static int (*const levers[])(int) = { quick, slow, 0 };
static const struct mill mills[] = { { &gears[2], "upper", 1 }, { &gears[1], "lower", 8 } };
static const int plain[4] = { 1, 8, 2, 9 };

/* in the C, for the assertion behind teeth(): each stays there by its own name, and the Rust has a teeth() that nothing calls */
int first_teeth(void) { return teeth(gears[0].teeth); }
int second_teeth(void) { return teeth(gears[1].teeth); }
int through(void) { return teeth(mills[0].first->teeth) + mills[1].name[0]; }
int size_of(int upper) { return teeth(upper ? mills[0].size : mills[1].size); }
int lever(int n) { return teeth(levers[1] == slow ? 8 : n) + levers[0](n) + levers[1](n); }
int counted(void) { *gears[2].count += 1; *gears[0].count += 10; return teeth(plain[1]) + *gears[0].count; }
int unknown(int k) { return teeth(gears[k].teeth); }

/* the Rust's, of the same tables */
int walk(int k, int n) { const struct gear *g = &gears[k]; int s = 0; while (g) { s = s * 10 + g->teeth; if (g->turn == slow) s += g->turn(n); g = g->next; } return s; }
const struct gear *third(void) { return &gears[2]; }
int same(const struct gear *g) { return g == mills[0].first && levers[2] == 0; }
int state(void) { return turned * 1000 + back * 10 + stones; }

/* a table whose place counts: the linker lays its section out, walked from its start */
struct row { int (*f)(int); int n; };
static int one(int n) { return n + 1; }
#define ROW __attribute__((__section__("mill_rows"), __used__))
static const struct row row_one ROW = { one, 1 };
static const struct row row_two ROW = { quick, 2 };
extern const struct row __start_mill_rows[], __stop_mill_rows[];
int of_row(int n) { return teeth(n) + row_two.f(n) + row_two.n; }
int rows(int n) { int s = 0; for (const struct row *r = __start_mill_rows; r < __stop_mill_rows; r++) s += r->f(n) * r->n; return s; }
