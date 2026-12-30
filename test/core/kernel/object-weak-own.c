/* Objects the unit defines weak (doc/core/SPEC.md §15.79): each may be another unit's at the link, so the unit's own code reads and writes the symbol, never the body it
   gives. Of each shape two: one the harness replaces, one it leaves. A pointer to a function with no value, a number, a structure with a text's
   address, a text and a table that are const, one aligned, one of a section; the address of one in another's initializer.
   object-weak-own.main.c has the strong ones. The mutant binds them strong: the link refuses two of a name. Arbace's own, EPL-1.0. */
/* c2r-mutant: weak-strong */
#define WEAK __attribute__((__weak__))
int WEAK (*ring)(int);
int WEAK (*knock)(int);
int WEAK tide = 7;
int WEAK draught = 11;
struct crew { short size; long pay[2]; const char *name; };
struct crew WEAK night = { 3, { 100, 20 }, "night" };
struct crew WEAK day = { 5, { 10, 2 }, "day" };
const char motto[] WEAK = "slow and steady";
const char title[] WEAK = "harbour";
const int WEAK marks[3] = { 2, 4, 8 };
char WEAK __attribute__((__aligned__(64))) deck[65];
int WEAK __attribute__((__section__(".data.quay"))) quay = 9;
int *const level[2] = { &tide, &draught };
int answer(int n) { return (ring ? ring(n) : -1) * 100 + (knock ? knock(n) : -2); }
int water(void) { tide++; draught += 2; return tide * 1000 + draught; }
int behind(int i) { return *level[i]; }
int one(const int *p) { return (p == &tide) + 2 * (p == level[0]); }
long wages(int i) { struct crew *c = i ? &day : &night; c->size++; return c->size * c->pay[0] + c->pay[1] + c->name[0]; }
int letters(void) { return motto[0] * 256 + title[0] + (int)sizeof motto; }
int mark(int i) { return marks[i & 1] + marks[2]; }
int moor(void) { deck[64]++; quay--; return ((unsigned long)deck & 63) * 1000 + deck[64] * 100 + quay; }
