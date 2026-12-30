/* An assertion that a type's size alone rules out, inside a value thrown away, `(void) ({ .. switch (sizeof x) { .. default: unknown (); } .. });`, in a loop whose condition asks __builtin_constant_p (doc/core/SPEC.md §15.55): no run comes to the call, whatever the answer is, so the function is printed. Under the mutant the
   reading of a function's runs passes over what is thrown away and says nothing of the call: `posted` is refused, an assertion that cannot be decided. `handed` has the same under an `if`. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 */
/* c2r-no-text: unknown */
/* c2r-mutant: sites-range-void */
#define KNOWN(x) __builtin_constant_p(x)
struct letter { short sheet[3]; };
struct parcel { int side[3]; char tape; };
extern void unknown(void) __attribute__((__error__("no postage for it")));
extern int stamp(int cents);
/* the postage goes by the kind of thing alone; nothing is stored */
#define POST(x) ({ int cents = 5; switch (sizeof(x)) { case sizeof(struct letter): cents = 80; break; case sizeof(struct parcel): cents += 490; break; default: unknown(); } stamp(cents) - cents; })
int posted(const struct letter *pile, int people) { int left = 9; for (int i = 0; KNOWN(people) ? i < 2 : i < people; i++) { (void)POST(pile[i]); left -= pile[i].sheet[1]; } return left; }
int handed(const struct parcel *p, int weight) { if (KNOWN(weight) ? weight > 7 : weight % 2 == 0) (void)POST(*p); return p->side[2] + weight; }
