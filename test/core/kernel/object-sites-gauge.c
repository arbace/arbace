/* A number read from a volatile place (doc/core/SPEC.md §15.55): gcc has none for it (15.2, -O1 to -O3), whatever the place is, so __builtin_constant_p is 0 and the assertion's
   call is dropped; c2r could not say and refused `notch`. Through a member, a local, a statement expression, a cast of a pointer, a product and a second function; of a const
   volatile object with an initializer as well. The check that runs stays. A known
   number changes no result here: whether gcc has one is not the program's to know. Judged with object-sites-gauge.main.c.
   A read of such a place is one of the few numbers shown to be open ("0 only where it is shown"); the second mutant leaves it out there. Arbace's own, EPL-1.0. */
/* c2r-same-undef */
/* c2r-no-undef: never */
/* c2r-mutant: sites-volatile */
/* c2r-mutant: witness-volatile */
/* c2r-mutant-refused: an assertion c2r cannot decide */
struct dial { int marks; volatile unsigned char at; };
void never(void) __attribute__((__error__("a dial without marks")));
unsigned slower(unsigned marks);
static const volatile unsigned fixed = 6;
static inline unsigned notch(unsigned marks)
{
	unsigned most = 360;
	if (__builtin_constant_p(marks)) { if (!marks) never(); }
	else if (marks > 40) return slower(marks);
	return marks ? most / marks : 0;
}
unsigned member(const struct dial *d) { return notch(d->at); }
unsigned product(const struct dial *d) { unsigned m = d->at; return notch(m * 10) + notch(12); }
unsigned stated(const struct dial *d) { return notch(({ unsigned char now = d->at; now; })); }
unsigned through(int *marks) { return notch(*(volatile int *)marks); }
unsigned local(unsigned n) { volatile unsigned m = 4; m += n; return notch(m); }
unsigned constant(void) { return notch(fixed); }
static inline unsigned half(unsigned marks) { return notch(marks / 2); }
unsigned second(const struct dial *d) { return half(d->at) + half(8); }
