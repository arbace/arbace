/* Two ways that `.symver` puts a function of GNU's attribute `warning` into gcc 15.2's object with a version behind its name, and only one of them says that it is called (doc/core/SPEC.md §15.55). A lighthouse. `.symver horn, horn@V2` renames what C calls: the object has `horn@V2`, undefined, and no `horn`, and the call in `fog` stands: a line `told`, without numbers.
   `.symver lamp_of_old, dazzle@V1` gives the lamp's own function a second name: the object has `dazzle@V1` too, but defined, where the lamp's body is, and nobody calls `dazzle`: gcc knows that no `hours` over 30 comes to it in `watch`, and the Rust's text has the call: a line `unnamed`, and one for the asm statement, which spells the name. The mutant takes the one for the other, and `dazzle`'s call has no such line. Arbace's own. */
/* c2r-flags: -O2 -w */
/* c2r-gcc-object: a64-versions.o */
/* c2r-accepted: - dazzle unnamed 1 0 */
/* c2r-accepted: - horn told - - */
/* c2r-accepted: fog horn told - - */
/* c2r-accepted: watch dazzle unnamed 1 0 */
/* c2r-mutant: accepted-versioned */
void horn(void) __attribute__((__warning__("wake the harbour master first")));
void dazzle(void) __attribute__((__warning__("not towards the sea")));
int look(long);
int lamp_of_old(int wicks) { return look(wicks) + 1; }
__asm__(".symver lamp_of_old, dazzle@V1");
__asm__(".symver horn, horn@V2");
int fog(long yards) { if (yards < 200) horn(); return look(yards); }
int watch(long hours)
{
	if (hours > 20)
		return 0;
	if (hours > 30)
		dazzle();
	return look(hours + __builtin_constant_p(hours));
}
