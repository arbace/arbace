/* A local that a function of the unit writes through its address (doc/core/SPEC.md §15.55), beside object-sites-quiet.c: itself (`set`), by one it hands the pointer to (`pass`), through a
   copy of the pointer (`copy`), or by giving it back (`same`). gcc sees the 40 in each and makes the call (15.2, -O1 and -O2). Refused by name. Arbace's own, EPL-1.0. */
/* c2r-refused: m1: an assertion c2r cannot decide */
/* c2r-refused: m2: an assertion c2r cannot decide */
/* c2r-refused: m3: an assertion c2r cannot decide */
/* c2r-refused: m4: an assertion c2r cannot decide */
/* c2r-printed: set pass copy same */
/* c2r-gcc-refuses: call to 'past' declared with attribute error: past the end */
/* c2r-mutant: sites-drop */
void past(void) __attribute__((__error__("past the end")));
unsigned long read_one(int);
#define ALWAYS static inline __attribute__((__always_inline__))
#define AT_MOST(n) if (__builtin_constant_p(n) && (n) > 32) past()
ALWAYS void set(unsigned long *p) { *p = 40; }
ALWAYS void pass(unsigned long *p) { set(p); }
ALWAYS void copy(unsigned long *p) { unsigned long *q = p; *q = 40; }
ALWAYS unsigned long *same(unsigned long *p) { return p; }
unsigned long m1(int k) { unsigned long n = read_one(k); set(&n); AT_MOST(n); return n; }
unsigned long m2(int k) { unsigned long n = read_one(k); pass(&n); AT_MOST(n); return n; }
unsigned long m3(int k) { unsigned long n = read_one(k); copy(&n); AT_MOST(n); return n; }
unsigned long m4(int k) { unsigned long n = read_one(k); *same(&n) = 40; AT_MOST(n); return n; }
