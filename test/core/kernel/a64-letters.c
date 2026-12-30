/* What gcc's object says of a word handed on (doc/core/SPEC.md §15.56, letters-asked): `monogram` asks gcc for the second letter of a name. For a name in quotes gcc has the letter and the stencil is cut; for a guest's it hasn't, and the letters are drawn by hand. An always_inline function leaves no trace of its own, so the names in each
   caller's code are the proof: `napkin`, `corner` and `kerchief` hold `stencil` and no `by_hand`, `guest` the other way round. `pair` and `trousseau` hold both: which of their names was cut isn't said, and all stay 0. `either` hands one of two names, a letter that the
   running program has. `sampler` holds a `stencil` of its own, so the name proves nothing. `initial` has an assertion on the way of 1, for a W takes more thread than there is: such a question stays 0 whatever is handed, though `cushion` holds no `by_hand`. 
   So it is where the other name's letter is one that gcc knows and c2r doesn't say, the crest's in `heirloom`, or one asked for before, in `godchild`. 
   `ribbon` needs thread for its first letter, which is the fancier the later it stands in the alphabet, and for the length of its motto: with a motto in quotes gcc has both numbers, so the call hands the length, and rustc's object of this text must name no `strlen`, as gcc's doesn't. An embroiderer's shop. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-gcc-object: a64-letters.o */
/* c2r-accepted: initial too_long left cushion - */
/* c2r-text: *name.wrapping_add(1usize) as i32 */
/* c2r-proof: napkin monogram 1 names stencil */
/* c2r-proof: corner monogram 1 names stencil */
/* c2r-proof: kerchief monogram 1 names stencil */
/* c2r-proof: pair monogram 1 open stencil */
/* c2r-proof: trousseau monogram 1 open stencil */
/* c2r-proof: trousseau monogram 1 open stencil */
/* c2r-proof: sampler monogram 1 open - */
/* c2r-proof: heirloom monogram 1 open stencil */
/* c2r-proof: godchild monogram 1 open stencil */
/* c2r-proof: banner ribbon 1 names spool */
/* c2r-proof: label ribbon 1 names spool */
/* c2r-text: as *mut u8, true, 15) */
/* c2r-text: wrapping_add(2usize), true, 4) */
/* c2r-text: ribbon(cloth, motto, false, 0) */
/* c2r-no-text: strlen */
/* c2r-mutant: ck-text */
/* c2r-mutant: ck-length */
/* c2r-mutant: ck-lacks */
/* c2r-mutant: ck-text-open */
/* c2r-mutant: ck-text-bound */
#define KNOWN(x) __builtin_constant_p(x)
int stencil(int, int);
int by_hand(int, const char *, int);
int spool(int, int);
extern void too_long(void) __attribute__((error("more thread than there is")));
/* the stitches of a name's second letter, and one to end the thread */
static inline __attribute__((always_inline)) int monogram(int cloth, const char *name)
{
	int stitches;
	if (KNOWN(name[1])) stitches = stencil(cloth, name[1]); else stitches = by_hand(cloth, name, 3);
	return stitches * 2 + 1;
}
static inline __attribute__((always_inline)) int initial(int cloth, const char *name)
{
	int spools = 1;
	if (KNOWN(*name)) { spools = 2; if (*name == 'W') too_long(); } else spools = by_hand(cloth, name, 1);
	return spools + cloth;
}
int napkin(int cloth) { return monogram(cloth, "Ada"); }
int corner(int cloth) { return monogram(cloth, &"Miranda"[2]); }
int kerchief(int cloth) { return monogram(cloth, "Bo" + 1); }
int guest(int cloth, const char *name) { return monogram(cloth, name); }
int pair(int cloth, const char *name) { return monogram(cloth, "Eva") + monogram(cloth + 1, name); }
int trousseau(int cloth, const char *name) { return monogram(cloth, "Ida") - monogram(cloth + 1, "Una") + monogram(cloth + 2, name); }
int either(int cloth, int eldest) { return monogram(cloth, eldest ? "Ada" : "Eva"); }
int sampler(int cloth) { return stencil(cloth, 'A') + monogram(cloth, "Lea"); }
static const char crest[] = "Oak";
int heirloom(int cloth) { return monogram(cloth, "Fir") + monogram(cloth + 1, crest) + by_hand(cloth, crest, 1); }
int godchild(int cloth, const char *name) { return name[1] == 'o' ? monogram(cloth, name) - monogram(cloth + 1, "Ute") : by_hand(cloth, name, 2); }
static inline __attribute__((always_inline)) int ribbon(int cloth, const char *motto)
{
	int thread = 4;
	if (KNOWN(*motto)) {
		thread += (*motto & 31) * 2;
		thread += (int) __builtin_strlen(motto) * 3;
		thread += spool(cloth, thread);
	} else
		thread += by_hand(cloth, motto, 9);
	return thread ^ cloth;
}
int banner(int cloth) { return ribbon(cloth, "Home sweet home"); }
int label(int cloth) { return ribbon(cloth, "Lilies" + 2); }
int gift(int cloth, const char *motto) { return ribbon(cloth, motto); }
int cushion(int cloth) { return initial(cloth, "Noor"); }
