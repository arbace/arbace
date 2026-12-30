/* What is no constant where gcc inlines, for aarch64 (doc/core/SPEC.md §15.55 and §15.70), each beside the constant one of a64-const.c: refused by name at the call or at
   the statement, never another number. gcc 15.2 answers __builtin_constant_p 0 after each statement of the first part but `placed` and `near`, 1 after those
   two, which c2r refuses all the same. gcc refuses this unit, for
   the six calls and `odd_out`'s. Arbace's own, EPL-1.0. */
/* c2r-refuses: after_plus an assertion c2r cannot decide */
/* c2r-refuses: after_out an assertion c2r cannot decide */
/* c2r-refuses: after_both an assertion c2r cannot decide */
/* c2r-refuses: after_taken an assertion c2r cannot decide */
/* c2r-refuses: after_lent an assertion c2r cannot decide */
/* c2r-refuses: after_given an assertion c2r cannot decide */
/* c2r-refuses: placed an assertion c2r cannot decide */
/* c2r-refuses: near an assertion c2r cannot decide */
/* c2r-refuses: odd_out no rule for it on aarch64 yet */
/* c2r-refuses: by_pointer an address no constant here */
/* c2r-refuses: by_number a parameter that is an asm immediate, external */
/* c2r-refuses: moved a parameter, constant only where the function is inlined */
/* c2r-refuses: stepped a parameter, constant only where the function is inlined */
/* c2r-refuses: by_load its argument 1 an asm immediate, not a constant here */
/* c2r-printed: calls fine must name_cup */
/* c2r-mutant: asm-out-read */
/* c2r-gcc-refuses: 7 call to 'unknown' declared with attribute error */
#define inline_ static inline __attribute__((__always_inline__))
void unknown(void) __attribute__((__error__("a number the build knows")));
void look(long *);
#define MUST(n) if (!__builtin_constant_p(n)) unknown()
long after_plus(void) { long n = 5; asm("add %0, %0, #1" : "+r" (n)); MUST(n); return n; }
long after_out(void) { long n = 5; asm("mov %0, #1" : "=r" (n)); MUST(n); return n; }
long after_both(void) { long n = 5; asm("add %0, %1, #1" : "=r" (n) : "r" (n)); MUST(n); return n; }
/* (the statement reads n itself, and writes it through its address) */
long after_taken(void) { long n = 5, *p = &n; asm volatile("str xzr, [%0]" :: "r" (p), "r" (n) : "memory"); MUST(n); return n; }
long after_lent(void) { long n = 5; look(&n); asm volatile("// %0" :: "r" (n) : "memory"); MUST(n); return n; }
long after_given(void) { long n = 5; asm volatile("str xzr, [%0]" :: "r" (&n) : "memory"); MUST(n); return n; }
long placed(void) { long n = 5, r; asm("ldr %0, %1" : "=r" (r) : "m" (n)); MUST(n); return n + r; }
long near(void) { long n = 5, r; asm("ldr %0, %1" : "=r" (r) : "Q" (n)); MUST(n); return n + r; }
/* a statement with no plan: what it writes is known by its form alone */
inline_ long must(const long n) { MUST(n); return n; }
long odd_out(void) { long n = 5; asm("add %0, %0, #1" : "+rk" (n)); return must(n); }

struct shelf { char label[8]; int cups[14]; };
static struct shelf own_shelf;
struct shelf *some;
int which;
#define ENTRY(place) asm(".pushsection asked, \"aw\"\n\t.balign 8\n\t.quad %c0\n\t.popsection" :: "S" (place))
inline_ void name_cup(struct shelf *const s, const int at) { int *const place = s->cups + at; ENTRY(place); }
void fine(void) { name_cup(&own_shelf, 2); }
void by_pointer(void) { name_cup(some, 1); }
void by_load(void) { name_cup(&own_shelf, which); }
void by_number(int k) { name_cup(&own_shelf, k); }
/* the local, or what it is made of, is written: no constant of the calls */
inline_ void moved(struct shelf *const s, const int at) { int *place = s->cups + at; place++; ENTRY(place); }
inline_ void stepped(struct shelf *const s, int at) { int *place = s->cups + at; at++; ENTRY(place); }
void calls(void) { moved(&own_shelf, 1); stepped(&own_shelf, 1); }
