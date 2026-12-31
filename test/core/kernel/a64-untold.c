/* Of whose calls gcc tells, and of whose it doesn't (doc/core/SPEC.md §15.55). gcc says a word of the attributes `error` and `warning` where it writes a call. A crowd of 4 comes into the hall, a number that gcc finds and the text's own answer, 0, doesn't, or a sum is asked that gcc's front end alone knows: each of these arms is live, and gcc 15.2
   takes the unit all the same. `crowd`, `jam`, `shove` and `squeeze` have a body here, inline, plain, behind an alias, of `gnu_inline`; `memmove` and `memcpy` are builtins and become stores (of a hosted unit); `stub`, `slip` and `twin` are const, by a declaration in another function, by the type's own `const`, by a copied attribute: the call goes and `h->taken++`
   stays. So the unit's being taken settles none of these calls, and nobody may leave one out: each such function is refused by name. `full` is declared alone, as the kernel's are: it is settled by gcc's acceptance as ever. `part` hands 4, and no answer makes 4 more than 9; but `crowd` has a body, of which the object says nothing, so nobody reads that: `at_part` goes to C as well
   (and so would the four whose assertion has a body without the mutant `accepted-body`'s rule, for another reason). Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fhosted */
/* c2r-gcc-object: a64-untold.o */
/* c2r-accepted: at_full full open - - */
/* c2r-refuses: at_crowd an assertion c2r cannot decide: the call of crowd under a condition that asks __builtin_constant_p */
/* c2r-refuses: at_jam an assertion c2r cannot decide: the call of jam under a condition that asks __builtin_constant_p */
/* c2r-refuses: at_shove an assertion c2r cannot decide: the call of shove under a condition that asks __builtin_constant_p */
/* c2r-refuses: at_squeeze an assertion c2r cannot decide: the call of squeeze under a condition that asks __builtin_constant_p */
/* c2r-refuses: at_broom an assertion c2r cannot decide: the call of memmove under a condition that asks __builtin_constant_p */
/* c2r-refuses: at_copy an assertion c2r cannot decide: the call of memcpy under a condition that asks __builtin_constant_p */
/* c2r-refuses: at_sure an assertion c2r cannot decide: the call of crowd under a condition that asks __builtin_constant_p */
/* c2r-refuses: at_stub an assertion c2r cannot decide: the call of stub under a condition that asks __builtin_constant_p */
/* c2r-refuses: at_slip an assertion c2r cannot decide: the call of slip under a condition that asks __builtin_constant_p */
/* c2r-refuses: at_twin an assertion c2r cannot decide: the call of twin under a condition that asks __builtin_constant_p */
/* c2r-refuses: at_told an assertion c2r cannot decide: the call of crowd under a condition that asks __builtin_constant_p */
/* c2r-refuses: at_all an assertion c2r cannot decide: the call of crowd under a condition that asks __builtin_constant_p */
/* c2r-refuses: at_part an assertion c2r cannot decide: crowd, of GNU's attribute error, has a body here */
/* c2r-printed: at_full came crowd elsewhere part press */
/* c2r-mutant: accepted-body */
/* c2r-mutant: accepted-builtin */
/* c2r-mutant: accepted-const */
#define ALWAYS static inline __attribute__((__always_inline__))
#define KNOWN(x) __builtin_constant_p(x)
#define NO(w) __attribute__((__error__(w)))
struct hall { int taken, shut; char plan[32]; };
int bell(int);
void full(struct hall *) NO("no seat left");
ALWAYS NO("a crowd") void crowd(struct hall *h) { h->taken++; }
static void jam(struct hall *h) { h->shut++; }
static void jam(struct hall *) NO("a jam");
void press(struct hall *h) { h->shut += 2; }
void shove(struct hall *) NO("a shove") __attribute__((__alias__("press")));
extern inline __attribute__((__gnu_inline__)) NO("a squeeze") void squeeze(struct hall *h) { h->shut--; }
int stub(int) NO("a stub");
typedef int slip_fn(int);
const slip_fn slip NO("a slip");
int leaf(int) __attribute__((__const__));
int twin(int) NO("a twin") __attribute__((__copy__(leaf)));
void *memmove(void *, const void *, unsigned long) NO("no broom");
void *memcpy(void *, const void *, unsigned long) __attribute__((__warning__("no copy")));
/* how many came: a number to gcc, once the loop is counted out */
ALWAYS int came(int groups) { int k = 1; for (int i = 0; i < groups; i++) k += i; return k; }
#define MANY(k) (KNOWN(k) && (k) > 2)
/* always so, and known to gcc's front end alone */
#define SURE(n) KNOWN((long)(n) + 1 > (long)(n))
int at_full(struct hall *h) { int k = came(3); if (KNOWN(k) && k > 9) full(h); return bell(k); }
int at_crowd(struct hall *h) { int k = came(3); if (MANY(k)) crowd(h); return bell(k); }
int at_jam(struct hall *h) { int k = came(3); if (MANY(k)) jam(h); return bell(k); }
int at_shove(struct hall *h) { int k = came(3); if (MANY(k)) shove(h); return bell(k); }
int at_squeeze(struct hall *h) { int k = came(3); if (MANY(k)) squeeze(h); return bell(k); }
int at_broom(struct hall *h, long *bare) { int k = came(3); if (MANY(k)) memmove(h->plan, bare, 8); return bell(k); }
int at_copy(struct hall *h, struct hall *g, int n) { if (SURE(n)) memcpy(h->plan, g->plan, 16); return bell(n); }
int at_sure(struct hall *h, int n) { if (SURE(n)) crowd(h); return bell(n); }
int at_stub(struct hall *h, int n) { if (SURE(n)) stub(h->taken++); return bell(n); }
int at_slip(struct hall *h, int n) { if (SURE(n)) slip(h->taken++); return bell(n); }
int at_twin(struct hall *h, int n) { if (SURE(n)) twin(h->taken++); return bell(n); }
int elsewhere(int n) { extern int stub(int) __attribute__((__const__)); return bell(n) + 1; }
/* no answer brings this one about, so it goes */
ALWAYS int part(struct hall *h, int n) { if (KNOWN(n) && n > 9) crowd(h); return bell(n); }
int at_part(struct hall *h) { return part(h, 4); }
/* asked through a local, and once for a call that is always made */
int at_told(struct hall *h, int n) { int s = 0; if (SURE(n)) s = 1; if (s) crowd(h); return bell(n); }
int at_all(struct hall *h, int n) { if (!KNOWN(n)) crowd(h); return bell(n); }
