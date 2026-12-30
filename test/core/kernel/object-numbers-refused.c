/* Assertions on numbers that gcc 15.2 keeps at -O2 and -Os, each a neighbour of one that it drops in object-numbers-range.c, -runs.c, -nearest.c and -proved.c (doc/core/SPEC.md §15.55):
   a reckoning a little too bold would leave them out without a word. Refused by name. Those where a condition over the call says the assertion's own answer stand in
   object-numbers-above-refused.c. The same tram, loaves and coats, each a step off. Arbace's own, EPL-1.0. */
/* c2r-flags: -fno-strict-overflow */
/* c2r-refused: crowded: an assertion c2r cannot decide */
/* c2r-refused: queued: an assertion c2r cannot decide */
/* c2r-refused: counted: an assertion c2r cannot decide */
/* c2r-refused: by_step: an assertion c2r cannot decide */
/* c2r-refused: one_more: an assertion c2r cannot decide */
/* c2r-refused: one_less: an assertion c2r cannot decide */
/* c2r-refused: with_bags: an assertion c2r cannot decide */
/* c2r-refused: icy: an assertion c2r cannot decide */
/* c2r-refused: last_stop: an assertion c2r cannot decide */
/* c2r-refused: depot: an assertion c2r cannot decide */
/* c2r-refused: night_line: an assertion c2r cannot decide */
/* c2r-refused: first_day: an assertion c2r cannot decide */
/* c2r-refused: first_days: an assertion c2r cannot decide */
/* c2r-refused: by_weekday: an assertion c2r cannot decide */
/* c2r-refused: on_shelf: an assertion c2r cannot decide */
/* c2r-refused: in_bag: an assertion c2r cannot decide */
/* c2r-refused: in_boxes: an assertion c2r cannot decide */
/* c2r-refused: no_crumbs: an assertion c2r cannot decide */
/* c2r-refused: either_day: an assertion c2r cannot decide */
/* c2r-refused: by_word: an assertion c2r cannot decide */
/* c2r-refused: sells: an assertion c2r cannot decide */
/* c2r-refused: both_sell: an assertion that may fail where gcc carries what a call gives into sells */
/* c2r-refused: offers: an assertion c2r cannot decide */
/* c2r-refused: one_offers: an assertion that fails where gcc inlines offers */
/* c2r-refused: put_back: an assertion c2r cannot decide */
/* c2r-refused: written: an assertion c2r cannot decide */
/* c2r-refused: unwritten: an assertion c2r cannot decide */
/* c2r-refused: odd_size: an assertion c2r cannot decide */
/* c2r-refused: any_coats: an assertion that fails for every answer of __builtin_constant_p */
/* c2r-refused: turned: an assertion that fails for every answer of __builtin_constant_p */
/* c2r-refused: or_rainy: an assertion c2r cannot decide */
/* c2r-refused: till_none: an assertion c2r cannot decide */
/* c2r-refused: hooks_to: an assertion c2r cannot decide */
/* c2r-refused: only_said: an assertion that fails for every answer of __builtin_constant_p */
/* c2r-refused: one_gone: an assertion c2r cannot decide */
/* c2r-refused: list_again: an assertion c2r cannot decide */
/* c2r-printed: capped two_or_three */
/* c2r-gcc-refuses: call to 'past' declared with attribute error: past the end */
/* c2r-mutant: sites-drop */
#define SEEN(x) __builtin_constant_p(x)
typedef unsigned long size;
void past(void) __attribute__((__error__("past the end"), __noreturn__));
int ask(int);
#define OVER(n, room) do { if ((n) > (room) && SEEN(n)) past(); } while (0)
#define SPILT(n, room) ((n) > (room) ? SEEN(n) ? (past(), 1) : 1 : 0)
#define ENDED(n, end) do { if (SEEN(n) && (n) >= (end)) past(); } while (0)
#define COATS(n) do { if (!SEEN((n) >= 0) || (n) < 0) past(); } while (0)
#define COUNTED(n) ({ __auto_type coats = (n); COATS(coats); coats; })
#define DAY(baked, sold) ({ const long had = (baked), went = (sold); if (SEEN(went > had) && went > had) past(); had * 1000 + went; })

