/* A size behind a parameter that a call gives and the function asked can't be handed: one of external linkage, or one whose address is taken, which gcc 15.2 inlines all the same and has the 16 bytes at
   that call, less the steps that the running program makes. c2r's one text of it has the unknown there and says so: a row `lost` (doc/core/SPEC.md §15.83). `ask_none` is called with what nobody has a size
   of, and none is said to be lost. Judged with object-bytes-unsaid.main.c; the harness prints no size that differs. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fstrict-flex-arrays=3 */
/* c2r-lost: ask_open ask_taken ask_far */
/* c2r-mutant: os-lost-calls */
#define LEFT(p) (long)__builtin_dynamic_object_size(p, 0)
void keep(void *);
struct coin { unsigned a, b, c, d; };
int short_of;
static inline void check(long room, unsigned n) { if (room >= 0 && room < (long)n) short_of++; }
void ask_open(char *to, unsigned at, unsigned n) { check(LEFT(to + at), n); to[at] = 1; }
static inline void ask_taken(char *to, unsigned at, unsigned n) { check(LEFT(to + at), n); to[at] = 2; }
void (*taken)(char *, unsigned, unsigned) = ask_taken;
void ask_far(char *to, unsigned at) { check(LEFT(to + at), 1); to[at] += 3; }
static inline void between(char *to, unsigned at) { ask_far(to, at); }
static inline void ask_none(char *to, unsigned at, unsigned n) { check(LEFT(to + at), n); to[at] = 4; }
void by_open(unsigned at) { struct coin c = {}; ask_open((char *)&c, at, 1); keep(&c); }
void by_taken(unsigned at) { struct coin c = {}; ask_taken((char *)&c, at, 1); keep(&c); }
void by_far(unsigned at) { struct coin c = {}; between((char *)&c, at); keep(&c); }
void by_none(char *to, unsigned at) { ask_none(to, at, 1); }
