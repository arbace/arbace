/* Numbers that gcc doesn't know, though a constant is near (doc/core/SPEC.md §15.55): `lent` asks for the jar's beans and writes 7 through a pointer it was given,
   and gcc never takes that for the beans, not even where the two addresses were found equal (`found`). gcc 15.2 leaves both calls out (-O1, -O2, -Os). Both ask before they write: past the write nobody can show that the beans are still any number, and without gcc's object they would go to C. The mutant refuses them.
   Judged against gcc's object with object-numbers-apart.main.c. Without gcc's object c2r takes nothing for the running program's alone but by two witnesses, since 2026-12-28, and leaves more to C, whatever this rule says: so the text is raised without that ground, the mutant too (c2r-under). Arbace's own, EPL-1.0. */
/* c2r-flags: -fno-strict-overflow */
/* c2r-no-undef: past */
/* c2r-under: sites-runs-shown */
/* c2r-mutant: sites-runs-given */
/* c2r-mutant-refused: an assertion c2r cannot decide */
void past(void) __attribute__((__error__("past the end")));
int ask(int);
struct jar { int beans, lids; };
int *beans_of(struct jar *j) { return &j->beans; }
int lent(struct jar *j, int *p)
{
	if (__builtin_constant_p(j->beans) && j->beans < 8) past();
	*p = 7;
	return ask(j->lids);
}
int found(struct jar *j, int *p)
{
	if (p != &j->beans) return ask(1);
	if (__builtin_constant_p(j->beans) && j->beans < 8) past();
	*p = 7;
	return ask(2);
}