/* cut one too high: at once, round by round, where a function of the unit cuts, or on the other of two ways */
int crowded(size people) { if (people >= 46) people = 7; if (SPILT(people, 44)) return -1; return people; }
int queued(int people) { int trams = 0; while (people > 0) { size on = 45; if (people < 45) on = people; OVER(on, 44); people -= on; trams++; } return trams; }
static size capped(size n) { if (n < 45) return n; return 45; }
int counted(size people) { const size on = capped(people); OVER(on, 44); return on; }
int by_step(size people) { size on; if (ask(1)) on = people < 44 ? people : 44; else on = 45; OVER(on, 44); return on; }
/* right when it was cut, and one more, one less than nothing, or another's beside it since */
int one_more(size people) { size on = people < 44 ? people : 44; on++; OVER(on, 44); return on; }
int one_less(unsigned people) { unsigned on = people < 44 ? people : 44; if (ask(1)) on--; OVER(on, 44); return on; }
int with_bags(size people, size bags) { people = people < 43 ? people : 43; bags = bags < 2 ? bags : 2; return SPILT(people + bags, 44) ? -1 : (int)(people * 3 + bags); }
/* less than nothing is a great size */
int icy(int degrees) { if (degrees != -8) return 1; int shown = degrees < 26 ? degrees : 26; OVER((size)shown, 26); return shown; }
/* a counter one turn too far, where its loop has left it, begun higher, or asked where it is still 0 */
int last_stop(int log) { for (unsigned stop = 0; stop < 3; stop++) { ENDED(stop, 2); log = log * 3 + stop; } return log; }
unsigned depot(void) { unsigned stop = 0; do ask(stop); while (++stop < 90); ENDED(stop, 90); return stop * 2; }
unsigned night_line(unsigned to) { unsigned sum = 0; for (unsigned stop = 12; stop < to; stop++) { ENDED(stop, 12); sum += ask(stop); } return sum; }
long first_day(void) { long sum = 0; for (long baked = 0; ; baked++) { sum += DAY(baked, 1); if (ask(baked) > 3) return sum; } }
long first_days(void) { long sum = 0; for (int baked = 0; baked < 20; baked++) sum += DAY(baked, 5) * baked; return sum; }
/* a condition, a type or a mask leaves the number, or the answer, one value */
long by_weekday(int baked) { switch (baked) { case 3: return DAY(baked, 11); default: return baked; } }
long on_shelf(const long *shelf) { return *shelf == 3 ? DAY(*shelf, 11) : 0; }
long in_bag(signed char baked) { return DAY(baked, 130); }
long in_boxes(unsigned long baked) { return DAY(baked % 10, 10); }
int no_crumbs(int n) { if (n != -5) return 9; if (SEEN(n > 9 ? 9 : n) && (unsigned)(n > 9 ? 9 : n) > 9) past(); return n; }
/* or a constant comes to it: two that both fail; one by a call, given back or handed in; one by a store; one that lies in an object, or in one that nothing writes */
long either_day(void) { long baked = 6; if (ask(1)) baked = 4; return DAY(baked, 11); }
static __attribute__((__noinline__)) long two_or_three(void) { if (ask(6)) return 3; return 2; }
long by_word(void) { return DAY(two_or_three(), 11); }
static __attribute__((__noinline__)) long sells(const long baked) { return DAY(baked, 11); }
long both_sell(int day) { return day ? sells(5) + 1 : sells(3); }
static long offers(const long baked) { return DAY(baked, 11); }
long one_offers(long baked) { long sum = offers(baked); if (ask(1)) sum -= offers(5); return sum; }
long put_back(long *shelf) { shelf[2] = 5; return DAY(shelf[2], 11); }
struct day { int rain; long sold, baked; };
long written(void) { struct day d = { .sold = 11, .baked = 5 }; ask(d.rain); return DAY(d.baked, d.sold); }
static int never[4], none[4];
long unwritten(int day) { return DAY(never[day], none[day] + 1); }
/* a default that is reached */
int odd_size(int bags) { switch (2 * sizeof bags) { case 2: case 4: return ask(2); default: if (SEEN(bags) || ask(bags)) past(); } return bags + 1; }
/* nothing says that it is no less than 0 */
long any_coats(int coats) { COATS(coats); return coats * 2L; }
long turned(int coats) { if (coats < 0) coats = -coats; COATS(coats); return coats * 2L; }
long or_rainy(int coats, int umbrellas) { if (coats >= 0 || umbrellas > 30) { COATS(coats); return coats - umbrellas; } return 77; }
long till_none(int coats) { long log = 0; while (coats != 0) { COATS(coats); log = log * 3 + coats; coats -= ask(coats); } return log; }
long hooks_to(int to) { long log = 0; for (int hook = 0; hook != to; hook++) { COATS(hook); log += hook * 2; } return log; }
/* what says it is over, or was of a number since written, or since loaded again */
long only_said(int coats) { if (coats < 0) ask(coats); COATS(coats); return coats * 2L; }
long one_gone(int coats) { long log = 0; while (coats > 0) { coats -= ask(3); COATS(coats); log = log * 3 + coats; } return log; }
long list_again(const int *list) { if (*list < 0) return 0; ask(9); return COUNTED(*list) * 2L - *list; }
