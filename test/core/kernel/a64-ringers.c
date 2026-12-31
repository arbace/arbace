/* A `warning` whose function has a body in the unit, or gets its attribute from another (doc/core/SPEC.md §15.55): gcc's object doesn't say all of its calls by a name left open. A ringer has a rope of their own, sixteen spans long, or takes the tower's, whose length nobody knows; on their own they
   ring one of seven things. `treble` calls `peal`, which gcc 15.2 keeps in the unit and calls where it stands; `tenor`'s `toll` is taken in whole; `second`'s `chime` is another name of `strike`, whose body gcc takes in too; `third`'s `knell` has only a copy of `muffled`'s attribute, and `fourth`'s `gong` is `muffled` itself by its label alone; `fifth`'s `tug` is `clapper`, whose body is here, by its label, `sixth`'s `carillon` by an asm statement at file scope, which has a line of its own. In all seven gcc knows
   the rope's length and does what is asked, by a call or in place (`tenor` and `second` name nobody's but `pull`), and c2r doesn't know it: each has its line, with a number for `gong` alone: `knell` is open in the object too, but its attribute is another's by `copy`, of which c2r counts nothing. `sexton` calls `peal` whatever the rope is, and has one too. The mutants take a body's name for one that the object would count, and a copied attribute for none. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -w */
/* c2r-gcc-object: a64-ringers.o */
/* c2r-accepted: - carillon told - - */
/* c2r-accepted: fifth tug told - - */
/* c2r-accepted: fourth gong told 1 1 */
/* c2r-accepted: second chime told - - */
/* c2r-accepted: sexton peal told - - */
/* c2r-accepted: sixth carillon told - - */
/* c2r-accepted: tenor toll told - - */
/* c2r-accepted: third knell told - - */
/* c2r-accepted: treble peal told - - */
/* c2r-says: ok, told: 8 functions call 7 warning functions gcc kept, and an asm statement or an object at file scope names one */
/* c2r-mutant: sites-own-body */
/* c2r-mutant: sites-copied */
#define ROPE(r) __builtin_object_size((r), 0)
int pull(const char *, long);
void muffled(void) __attribute__((__warning__("the bell is muffled")));
static __attribute__((__noinline__, __warning__("sixteen spans"))) void peal(void) { pull("peal", 3); }
static __attribute__((__warning__("sixteen spans"))) void toll(void) { pull("toll", 1); }
void strike(void) { pull("strike", 2); }
void chime(void) __attribute__((__alias__("strike"), __warning__("sixteen spans")));
void knell(void) __attribute__((__copy__(muffled)));
void gong(void) __asm__("muffled");
static __attribute__((__noinline__, __used__)) void clapper(void) { pull("clapper", 6); }
void tug(void) __asm__("clapper") __attribute__((__warning__("sixteen spans")));
__asm__(".set carillon, clapper");
void carillon(void) __attribute__((__warning__("sixteen spans")));
#define RINGER(name, ring) \
	int name(char *tower, long wind) \
	{ \
		char own[16], *rope = wind ? tower : own; \
		own[3] = 'r'; \
		if (wind) return pull(tower, wind); \
		if (ROPE(rope) == 16) ring(); \
		return pull(rope, 4); \
	}
RINGER(treble, peal)
RINGER(tenor, toll)
RINGER(second, chime)
RINGER(third, knell)
RINGER(fourth, gong)
RINGER(fifth, tug)
RINGER(sixth, carillon)
int sexton(int rung) { peal(); return rung + 1; }
