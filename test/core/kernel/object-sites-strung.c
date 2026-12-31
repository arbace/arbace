/* What a pointer written many times is made from (doc/core/SPEC.md §15.55, "One place under two names"). In `strung` two pointers are made from each other a dozen times: c2r once followed each write
   to every other one and did not end; each local is followed once now, and this file's judgement ends in moments or the cure is gone. Nothing is lost by it: in `behind` and `turned` the pointer is made
   from itself, or from another made from it, and from the member asked for behind that; gcc keeps both calls (-O1 and -O2), and they are refused by name.
   `strung` is left to C as well, and ends as soon: gcc 15.2 has no number there either, but without its object c2r has to show that ("0 only where it is shown"), and does not for a member read after so many stores. `asked` asks of the number it puts there, which is any: shown, and printed. Arbace's own, EPL-1.0. */
/* c2r-refused: behind: an assertion c2r cannot decide */
/* c2r-refused: turned: an assertion c2r cannot decide */
/* c2r-refused: round_about: an assertion c2r cannot decide */
/* c2r-refused: strung: an assertion c2r cannot decide */
/* c2r-printed: asked */
/* c2r-gcc-refuses: call to 'past' declared with attribute error: past the end */
/* c2r-mutant: sites-names */
void past(void) __attribute__((__error__("past the end")));
struct shelf { int id, room; };
char *step(char *, const char *, int);
int *pick(int *, int);
int strung(struct shelf *f, char *a, const char *end)
{
	char *b = a;
	a = step(a, end, 1); b = step(b, a, 2); a = step(b, end, 3); b = step(a, b, 4); a = step(a, b, 5); b = step(b, a, 6);
	a = step(b, end, 7); b = step(a, b, 8); a = step(a, b, 9); b = step(b, a, 10); a = step(b, end, 11); b = step(a, b, 12);
	*a = 0; *b = 0;
	if (__builtin_constant_p(f->room)) past();
	return f->room;
}
int asked(struct shelf *f, int n) { int *a = pick(0, 1), *b = a; a = pick(b, 2); b = pick(a, 3); a = &f->room; b = a; *b = n; if (__builtin_constant_p(n)) past(); return f->id; }
int behind(struct shelf *f) { int *a = pick(0, 1); a = pick(a, 2); a = pick(a, 3); a = &f->room; *a = 41; if (__builtin_constant_p(f->room)) past(); return f->id; }
int turned(struct shelf *f) { int *a = &f->id, *b = a; b = pick(a, 1); a = pick(b, 2); b = a; a = &f->room; b = a; *b = 41; if (__builtin_constant_p(f->room)) past(); return f->id; }
int round_about(struct shelf *f, int n) { int *a = pick(0, 1), *b = a; while (n--) { b = a; a = pick(b, n); a = b; b = &f->room; a = b; } a = b = &f->room; *a = 41; if (__builtin_constant_p(f->room)) past(); return f->id; }
