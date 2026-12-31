/* A pointer to a function loaded into a local by an assignment, called there (doc/core/SPEC.md §15.55), in a unit whose assertion is reached
   through a table: whether the function stores a pointer gcc may know asked of that very store, and c2r ran out of stack (Alpine's
   arch/x86/kernel/nmi.c). What `through`, `kept` and `both` load is the running program's: nothing is refused. The mutant takes the store for one
   of a pointer gcc may know. Without gcc's object c2r takes nothing for the running program's alone but by two witnesses, since 2026-12-28, and leaves more to C, whatever this rule says: so the text is raised without that ground, the mutant too (c2r-under). Arbace's own, EPL-1.0. */
/* c2r-no-undef: too_large */
/* c2r-under: sites-runs-shown+sites-runs-pointed */
/* c2r-mutant: sites-storing */
/* c2r-mutant-refused: an assertion c2r cannot decide */
typedef unsigned long size;
typedef size sized(size);
/* a rule asked for a size as often as it says */
struct rule { sized *by, *before; int times; };
void too_large(void) __attribute__((__error__("larger than its place")));
static inline size fits(size n) { if (__builtin_constant_p(n) && n > 8) too_large(); return n; }
static sized *const table[] = { fits };
size right(size n) { return table[0](8) + n; }
size through(struct rule *r)
{
	size n = 0;
	sized *by;
	for (int i = r->times; i > 0; i--) {
		by = r->by;
		n += by(8 + i);
	}
	return n;
}
size kept(struct rule *r) { r->before = r->by; return r->before(10); }
size both(struct rule *r) { sized *a, *b; a = r->by; b = r->before; r->by = b; r->before = a; return a(11) - b(12); }
