/* Calls of functions of GNU's attribute `warning` that gcc keeps, under conditions where c2r found no assertion or a certain 0, beside gcc's object of the unit (doc/core/SPEC.md §15.55): whatever a condition says, the object is asked for the names. A harbour's keeper: `moor` sounds the
   depth twice by a function that is constant by its type alone, and gcc has the two alike; `stow` asks nothing but how large a crate is, which a condition found to be the hull. gcc 15.2 calls `aground` and `cracked`: both functions are in Rust, and a line each says so. `drift` asks of a number that nobody
   knows, and `lost` is no name in the object: no line. The mutants: no line, so that the unit is refused for the names nobody tells of (`told-silent`), and a unit that says nothing of them in its last line (`told-whole`). Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -w */
/* c2r-gcc-object: a64-moorings.o */
/* c2r-accepted: moor aground told 1 1 */
/* c2r-accepted: stow cracked told 1 1 */
/* c2r-says: ok, told: 2 functions call 2 warning functions gcc kept */
/* c2r-mutant: told-silent */
/* c2r-mutant-ends: told-whole ok, whole */
typedef int sounding(long);
extern const sounding depth;
void aground(void) __attribute__((__warning__("the depth is known")));
void cracked(void) __attribute__((__warning__("the hull's room is known")));
void lost(void) __attribute__((__warning__("the heading is known")));
int note(int);
int load(char *);
static char hull[6];
int moor(long key)
{
	int fathoms = depth(key);
	if (__builtin_constant_p(fathoms == depth(key))) aground();
	return note(fathoms);
}
int stow(char *crate)
{
	load(hull);
	if (crate != hull) return 0;
	if (__builtin_object_size(crate, 0) == 6) cracked();
	return load(crate);
}
int drift(long key)
{
	int heading = note(key);
	if (__builtin_constant_p(heading)) lost();
	return note(heading + 1);
}
