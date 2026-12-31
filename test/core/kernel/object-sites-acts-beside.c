/* An assertion on a number of fruit that is priced, twice in one sum, the number asked whether it is known and then whether it is odd, for a stall sells pairs (doc/core/SPEC.md §15.55). In `rounds` the stall read depends, turn by turn, on the sum made before, in whose expression the two assertions stand; but what they ask changes no value beside them, so the read stands behind its own
   question alone. `told` hands the sum to a function first, whatever any question says of it. In `sensed` the number is a statement expression whose last statement calls a function with an asm statement: gcc 15.2's front end answers that question 0 at once, and so does the text, whatever the function does. The task is this file's own. Judged with object-sites-acts-beside.main.c.
   (The number priced in `rounds` is made even first: within a loop c2r shows no number open, and would leave the function to C.) Arbace's own, EPL-1.0. */
/* c2r-printed: raw rounds sensed told */
/* c2r-mutant: text-beside */
/* c2r-mutant: sites-sided-last */
/* c2r-mutant-refused: an assertion c2r cannot decide: the condition of the call of single does something by an answer of __builtin_constant_p */
#define KNOWN(x) __builtin_constant_p(x)
void single(void) __attribute__((__error__("a fruit without its pair")));
struct stall { unsigned char pears; unsigned short plums; };
struct stall *next(unsigned);
#define PAIRS(n) if (KNOWN(n) ? (n) & 1 : 0) single()
#define PRICE(each, n) ({ PAIRS(n); (unsigned)(n) * (each); })
unsigned rounds(unsigned stalls) { unsigned sum = 1; struct stall *s = next(stalls); do { sum = PRICE(3, s->pears & ~1) + PRICE(5, s->plums & ~1); s = next(sum); } while (stalls-- > 1); return sum - s->pears; }
unsigned told(struct stall *s, unsigned n) { unsigned sum = 700 - PRICE(2, s->plums); if (next(sum)->plums > 90 && KNOWN(n) && n % 2) single(); return sum + n; }
static inline unsigned raw(void) { unsigned v; __asm__ volatile("" : "=r"(v) : "0"(45u)); return v; }
unsigned sensed(void) { return PRICE(7, ({ do { } while (0); raw() / 4 - 2; })); }
