/* A call through a pointer that may be a null one, the number at the end of `c ? s : 0` (doc/core/SPEC.md §15.55). The number names no function, so gcc
   doesn't know whom the call reaches, and an assertion in a function of the unit whose address is taken isn't asked with that call's arguments. The
   program's own pointer comes out of a statement expression whose last statement is the local itself. Judged with object-sites-null.main.c. Without gcc's object c2r takes nothing for the running program's alone but by two witnesses, since 2026-12-28, and leaves more to C, whatever this rule says: so the text is raised without that ground, the mutant too (c2r-under). Arbace's own, EPL-1.0. */
/* c2r-no-undef: past */
/* c2r-under: sites-runs-shown+sites-runs-pointed */
/* c2r-mutant: sites-null */
/* c2r-mutant: sites-round */
/* c2r-mutant-refused: an assertion c2r cannot decide */
typedef unsigned long size;
/* stages of work in a ring, some idle */
struct stage { struct stage *on; void (*work)(struct stage *, const char *, size); size done; };
struct load { size len; int kind; };
int weigh(struct load *);
void past(void) __attribute__((__error__("past the end")));
char text[32];
static void stamp(struct stage *s, const char *from, size n)
{
	if (n > sizeof(text) && __builtin_constant_p(n)) past();
	s->done += n + (size)from[0];
}
void (*standard)(struct stage *, const char *, size) = stamp;
/* (said by a body, or gcc has no way from a pointer to it: object-sites-spoken.c) */
void usual(struct stage *s) { s->work = standard; }
#define BUSY(s) ({ struct stage *t = (s); if (!t->work) t = t->on; t; })
int rounds(struct stage *s, int n)
{
	int worked = 0;
	while (n-- > 0) {
		struct load l = { .len = 40, .kind = n };
		struct stage *now = weigh(&l) ? BUSY(s) : 0;
		if (!now) continue;
		now->work(now, text, l.len);
		worked += l.kind;
		s = now->on;
	}
	return worked;
}
